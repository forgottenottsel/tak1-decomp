#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d098(s32 self);
extern s32 av1_fn_00285580(s32 self);
extern void av1_fn_002ae948(s32 self, s32 on);

#define W_268098(p, o) (*(s32 *)PS2_PTR((p) + (o)))

/* Virtual slot 0 of a pool user: tells it what happened to its block. */
static inline void notify_268098(s32 o, s32 what) {
    s32 vt = W_268098(o, 0x10);
    PS2_CALLFN(void, (s32, s32), W_268098(vt, 0xc))(o + *(s16 *)PS2_PTR(vt + 8), what);
}

/* Takes an object off the owner's list, shuts it down and frees its pool block. */
void func_00268098(s32 owner, s32 obj) {
    s32 list = owner + 0x10;
    s32 use;

    if (W_268098(list, 0) == obj) {
        W_268098(list, 0) = W_268098(obj, 0x18c);
    } else {
        W_268098(W_268098(obj, 0x188), 0x18c) = W_268098(obj, 0x18c);
    }
    if (W_268098(list, 4) == obj) {
        W_268098(list, 4) = W_268098(obj, 0x188);
    } else {
        W_268098(W_268098(obj, 0x18c), 0x188) = W_268098(obj, 0x188);
    }
    W_268098(obj, 0x188) = 0;
    W_268098(obj, 0x18c) = 0;
    W_268098(list, 0xc)--;
    av1_fn_002ae948(obj, 0);
    av1_fn_00285580(obj);
    use = W_268098(obj, 0x180);
    if (use != 0) {
        if (W_268098(use, 0) != 0) {
            s32 pool;
            notify_268098(use, 2);
            pool = W_268098(use, 0);
            if (W_268098(use, 0xc) == W_268098(pool, 0xc)) {
                s32 prev = W_268098(use, 4);
                W_268098(pool, 0x10) = prev;
                if ((u32)prev == 0xffffffffU) {
                    W_268098(pool, 0xc) = 0;
                } else {
                    s32 b = W_268098(pool, 0) + prev;
                    s32 top = W_268098(b, 0xc);
                    W_268098(pool, 0xc) = top;
                    W_268098(b, 8) = top;
                }
            } else {
                W_268098(W_268098(pool, 0) + W_268098(use, 8), 4) = W_268098(use, 4);
                if ((u32)W_268098(use, 4) != 0xffffffffU) {
                    W_268098(W_268098(pool, 0) + W_268098(use, 4), 8) = W_268098(use, 8);
                }
            }
        } else {
            notify_268098(use, 3);
        }
    }
    av1_fn_0021d098(obj);
}
