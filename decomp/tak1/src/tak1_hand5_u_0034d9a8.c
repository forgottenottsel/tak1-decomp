#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_00380d34(void *dst, const void *src, s32 n, s32 a3);
extern void *av1_fn_00380e38(void *dst, s32 c, s32 n);

typedef struct {
    s32 data; /* s32 * */
    s32 count;
    s32 cap;
    s32 pad;
    u8 clear;
} PtrVec_34d9a8;

#define W_34d9a8(p, o) (*(s32 *)PS2_PTR((p) + (o)))

static __inline__ s32 *at_34d9a8(PtrVec_34d9a8 *v, s32 i) {
    if (i >= 0) {
        if (i >= v->count) return NULL;
    } else {
        i = v->count - 1;
    }
    return &((s32 *)PS2_PTR(v->data))[i];
}

static __inline__ void remove_34d9a8(PtrVec_34d9a8 *v, s32 i) {
    s32 *p;
    s32 n;
    if (i >= 0) {
        if (i < v->count) goto ok;
        return;
    }
    i = v->count - 1;
ok:
    {
        s32 j = i + 1;
        p = ((s32 *)PS2_PTR(v->data)) + i;
        n = v->count - j;
    }
    if (n > 0) {
        av1_fn_00380d34(p, p + 1, n << 2, i);
    }
    v->count--;
    if (v->clear) {
        av1_fn_00380e38(&((s32 *)PS2_PTR(v->data))[v->count], 0, 4);
    }
}

void func_0034D9A8(s32 self) {
    s32 i;
    for (i = ((PtrVec_34d9a8 *)PS2_PTR(W_34d9a8(self, 0)))->count - 1; i >= 0; i--) {
        s32 e = *at_34d9a8((PtrVec_34d9a8 *)PS2_PTR(W_34d9a8(self, 0)), i);
        s32 vt;
        if (*(u8 *)PS2_PTR(e + 4) == 0) return;
        vt = W_34d9a8(self, 0x20);
        PS2_CALLFN(void, (s32, s32), W_34d9a8(vt, 0x154))(self + *(s16 *)PS2_PTR(vt + 0x150), e);
        if (W_34d9a8(self, 4) != 0) {
            s32 *p = at_34d9a8((PtrVec_34d9a8 *)PS2_PTR(W_34d9a8(self, 0)), i);
            if (p != NULL && *p != 0) {
                s32 o = *p;
                s32 ovt = W_34d9a8(o, 0xc);
                PS2_CALLFN(void, (s32, s32), W_34d9a8(ovt, 0x1c))(o + *(s16 *)PS2_PTR(ovt + 0x18), 3);
            }
        }
        remove_34d9a8((PtrVec_34d9a8 *)PS2_PTR(W_34d9a8(self, 0)), i);
    }
}
