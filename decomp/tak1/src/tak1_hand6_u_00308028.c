#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Vec_308028 { s32 data; s32 size; s32 cap; s32 grow; u8 zero; } Vec_308028;
typedef struct B4_308028 { u8 b[4]; } B4_308028;

extern s32 av1_fn_0021d208(s32 n);
extern s32 av1_fn_0021d2b8(s32 p);
extern void av1_fn_0021d348(s32 p);
extern s32 av1_fn_002be150(void *a0, s32 a1, void *owned);
extern s32 av1_fn_002c6370(s32 a0, s32 a1, s32 a2);
extern void av1_fn_00380c84(s32 dst, s32 src, s32 n);
extern void av1_fn_00380d34(s32 dst, s32 src, s32 n);
extern s32 av1_fn_00380e38(s32 dst, s32 c, s32 n);
extern s32 av1_g_0042ae8c;

void func_00308028(void *a0, s32 a1) {
    struct { u8 owned; s32 id; } t;
    s32 name = av1_fn_002be150(a0, a1, &t.owned);
    s32 self = *(s32 *)PS2_PTR(PS2_ADDR(a0) + 200);
    Vec_308028 *v = (Vec_308028 *)PS2_PTR(self + 1568);
    s32 at;
    s32 p;
    s32 n;
    B4_308028 *val;
    s32 id;
    s32 cap;
    id = av1_fn_002c6370(av1_g_0042ae8c, name, -1);
    at = v->size;
    val = (B4_308028 *)&t.id;
    cap = v->cap;
    t.id = id;
    if (at == cap) {
        s32 used = at << 2;
        s32 bytes = (at + v->grow) << 2;
        s32 nd = av1_fn_0021d208(bytes);
        if (nd == 0) goto done;
        if (v->data != 0) {
            av1_fn_00380c84(nd, v->data, used);
            if (v->data != 0) av1_fn_0021d2b8(v->data);
        }
        v->data = nd;
        v->cap = v->cap + v->grow;
        if (v->zero) av1_fn_00380e38(nd + used, 0, bytes - used);
    }
    p = v->data + (at << 2);
    n = v->size - at;
    if (n != 0) av1_fn_00380d34(p + 4, p, n << 2);
    *(B4_308028 *)PS2_PTR(p) = *val;
    v->size++;
done:
    if (t.owned && name != 0) av1_fn_0021d348(name);
}
