// Smash Remix gameplay toggles ported natively (hitstun / hitlag). Read by the decomp via C hooks.
#pragma once
#ifdef __cplusplus
extern "C" {
#endif
/* Divisor applied to knockback to get hitstun (vanilla 1.875). */
float port_remix_hitstun_divisor(void);
/* Hitlag = (damage * mul) + constant. Returns 0 when vanilla is in effect. */
int port_remix_hitlag_params(float *mul, float *constant);
#ifdef __cplusplus
}
#endif
