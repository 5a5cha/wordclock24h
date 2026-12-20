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

#define SWEEP_FPS 44
#define SWEEP_FULL 32768U

// A fractional divider avoids a short final frame when the second rolls over.
static inline uint8_t
sweep_frame_due (uint32_t *accumulator, uint32_t hz)
{
    *accumulator += SWEEP_FPS;
    if (*accumulator < hz)
    {
        return 0;
    }
    *accumulator -= hz;
    return 1;
}

// Cubic smoothstep over five LED pitches. Both the peak and the outer
// edge have zero slope, including when the centre moves across the seam.
static inline uint16_t
sweep_intensity (int delta, uint8_t fraction)
{
    int distance = delta * 256 - fraction;
    uint32_t x = (uint32_t) (distance < 0 ? -distance : distance);

    // Keep 15 fractional bits until the final RGBW conversion.
    // 1280^3 / 32768 = 64000. The numerator fits in 32 bits.
    return SWEEP_FULL - (x * x * (3840U - 2U * x) + 32000U) / 64000U;
}

static inline uint8_t
sweep_channel (uint8_t color, uint16_t intensity)
{
    return (uint8_t) ((color * intensity + SWEEP_FULL / 2) / SWEEP_FULL);
}

#endif
