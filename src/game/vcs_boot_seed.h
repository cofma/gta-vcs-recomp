// The game's random numbers seeded differently each start, as on the PS2 (docs/game-internals.md 9).
#pragma once

class PS2Runtime;

namespace vcs
{
    // At start-up the game seeds its random numbers from the EE timer (GetTimerSystemTime). Here that timer counts
    // guest cycles, the same at that point every start, so every session rolled the same numbers: the radio stations
    // began at the same places each time. The start-up seed gets the host's entropy mixed in; hidden test runs and
    // VCS_FIXED_SEED=1 keep the timer's seed (reproducible runs); VCS_FIXED_SEED=0 mixes it in a hidden run too.
    void installBootSeedHook(PS2Runtime &runtime);
}
