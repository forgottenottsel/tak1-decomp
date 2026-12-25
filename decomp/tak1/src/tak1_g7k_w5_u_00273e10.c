#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_0021d348(void *a0);
extern void av1_fn_00273840(u8 *obj, s32 flags);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct {
    s32 data; /* u8 ** */
    s32 count;
    s32 cap;
    s32 pad;
    u8 flag;
} Vec;

typedef struct {
    s32 v; /* Vec * */
    s32 active;
} SubVec;

static inline u8 **vec_get(Vec *v, s32 idx) {
    if (idx < 0) {
        idx = v->count - 1;
    } else if (idx >= v->count) {
        return 0;
    }
    return &((u8 **)PS2_PTR(v->data))[idx];
}

static inline void vec_destroy(Vec *v) {
    if (v != 0) {
        if (v->data != 0) {
            av1_fn_0021d2b8((u8 **)PS2_PTR(v->data));
        }
        av1_fn_0021d2b8(v);
    }
}

static inline void subvec_destroy(SubVec *sv) {
    s32 i;
    Vec *v;

    if (sv->active != 0) {
        u32 n = (u32)((Vec *)PS2_PTR(sv->v))->count;
        for (i = 0; (u32)i < n; i++) {
            u8 **slot = vec_get((Vec *)PS2_PTR(sv->v), i);
            if (*slot != 0) {
                av1_fn_00273840(*slot, 3);
            }
        }
    }

    v = (Vec *)PS2_PTR(sv->v);
    if (v->flag != 0) {
        if (v->data != 0) {
            av1_fn_00380e38((u8 **)PS2_PTR(v->data), 0, (u32)(v->cap * 4));
        }
    }
    v->count = 0;

    vec_destroy((Vec *)PS2_PTR(sv->v));
}

void func_00273E10(u8 *self, s32 flags) {
    Vec *v;
    s32 i;
    s32 count;

    subvec_destroy((SubVec *)(self + 0x1c));

    v = *(Vec **)(self + 8);
    if (v != 0) {
        count = v->count;
        for (i = 0; i < count; i++) {
            u8 **slot = &((u8 **)PS2_PTR((*(Vec **)(self + 8))->data))[i];
            if (*slot != 0) {
                av1_fn_0021d348(*slot);
            }
        }
        vec_destroy(*(Vec **)(self + 8));
        *(Vec **)(self + 8) = 0;
    }

    if (flags & 1) {
        av1_fn_0021d2b8(self);
    }
}
