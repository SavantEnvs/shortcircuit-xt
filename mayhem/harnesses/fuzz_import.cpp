// File importers, entered the way the UI does: the AddSample client message with a path. The extension
// (MH_EXT, one binary per format) picks the importer: SF2, GIG, EXS, SFZ, AKP, .multisample, MP3, Opus, FLAC.
#include "console_harness.h"
#include "engine/engine.h"
#include "messaging/messaging.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

namespace cmsg = scxt::messaging::client;

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < 4)
        return -1;
    const char *td = getenv("TMPDIR");
    std::filesystem::path dir(td ? td : "/tmp");
    auto path = dir / ("scxt-fuzz-" + std::to_string(getpid()) + "." MH_EXT);
    {
        std::ofstream os(path, std::ios::binary | std::ios::trunc);
        os.write((const char *)data, size);
    }
    {
        scxt::clients::console_ui::ConsoleHarness th;
        th.start();
        th.sync();
        th.sendToSerialization(cmsg::AddSample(path.u8string()));
        th.sync();
    }
    std::error_code ec;
    std::filesystem::remove(path, ec);
    return 0;
}
