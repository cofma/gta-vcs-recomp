// See vcs_boot_seed.h.
//
// FUN_00408028 seeds the game's random numbers (a Mersenne Twister, FUN_00408118 / FUN_004081A8, whose first output
// becomes the Park-Miller seed at 0x48A5B8 that FUN_00408058 - the game's rand - steps). FUN_0021C5E8, the start-up,
// calls it with GetTimerSystemTime (FUN_0046E278: the T0 count and its overflow count), from 0x21C878 (return address
// 0x21C880). On the PS2 the disc and the boot's timing put that count somewhere new each time; here the EE timers count
// the scheduler's guest cycles, which come out the same at that point every start. Found 2026-12-02 through the radio:
// the stations' stop positions (music manager 0x4E41E0, records from +0x18) are rerolled from rand at a new game and
// at a load (FUN_00188A20), and came out identical on every start of the same card.
//
// The other two callers (0x437448, 0x4361E8) seed from a structure's +0x230 on purpose and are left alone. The hook
// works before the original and then calls it (docs/DECISIONS.md: hooks on recompiled functions).
#include "game/vcs_boot_seed.h"

#include "platform/platform.h"
#include "ps2_runtime.h"
#include "ps2_runtime_macros.h"

#include <cstdio>
#include <cstdlib>
#include <random>

namespace vcs
{
    namespace
    {
        constexpr uint32_t kSeed = 0x00408028u;
        constexpr uint32_t kStartupReturn = 0x0021C880u; // after the call in FUN_0021C5E8

        PS2Runtime::RecompiledFunction g_origSeed = nullptr;

        PS2_GUEST_CC void seed(uint8_t *rdram, R5900Context *ctx, PS2Runtime *runtime)
        {
            if (GPR_U32(ctx, 31) == kStartupReturn)
            {
                // VCS_FIXED_SEED=1: the timer's seed; =0: mixed even in a hidden run (checks); unset: hidden runs fixed
                const char *env = std::getenv("VCS_FIXED_SEED");
                const bool fixed = env && *env ? env[0] != '0' : platform::windowHidden();
                if (!fixed)
                {
                    const uint32_t timer = GPR_U32(ctx, 4);
                    const uint32_t mixed = timer ^ std::random_device{}();
                    SET_GPR_U32(ctx, 4, mixed);
                    std::fprintf(stderr, "[boot-seed] random numbers seeded with 0x%08x (the timer's 0x%08x)\n", mixed, timer);
                }
            }
            g_origSeed(rdram, ctx, runtime);
        }
    }

    void installBootSeedHook(PS2Runtime &runtime)
    {
        if ((g_origSeed = runtime.lookupFunction(kSeed)))
            runtime.replaceFunction(kSeed, &seed);
        else
            std::fprintf(stderr, "[boot-seed] 0x%x not found: the same random numbers every start\n", kSeed);
    }
}
