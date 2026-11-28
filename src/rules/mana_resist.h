#pragma once
#include <algorithm>
#include <cstdint>

// Source D2Game.dll RVA 0x8fc08/0x8fc20/0x8fc23 proves base 75, ceiling 95.
// Its drain descriptor at RVA 0x10f248 has resist=391 but maximum=4232,
// not the TXT's 392. Here the correct maximum stat is used deliberately:
// this repairs the legacy descriptor bug rather than reproducing its 75 cap.
constexpr int manaDrainAfterResistance(int damage, int resistance, int maximumBonus) noexcept {
    if (damage <= 0) return damage;
    const int cap = std::clamp(75 + std::clamp(maximumBonus, 0, 20), 0, 95);
    const int effective = std::clamp(resistance, -100, cap);
    const int64_t result = static_cast<int64_t>(damage) * (100 - effective) / 100;
    return static_cast<int>(std::min(result, int64_t{2147483647}));
}

// Second engine path (D2R MissMode.cpp, RVA 0x452b10): a missile damage function
// removes a percentage of a player's current mana directly through the stat setter,
// bypassing the damage-block field handled above. The hook observes current mana
// before/after the original call and re-applies only the resisted part.
// Returns the corrected current mana (1/256 units); never below zero.
constexpr int manaAfterDirectDrain(int before, int after, int resistance, int maximumBonus) noexcept {
    if (after >= before) return after;
    const int64_t drained = static_cast<int64_t>(before) - after;
    const int resisted = manaDrainAfterResistance(static_cast<int>(std::min(drained, int64_t{2147483647})), resistance, maximumBonus);
    return static_cast<int>(std::max<int64_t>(int64_t{before} - resisted, 0));
}
