#ifndef WORDCLOCK_SWEEP_H
#define WORDCLOCK_SWEEP_H

#include <stdint.h>

// One turn is 65536 units, so the high byte selects the LED on a 256 LED strip.
static inline uint16_t
sweep_phase (uint32_t ticks, uint32_t hz)
{
    return (uint16_t) (((uint64_t) ticks << 16) / (60U * hz));
}

static inline uint8_t
sweep_index (uint16_t phase, uint8_t offset, int delta)
{
    return (uint8_t) (offset + (phase >> 8) + delta);
}

#define SWEEP_FPS 40

// Cubic smoothstep over five LED pitches. Both the peak and the outer
// edge have zero slope, including when the centre moves across the seam.
static inline uint16_t
sweep_intensity (int delta, uint8_t fraction)
{
    int distance = delta * 256 - fraction;
    uint32_t x = (uint32_t) (distance < 0 ? -distance : distance);

    // Evaluate 1 - 3t^2 + 2t^3 with t = x / 1280, rounded to 0..256.
    return 256U - (x * x * (3840U - 2U * x) + 4096000U) / 8192000U;
}

static inline uint8_t
sweep_channel (uint8_t color, uint16_t intensity)
{
    return (uint8_t) ((color * intensity + 128U) >> 8);
}

#endif
