// Whole-patch deserializer: the JSON / MessagePack stream a host or a .scm/.scmulti file hands the engine.
// First byte picks the encoding (as the loader does: the file magic), the rest is the document.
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
    std::string doc((const char *)data + 1, size - 1);

    auto eng = std::make_unique<scxt::engine::Engine>();
    eng->prepareToPlay(48000.0);
    auto bg = eng->getMessageController()->threadingChecker.bypassChecksInScope();
    try
    {
        scxt::json::unstreamEngineState(*eng, doc, msgPack);
    }
    catch (const std::exception &) // callers (UnstreamEngineState message, loadMulti) catch the same
    {
        return 0;
    }
    // what a loaded state does next: play, then render
    eng->processNoteOnEvent(0, 0, 60, -1, 1.f, 0.f);
    for (int i = 0; i < 4; ++i)
        eng->processAudio();
    eng->processNoteOffEvent(0, 0, 60, -1, 0.f);
    eng->processAudio();
    return 0;
}
