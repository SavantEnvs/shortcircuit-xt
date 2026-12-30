// In-memory FLAC (libFLAC++) and Ogg Opus (opusfile) sample decoders.
#include "sample/sample.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < 4)
        return -1;
    {
        scxt::sample::Sample s;
        s.parseFlac(data, size);
    }
    {
        scxt::sample::Sample s;
        s.parseOpus(data, size);
    }
    return 0;
}
