// cc -std=c99 -Wall -Wextra -Werror tests/sweep.c -o /tmp/sweep && /tmp/sweep
#include <assert.h>
#include "../src/display/sweep.h"

int main (void)
{
    const uint32_t hz = 15000;
    uint16_t prev = 0;

    for (uint32_t t = 0; t <= 60 * hz; t++)
    {
        uint16_t phase = sweep_phase (t, hz);
        assert ((uint16_t) (phase - prev) <= 1);
        prev = phase;
    }
    assert (prev == 0);

    uint32_t accumulator = hz - SWEEP_FPS;
    uint32_t last_tick = 0;
    unsigned frames = 0;
    for (uint32_t t = 0; t <= 60 * hz; t++)
    {
        if (sweep_frame_due (&accumulator, hz))
        {
            uint16_t phase = sweep_phase (t, hz);
            uint16_t step = phase - prev;
            if (frames++)
            {
                assert (t - last_tick == 340 || t - last_tick == 341);
                assert (step == 24 || step == 25);
            }
            last_tick = t;
            prev = phase;
        }
    }
    assert (frames == 60 * SWEEP_FPS + 1 && prev == 0);
    for (int c = 0; c <= 255; c++)
    {
        assert (sweep_channel (c, SWEEP_FULL) == c);
        assert (sweep_channel (c, 0) == 0);
        assert (sweep_channel (c, SWEEP_FULL / 2) == (c + 1) / 2);
    }
    assert (sweep_intensity (0, 1) == SWEEP_FULL);
    assert (sweep_intensity (5, 1) == 0);

    // Check side centres and corners, including the strip seam at 52.5 s.
    for (int i = 0; i <= 8; i++)
    {
        uint16_t phase = sweep_phase (i * 15 * hz / 2, hz);
        assert (sweep_index (phase, 32, 0) == (32 + 32 * i) % 256);
    }
    assert (sweep_index (0, 0, -4) == 252);
    assert (sweep_index (0, 255, 1) == 0);

    assert (sweep_intensity (0, 0) == SWEEP_FULL);
    assert (sweep_intensity (0, 128) == sweep_intensity (1, 128));
    for (int d = 1; d <= 4; d++)
    {
        assert (sweep_intensity (d, 0) == sweep_intensity (-d, 0));
        assert (sweep_intensity (d, 0) < sweep_intensity (d - 1, 0));
        assert (sweep_intensity (d, 0) > 0);
    }
    for (int d = -4; d <= 5; d++)
    {
        int last = sweep_intensity (d, 0);
        for (int f = 1; f <= 256; f++)
        {
            int value = f == 256 ? (d == -4 ? 0 : sweep_intensity (d - 1, 0)) : sweep_intensity (d, f);
            assert (value >= last - 39 && value <= last + 39);
            last = value;
        }
    }
}
