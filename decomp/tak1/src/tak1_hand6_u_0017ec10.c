#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(s32 p);
extern s32 av1_fn_002be098(s32 a0, s32 a1);
extern void av1_fn_00380c84(s32 dst, s32 src, s32 n);
extern void av1_fn_00380d34(s32 dst, s32 src, s32 n);
extern void av1_fn_00380e38(s32 dst, s32 val, u32 len);

typedef struct {
    u8 b[4];
} H2W;

typedef struct {
    s32 data;
    s32 count;
    s32 cap;
    s32 grow;
    u8 zero;
} H2Vec;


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

void func_0017EC10(s32 a0, s32 a1) {
    s32 it = av1_fn_002be098(a0, a1);
    H2Vec *v = (H2Vec *)PS2_PTR(av1_fn_002be098(a0, a1));
    h2vec_insert(v, v->count, (H2W *)&it);
}
