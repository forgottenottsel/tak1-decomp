#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00354210(void *self);
extern void *av1_fn_0034e2e0(void *a0, void *a1);

#if defined(__mips__)
typedef struct {
    void **data;
    s32 count;
} Vec_3493a0;

static __inline__ void **vec_at_3493a0(Vec_3493a0 *v, s32 idx) {
    if (idx < 0) {
        idx = v->count - 1;
    } else if (idx >= v->count) {
        return NULL;
    }
    return v->data + idx;
}

static __inline__ s32 vec_count_3493a0(Vec_3493a0 *v) {
    return v->count;
}

void func_003493A0(u8 *o, s32 flag) {
    s32 i;
    if (o[0x180] == 0) {
        return;
    }
    o[0x180] = 0;
    for (i = 0; i < vec_count_3493a0(*(Vec_3493a0 **)(o + 0x184)); i++) {
        av1_fn_00354210(*vec_at_3493a0(*(Vec_3493a0 **)(o + 0x184), i));
    }
    av1_fn_0034e2e0(o + 0xc8, NULL);
    if (flag != 0) {
        av1_fn_0034e2e0(o, NULL);
    }
}
#else
static s32 rd32_3493a0(const void *p, s32 off) {
    return *(const s32 *)((const u8 *)p + off);
}

void func_003493A0(u8 *o, s32 flag) {
    s32 i;
    if (o[0x180] == 0) {
        return;
    }
    o[0x180] = 0;
    for (i = 0; i < rd32_3493a0(PS2_PTR(rd32_3493a0(o, 0x184)), 4); i++) {
        u8 *v = (u8 *)PS2_PTR(rd32_3493a0(o, 0x184));
        s32 n = rd32_3493a0(v, 4);
        s32 idx = i < 0 ? n - 1 : i;
        void *e = NULL;
        if (idx < n) {
            e = PS2_PTR(rd32_3493a0(PS2_PTR(rd32_3493a0(v, 0)), idx * 4));
        }
        av1_fn_00354210(e);
    }
    av1_fn_0034e2e0(o + 0xc8, NULL);
    if (flag != 0) {
        av1_fn_0034e2e0(o, NULL);
    }
}
#endif
