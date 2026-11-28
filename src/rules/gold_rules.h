#pragma once
#include <cstdint>

// Utility.dll StashGold=400000 at RVA 0x1090:
//   level > 30 ? (level / 2 + 1) * StashGold : (level / 10 + 1) * StashGold
// Two adaptations, both protecting existing gold:
//  - never below D2R's 2 500 000, because D2R zeroes a balance above the limit on load;
//  - never above what the goldbank field can save (CSvBits 25).
inline constexpr int kD2RBankLimit = 2500000;
inline constexpr int kSavedBankLimit = (1 << 25) - 1;

constexpr int personalBankLimit(int level) noexcept {
    if (level <= 0) return kD2RBankLimit;
    const int64_t steps = level > 30 ? level / 2 + 1 : level / 10 + 1;
    const int64_t limit = steps * 400000;
    if (limit < kD2RBankLimit) return kD2RBankLimit;
    if (limit > kSavedBankLimit) return kSavedBankLimit;
    return static_cast<int>(limit);
}

static_assert(personalBankLimit(0) == 2500000);
static_assert(personalBankLimit(30) == 2500000);
static_assert(personalBankLimit(31) == 6400000);
static_assert(personalBankLimit(48) == 10000000);
static_assert(personalBankLimit(1023) == 33554431);
