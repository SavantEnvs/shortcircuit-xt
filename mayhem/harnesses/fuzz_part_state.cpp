// Part-level deserializers: a part stream (groups, zones, indexed streams), a part picked out of a
// multi, and the structure-only readers. First byte: bit0 msgpack, bits1-2 select the entry point.
#include "engine/engine.h"
#include "json/stream.h"
#include "messaging/messaging.h"
#include <memory>
#include <string>
#include <stdexcept>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < 2)
        return -1;
    bool msgPack = data[0] & 1;
    int which = (data[0] >> 1) & 3;
    std::string doc((const char *)data + 1, size - 1);

    auto eng = std::make_unique<scxt::engine::Engine>();
    eng->prepareToPlay(48000.0);
    auto bg = eng->getMessageController()->threadingChecker.bypassChecksInScope();
    try
    {
        switch (which)
        {
        case 0:
            scxt::json::unstreamPartState(*eng, 0, doc, msgPack);
            break;
        case 1:
            scxt::json::unstreamPartFromMultiState(*eng, 0, 0, doc, msgPack);
            break;
        case 2:
            scxt::json::unstreamPartStructure(*eng->getPatch()->getPart(0), doc, msgPack);
            break;
        default:
            scxt::json::unstreamMultiStructure(*eng->getPatch(), doc, msgPack);
            break;
        }
    }
    catch (const std::exception &)
    {
        return 0;
    }
    eng->processNoteOnEvent(0, 0, 60, -1, 1.f, 0.f);
    eng->processAudio();
    return 0;
}
