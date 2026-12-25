#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 p);
extern void av1_fn_00380c84(s32 dst, s32 src, s32 n);
extern void av1_fn_00380d34(s32 dst, s32 src, s32 n);
extern void av1_fn_00380e38(s32 dst, s32 val, u32 len);

typedef struct {
    u8 b[4];
} H2W;

typedef struct {
    u8 a, b;
    u16 flags;
} __attribute__((packed)) H2Hdr;

typedef struct {
    s32 data;
    s32 count;
    s32 cap;
    s32 grow;
    u8 zero;
} H2Vec;

#define S32AT(o, off) (*(s32 *)PS2_PTR((o) + (off)))
#define VFN(vt, off) S32AT(vt, (off) + 4)
#define VDELTA(vt, off) (*(s16 *)PS2_PTR((vt) + (off)))

static inline void h2vec_insert(H2Vec *v, s32 idx, H2W *item) {
    s32 dst, n;
    if (v->count == v->cap) {
        s32 oldb = idx * 4;
        s32 newb = (idx + v->grow) * 4;
        s32 p = av1_fn_0021d208(newb);
        if (p == 0) return;
        if (v->data) av1_fn_00380c84(p, v->data, oldb);
        if (v->data) av1_fn_0021d2b8(v->data);
        v->data = p;
        v->cap = v->cap + v->grow;
        if (v->zero) av1_fn_00380e38(p + oldb, 0, newb - oldb);
    }
    dst = v->data + idx * 4;
    n = v->count - idx;
    if (n) av1_fn_00380d34(dst + 4, dst, n * 4);
    *(H2W *)PS2_PTR(dst) = *item;
    v->count++;
}

s32 func_0034CFB8(s32 o, s32 key, s32 hdr, s32 out) {
    s32 e, it;
    H2Vec *v;
    ((H2Hdr *)PS2_PTR(hdr))->flags |= 1;
    e = PS2_CALLFN(s32, (s32), VFN(S32AT(o, 0x20), 0x140))(o + VDELTA(S32AT(o, 0x20), 0x140));
    if (e == 0) return 0;
    if (PS2_CALLFN(s32, (s32, s32), VFN(S32AT(e, 0xc), 0x10))(e + VDELTA(S32AT(e, 0xc), 0x10), key) == 0) {
        *(u8 *)PS2_PTR(e + 4) = 1;
        PS2_CALLFN(void, (s32, s32), VFN(S32AT(o, 0x20), 0x150))(o + VDELTA(S32AT(o, 0x20), 0x150), e);
        return 0;
    }
    v = (H2Vec *)PS2_PTR(S32AT(o, 0));
    it = e;
    h2vec_insert(v, v->count, (H2W *)&it);
    *(s32 *)PS2_PTR(out) = e;
    return 1;
}
