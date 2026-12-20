#include "ps2_vu0_mmi.h"

#include "ps2_types.h"

extern s32 av1_fn_00385298(const char *s1, const char *s2);

typedef struct {
    void **data;
    s32 count;
} Vec_22f2b0;

typedef const char *(*NameFn_22f2b0)(u8 *self);

typedef struct {
    u8 pad[0x10];
    s16 adj;
    s16 pad12;
    NameFn_22f2b0 fn;
} VEnt_22f2b0;

static __inline__ void **vec_at_22f2b0(Vec_22f2b0 *v, s32 idx) {
    if (idx < 0) {
        idx = v->count - 1;
    } else if (idx >= v->count) {
        return 0;
    }
    return v->data + idx;
}

s32 func_0022F2B0(u8 *self, const char *name) {
    s32 i = 0;
    if ((*(Vec_22f2b0 **)(self + 0x28))->count > 0) do {
        u8 *elem = (u8 *)*vec_at_22f2b0(*(Vec_22f2b0 **)(self + 0x28), i);
        VEnt_22f2b0 *e = (VEnt_22f2b0 *)*(void **)(elem + 4);
        if (av1_fn_00385298(e->fn(elem + e->adj), name) == 0) return i;
        i++;
    } while (i < (*(Vec_22f2b0 **)(self + 0x28))->count);
    return -1;
}
