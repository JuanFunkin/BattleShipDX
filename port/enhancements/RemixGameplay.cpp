#include "RemixGameplay.h"
#include "ModSwitch.h"
#include "../netplay/netplay.h"
#include "libultraship/bridge/consolevariablebridge.h"

// Modes follow Smash Remix's Toggles: hitstun 0 Normal / 1 Melee; hitlag 0 Normal / 1 Japanese / 2 Melee / 3 Ultimate / 4 None.
// Always vanilla during online matches (not synced yet) and when Smash Remix is switched off.
static bool Active() {
    return ssb64::modswitch::RemixEnabled() && !np_match_active();
}

extern "C" float port_remix_hitstun_divisor(void) {
    if (!Active()) return 1.875F;
    return CVarGetInteger("gMods.Remix.Hitstun", 0) == 1 ? 2.5F : 1.875F;
}

extern "C" int port_remix_hitlag_params(float *mul, float *constant) {
    if (!Active()) return 0;
    switch (CVarGetInteger("gMods.Remix.Hitlag", 0)) {
        case 1: *mul = 1.0F / 3.0F; *constant = 4.0F; return 1;
        case 2: *mul = 1.0F / 3.0F; *constant = 3.0F; return 1;
        case 3: *mul = 0.65234375F; *constant = 6.0F; return 1;
        case 4: *mul = 0.0F; *constant = 0.0F; return 1;
        default: return 0;
    }
}
