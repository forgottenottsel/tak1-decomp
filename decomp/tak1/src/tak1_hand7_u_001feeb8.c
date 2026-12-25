#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern void av1_fn_001c5d20(s32, s32, const char *, f32, f32, f32, s32);
extern s32 av1_fn_00298c70(s32, s32);
extern s32 av1_fn_002c1580(s32);
extern f32 av1_g_0042b848; /* pi / 2 */
extern const char av1_g_003fdce8[]; /* "SwimSurfaceNoThrustThreshold" */
extern const char av1_g_003fdd08[]; /* "SwimSurfaceStrokeSpeed" */
extern const char av1_g_003fdd20[]; /* "SwimSurfaceKickSpeed" */
extern const char av1_g_003fdd38[]; /* "SwimJumpDeltaSpeed" */
extern const char av1_g_004270f0[]; /* "SwimJumpAngle" */
extern const char av1_g_003fdd50[]; /* "SwimMinPropulsionTime" */
extern const char av1_g_003fdd68[]; /* "SwimMaxPropulsionTime" */
extern const char av1_g_003fdd80[]; /* "SwimPropulsionThresholdBuffer" */
extern const char av1_g_003fdda0[]; /* "SwimStillSpriteEmitFrequency" */
extern const char av1_g_003fddc0[]; /* "SwimStillSpriteEmitFreqRandomness" */
extern const char av1_g_003fdde8[]; /* "SwimMoveSpriteEmitFrequency" */
extern const char av1_g_003fde08[]; /* "SwimMoveSpriteEmitFreqRandomness" */
extern const char av1_g_003fde30[]; /* "SwimSpriteEmitSpeedThreshold" */

#define S32AT(o, n) (*(s32 *)PS2_PTR((o) + (n)))
#define F32AT(o, n) (*(f32 *)PS2_PTR((o) + (n)))
#define OWNER(o) S32AT(o, 0)
/* Register a tunable at `off` with its default and its range. */
#define TUNABLE(off, name, unit, def, lo, hi) \
    av1_fn_001c5d20(OWNER(self) + 0x2a8, self + (off), name, def, lo, hi, unit)

/* Swimming state: hook up its sub-states and register the tunable parameters. */
void func_001FEEB8(s32 self) {
    S32AT(self, 0x98) = self + 0xa8;
    S32AT(self, 0x18) = self + 0xb8;
    S32AT(self, 0x8) = self + 0xd8;
    S32AT(self, 0x28) = self + 0xe8;
    S32AT(self, 0x2c) = self + 0xf8;
    TUNABLE(0x128, av1_g_003fdce8, 0, 0.1f, 0.0f, 1.0f);
    TUNABLE(0x12c, av1_g_003fdd08, 1, 3.0f, 0.0f, 10.0f);
    TUNABLE(0x130, av1_g_003fdd20, 1, 2.0f, 0.0f, 10.0f);
    TUNABLE(0x134, av1_g_003fdd38, 1, 5.0f, 0.0f, 30.0f);
    TUNABLE(0x138, av1_g_004270f0, 1, 1.0f, 0.0f, av1_g_0042b848);
    TUNABLE(0x13c, av1_g_003fdd50, 0, 0.5f, 0.0f, 5.0f);
    TUNABLE(0x140, av1_g_003fdd68, 0, 3.0f, 0.0f, 5.0f);
    TUNABLE(0x144, av1_g_003fdd80, 0, 0.5f, 0.0f, 10.0f);
    F32AT(self, 0x188) =
        (f32)av1_fn_002c1580(av1_fn_00298c70(S32AT(S32AT(OWNER(self), 0xa4), 0x168), 0x3e80017)) * 0.00333333341f;
    TUNABLE(0x148, av1_g_003fdda0, 0, 0.4f, 0.0f, 2.0f);
    TUNABLE(0x14c, av1_g_003fddc0, 0, 0.0f, 0.0f, 2.0f);
    TUNABLE(0x150, av1_g_003fdde8, 0, 0.16f, 0.0f, 2.0f);
    TUNABLE(0x154, av1_g_003fde08, 0, 0.0f, 0.0f, 2.0f);
    TUNABLE(0x158, av1_g_003fde30, 0, 2.0f, 0.0f, 10.0f);
}
