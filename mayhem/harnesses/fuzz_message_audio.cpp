// Engine client-message dispatch with fuzzed arguments (group/zone create and delete, reset), then
// audio blocks with a note held. Input = a sequence of 4-byte ops: kind, a, b, c; a/b/c are signed so
// out-of-range indices reach the bounds checks.
#include "console_harness.h"
#include "engine/engine.h"
#include "messaging/messaging.h"

namespace cmsg = scxt::messaging::client;

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < 4)
        return -1;
    scxt::clients::console_ui::ConsoleHarness th;
    th.start();
    th.sync();

    size_t nops = 0;
    for (size_t i = 0; i + 4 <= size && nops < 24; i += 4, ++nops)
    {
        int a = (int8_t)data[i + 1], b = (int8_t)data[i + 2], c = (int8_t)data[i + 3];
        switch (data[i] % 6)
        {
        case 0:
            th.sendToSerialization(cmsg::CreateGroup(a));
            break;
        case 1:
            th.sendToSerialization(
                cmsg::DeleteGroup(scxt::selection::SelectionManager::ZoneAddress(a, b, -1)));
            break;
        case 2:
            th.sendToSerialization(
                cmsg::DeleteZone(scxt::selection::SelectionManager::ZoneAddress(a, b, c)));
            break;
        case 3:
            th.sendToSerialization(cmsg::AddBlankZone({a, b, 0, 60, 0, 127}));
            break;
        case 4:
            th.sendToSerialization(cmsg::ResetEngineToStartupPatch(b & 1));
            break;
        default:
            th.engine->processNoteOnEvent(0, 0, 40 + (c & 31), -1, 1.f, 0.f);
            break;
        }
        th.sync();
    }
    th.engine->processNoteOnEvent(0, 0, 60, -1, 1.f, 0.f);
    th.sync();
    return 0;
}
