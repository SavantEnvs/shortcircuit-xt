// In-memory RIFF/WAV and AIFF sample parsers (cue/smpl/loop chunks included).
#include "sample/sample.h"
#include <vector>

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    if (size < 12)
        return -1;
    {
        std::vector<uint8_t> copy(data, data + size); // parsers take a non-const void*
        scxt::sample::Sample s;
        s.parse_riff_wave(copy.data(), copy.size());
    }
    {
        std::vector<uint8_t> copy(data, data + size);
        scxt::sample::Sample s;
        s.parse_aiff(copy.data(), copy.size());
    }
    return 0;
}
