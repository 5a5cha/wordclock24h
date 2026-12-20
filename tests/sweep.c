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

    // A full minute at 40 Hz must advance by 27 or 28 phase units per frame.
    for (uint32_t t = hz / SWEEP_FPS; t <= 60 * hz; t += hz / SWEEP_FPS)
    {
        uint16_t phase = sweep_phase (t, hz);
        uint16_t step = phase - prev;
        assert (step == 27 || step == 28);
        prev = phase;
    }
    for (int c = 0; c <= 255; c++)
    {
        assert (sweep_channel (c, 256) == c);
        assert (sweep_channel (c, 0) == 0);
        assert (sweep_channel (c, 128) == (c + 1) / 2);
    }
    assert (sweep_intensity (0, 1) == 256);
    assert (sweep_intensity (5, 1) == 0);

    // Check side centres and corners, including the strip seam at 52.5 s.
    for (int i = 0; i <= 8; i++)
    {
        uint16_t phase = sweep_phase (i * 15 * hz / 2, hz);
        assert (sweep_index (phase, 32, 0) == (32 + 32 * i) % 256);
    }
    assert (sweep_index (0, 0, -4) == 252);
    assert (sweep_index (0, 255, 1) == 0);

    assert (sweep_intensity (0, 0) == 256);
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
            assert (value >= last - 1 && value <= last + 1);
            last = value;
        }
    }
}
