#include "RemixGameplay.h"
#include "ModSwitch.h"
#include "libultraship/bridge/consolevariablebridge.h"

extern "C" int np_setting_override(int bit, int local);

// Remix Toggles values: hitstun 0 Normal / 1 Melee; hitlag 0 Normal / 1 Japanese / 2 Melee / 3 Ultimate / 4 None;
// DI 0 Normal / 1 Japanese / 2 Ultimate. Remix keeps them vanilla in 1P (Classic/Bonus): the decomp passes is_vs.
static const int kBase = 8; // first netplay settings bit used here

static int Clamp(int v, int hi) { return v < 0 || v > hi ? 0 : v; }

extern "C" uint32_t port_remix_local_bits(void) {
    if (!ssb64::modswitch::RemixEnabled()) return 0;
    uint32_t b = 1u;
    b |= (uint32_t)Clamp(CVarGetInteger("gMods.Remix.Hitstun", 0), 1) << 1;
    b |= (uint32_t)Clamp(CVarGetInteger("gMods.Remix.Hitlag", 0), 4) << 2;
    b |= (uint32_t)Clamp(CVarGetInteger("gMods.Remix.DI", 0), 2) << 5;
    return b;
}

// Effective bits: the host's during an online match, the local ones otherwise.
static uint32_t Bits() {
    const uint32_t local = port_remix_local_bits();
    uint32_t b = 0;
    for (int i = 0; i < 7; i++) b |= (uint32_t)np_setting_override(kBase + i, (local >> i) & 1u) << i;
    return (b & 1u) ? b : 0;
}

extern "C" float port_remix_hitstun_divisor(int is_vs) {
    if (!is_vs) return 1.875F;
    return ((Bits() >> 1) & 1u) ? 2.5F : 1.875F;
}

extern "C" int port_remix_hitlag_params(int is_vs, float *mul, float *constant) {
    if (!is_vs) return 0;
    switch ((Bits() >> 2) & 7u) {
        case 1: *mul = 1.0F / 3.0F; *constant = 4.0F; return 1;
        case 2: *mul = 1.0F / 3.0F; *constant = 3.0F; return 1;
        case 3: *mul = 0.65234375F; *constant = 6.0F; return 1;
        case 4: *mul = 0.0F; *constant = 0.0F; return 1;
        default: return 0;
    }
}

extern "C" float port_remix_di_mul(int is_vs, float vanilla) {
    if (!is_vs) return vanilla;
    switch ((Bits() >> 5) & 3u) {
        case 1: return 1.5F;         // Japanese
        case 2: return 0.59765625F;  // Ultimate (weaker, as in Remix)
        default: return vanilla;
    }
}
