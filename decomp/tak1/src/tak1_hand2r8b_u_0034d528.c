#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_0034c238(void *a0, s32 a1);
extern void av1_fn_0034fc18(void *self);
extern s32 av1_fn_0034c228(void *p0);

#if defined(__mips__)
typedef struct {
    void **data;
    s32 count;
} Vec_0034d528;

static __inline__ void **vec_at_0034d528(Vec_0034d528 *v, s32 idx) {
    if (idx < 0) {
        idx = v->count - 1;
    } else if (idx >= v->count) {
        return NULL;
    }
    return v->data + idx;
}

static __inline__ s32 vec_count_0034d528(Vec_0034d528 *v) {
    return v->count;
}

void func_0034D528(void *self) {
    s32 i;
    for (i = 0; i < vec_count_0034d528(*(Vec_0034d528 **)self); i++) {
        void *e = *vec_at_0034d528(*(Vec_0034d528 **)self, i);
        s32 j;
        for (j = 0; j < av1_fn_0034c228(e); j++) {
            void *c;
            if ((c = av1_fn_0034c238(e, j)) != NULL) {
                av1_fn_0034fc18(c);
            }
        }
    }
}
#else
static s32 rd32_0034d528(const void *p, s32 off) {
    return *(const s32 *)((const u8 *)p + off);
}

void func_0034D528(void *self) {
    s32 i;
    for (i = 0; i < rd32_0034d528(PS2_PTR(rd32_0034d528(self, 0)), 4); i++) {
        u8 *v = (u8 *)PS2_PTR(rd32_0034d528(self, 0));
        s32 n = rd32_0034d528(v, 4);
        s32 idx = i;
        void *e = NULL;
        if (idx < 0) {
            idx = n - 1;
        }
        if (idx < n) {
            e = PS2_PTR(rd32_0034d528(PS2_PTR(rd32_0034d528(v, 0)), idx * 4));
        }
        {
            s32 j;
            for (j = 0; j < av1_fn_0034c228(e); j++) {
                void *c = av1_fn_0034c238(e, j);
                if (c != NULL) {
                    av1_fn_0034fc18(c);
                }
            }
        }
    }
}
#endif
