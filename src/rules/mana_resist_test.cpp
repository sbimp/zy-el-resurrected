#include "mana_resist.h"
#include <cassert>
#include <iostream>
int main() {
    static_assert(manaDrainAfterResistance(1000, 0, 0) == 1000);
    static_assert(manaDrainAfterResistance(1000, 5, 0) == 950);
    static_assert(manaDrainAfterResistance(1000, 254, 20) == 50);
    static_assert(manaDrainAfterResistance(1000, 254, 0) == 250);
    static_assert(manaDrainAfterResistance(1000, 100, 19) == 60);
    static_assert(manaDrainAfterResistance(1000, -50, 0) == 1500);
    static_assert(manaDrainAfterResistance(0, 95, 20) == 0);
    static_assert(manaDrainAfterResistance(-1, 95, 20) == -1);
    static_assert(manaDrainAfterResistance(2147483647, -100, 0) == 2147483647);
    // Direct percent drain (second engine path): only the removed part is resisted.
    static_assert(manaAfterDirectDrain(10000, 9000, 0, 0) == 9000);
    static_assert(manaAfterDirectDrain(10000, 9000, 50, 0) == 9500);
    static_assert(manaAfterDirectDrain(10000, 9000, 254, 20) == 9950);
    static_assert(manaAfterDirectDrain(10000, 0, 75, 0) == 7500);
    static_assert(manaAfterDirectDrain(10000, 10000, 95, 20) == 10000);
    static_assert(manaAfterDirectDrain(10000, 12000, 95, 20) == 12000);
    static_assert(manaAfterDirectDrain(1000, 500, -100, 0) == 0);
    static_assert(manaAfterDirectDrain(2147483647, 0, 0, 0) == 0);
    int directCases = 0;
    for (int rank=0; rank<=250; ++rank) {
        const int resist = rank ? 5 + rank - 1 : 0;
        const int cap = std::min(rank/5,20);
        for (int before : {0, 256, 25600, 2147483647})
            for (int percent : {1, 50, 100}) {
                const int after = static_cast<int>(before - static_cast<int64_t>(before) * percent / 100);
                const int fixed = manaAfterDirectDrain(before, after, resist, cap);
                assert(fixed >= after && fixed <= before);
                ++directCases;
            }
    }
    for (int rank=0; rank<=1023; ++rank) {
        const int resist = rank ? 5 + rank - 1 : 0;
        const int cap = std::min(rank/5,20);
        for (int damage : {1, 256, 1000, 1000000, 2147483647}) {
            const int after=manaDrainAfterResistance(damage,resist,cap);
            assert(after>=0 && after<=damage);
        }
    }
    std::cout << "Mana resistance: 9 boundary cases and 5120 rank/damage cases passed\n";
    std::cout << "Direct percent drain: 8 boundary cases and " << directCases << " rank/mana cases passed\n";
}
