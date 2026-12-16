// Smash Remix gameplay toggles ported natively (hitstun / hitlag / DI). Read by the decomp via C hooks.
// Online, every peer uses the host's values (packed into the netplay settings bits).
#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
float port_remix_hitstun_divisor(int is_vs);                              /* vanilla 1.875 */
int port_remix_hitlag_params(int is_vs, float *mul, float *constant);     /* 0 = vanilla */
float port_remix_di_mul(int is_vs, float vanilla);                        /* vanilla 2.1 (US) */
/* Local choices packed for netplay: bit0 Remix on, bit1 hitstun melee, bits2-4 hitlag, bits5-6 DI. */
uint32_t port_remix_local_bits(void);
#ifdef __cplusplus
}
#endif
