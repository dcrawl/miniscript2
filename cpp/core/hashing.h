// Hashing functions used by the MiniScript runtime (or host).

#ifndef HASHING_H
#define HASHING_H


#include <stdint.h>

// This file is part of Layer 0 (foundation utilities)
#define CORE_LAYER_0

namespace MiniScript {


extern uint32_t string_hash(const char* data, int len);

// Hash a 64-bit value (number bits, tiny-string bits, etc.).  Uses the fmix64
// finalizer from MurmurHash3 (public domain): a few shifts and multiplies, no
// loop, and every input bit affects every output bit -- including the low bits,
// which is what matters since Dictionary picks buckets with hash % capacity and
// capacity is a power of two.  The 64-bit result is folded to 32 bits.
// Like string_hash, never returns 0 (reserved for "not computed").
static inline uint32_t uint64_hash(uint64_t value) {
    value ^= value >> 33;
    value *= 0xff51afd7ed558ccdULL;
    value ^= value >> 33;
    value *= 0xc4ceb9fe1a85ec53ULL;
    value ^= value >> 33;
    uint32_t h = (uint32_t)value ^ (uint32_t)(value >> 32);
    return h == 0 ? 1 : h;
}




}  // namespace MiniScript

#endif
