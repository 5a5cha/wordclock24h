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

// Interpolate adjacent samples of a symmetric nine-LED glow. The tenth
// sample fades in as the trailing edge fades out between LED centres.
static inline uint16_t
sweep_intensity (int delta, uint8_t fraction)
{
    static const uint16_t glow[] = { 256, 200, 125, 64, 24, 0 };
    unsigned a = glow[delta < 0 ? -delta : delta];
    unsigned b = glow[delta < 1 ? 1 - delta : delta - 1];

    return (a * (256U - fraction) + b * fraction + 128U) >> 8;
}

#endif
