#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00365dc8(s32);
extern void av1_fn_00351ee0(s32, s32);
extern s32 av1_fn_00365e30(s32, ps2_u128, s32, s32, s32);
extern void av1_fn_00351f50(s32, s32, f32);
extern f32 av1_fn_00362ec0(s32, void *);
extern void av1_fn_00362368(s32, s32);

#define S32AT(o, n) (*(s32 *)PS2_PTR((o) + (n)))
#define F32AT(o, n) (*(f32 *)PS2_PTR((o) + (n)))

/* Zone.isActive() */
static __inline__ s32 zone_active(s32 zone) {
    s32 vt = S32AT(zone, 4);
    return PS2_CALLFN(s32, (s32), S32AT(vt, 0x2c))(zone + *(s16 *)PS2_PTR(vt + 0x28));
}

/* Play the sound of the smallest active zone around `pos`, or the default sound outside all zones. */
void func_00351D90(s32 self, ps2_u128 pos) {
    s32 best;
    if (S32AT(self, 0xd4) != 0 && av1_fn_00365dc8(S32AT(self, 0xd4)) != 0) {
        av1_fn_00351ee0(self, av1_fn_00365dc8(S32AT(self, 0xd4)));
        if (S32AT(self, 0xdc) != 0) {
            s32 i;
            s32 n;
            best = 0;
            n = av1_fn_00365e30(S32AT(self, 0xd4), pos, S32AT(self, 0xdc), S32AT(self, 0xe0), 0);
            for (i = 0; i < n; i++) {
                s32 zone = ((s32 *)PS2_PTR(S32AT(self, 0xdc)))[i];
                if (zone_active(zone) && (best == 0 || F32AT(zone, 0x60) < F32AT(best, 0x60))) best = zone;
            }
            if (best != 0) goto found;
        }
    }
    av1_fn_00351f50(self, S32AT(self, 0xe4), F32AT(self, 0xe8));
    return;
found:
    {
        s32 sound = S32AT(best, 0x64);
        av1_fn_00351f50(self, sound, av1_fn_00362ec0(best, &pos));
        av1_fn_00362368(self + 0xf4, best + 0x78);
    }
}
