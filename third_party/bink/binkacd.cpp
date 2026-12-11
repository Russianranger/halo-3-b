#include "bink/radmem.h"

extern "C" void BinkAudioDecompressClose(void *audio)
{
    radfree(audio);
}
