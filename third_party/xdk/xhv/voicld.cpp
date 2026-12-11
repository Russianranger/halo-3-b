extern "C" int FindBand4VoicLD(int maximum_band, float pitch)
{
    int band = (int)((512.0f / pitch) * 3.9f + 0.5f);
    if (band > maximum_band)
        band = maximum_band;
    return band;
}
