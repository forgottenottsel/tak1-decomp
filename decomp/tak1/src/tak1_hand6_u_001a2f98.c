#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002a8b38(s32 id);
extern s32 av1_fn_002a8ba0(s32 id);

#define W_1a2f98(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F_1a2f98(p, o) (*(f32 *)PS2_PTR((p) + (o)))

/* Picks the emitter set for the current direction: hides the other set, then shows or hides each
 * emitter of the active set by comparing its threshold with the current level. */
void func_001A2F98(s32 self) {
    f32 dir;
    f32 level;
    s32 off_ids;
    s32 off_n;
    s32 on_ids;
    s32 on_n;
    s32 on_rec;
    s32 i;
    s32 p;

    PS2_MMI_W0_F(dir, *(ps2_u128 *)PS2_PTR(self + 0x2c0));
    if (dir > 0.0f) {
        level = F_1a2f98(self, 0x61c);
        off_n = W_1a2f98(self, 0x6dc);
        on_ids = self + 0x6d0;
        on_n = W_1a2f98(self, 0x6e0);
        on_rec = self + 0x764;
        off_ids = self + 0x6c4;
    } else {
        level = F_1a2f98(self, 0x5f8);
        off_n = W_1a2f98(self, 0x6e0);
        on_ids = self + 0x6c4;
        on_n = W_1a2f98(self, 0x6dc);
        on_rec = self + 0x740;
        off_ids = self + 0x6d0;
    }
    for (i = 0; i < off_n; i++) {
        av1_fn_002a8ba0(W_1a2f98(off_ids, i * 4));
    }
    p = on_ids;
    for (i = 0; i < on_n; i++) {
        if (F_1a2f98(on_rec, 4) > level) {
            av1_fn_002a8b38(W_1a2f98(p, 0));
        } else {
            av1_fn_002a8ba0(W_1a2f98(p, 0));
        }
        p += 4;
        on_rec += 12;
    }
}
