#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 p; s32 n; } PtrList;
typedef struct { u8 p0[0x10]; s32 a; s32 b; s32 k; } Lists;
typedef struct { s32 a[2]; s16 o8; s16 i0; s32 f0; s16 o10; s16 i1; s32 f1; s16 o18; s16 i2; s32 f2; s16 o20; s16 i3; s32 f3; s16 o28; s16 i4; s32 f4; } NodeVtable;
typedef struct { u8 p0[0x20]; s32 o20; s32 o24; s32 vt; s32 o2c; s32 node_key; s32 vt2; } Node;
extern s32 av1_fn_00365dc8(s32 a0);
extern s32 av1_fn_00365e28(s32 a0);
extern void av1_fn_00352318(s32 a0, void *a1, s32 a2);
extern s32 av1_fn_00365e30(s32 a0, ps2_u128 a1, s32 *a2, s32 a3, s32 t0);
extern s32 av1_fn_00350ef8(s32 a0, s32 a1);
extern void av1_fn_00350fa8(s32 a0, s32 a1, s32 a2);
extern void av1_fn_003523d8(s32 a0, void *a1);
static __inline__ s32 list_at(const PtrList *l, s32 i) { s32 v; if (i >= l->n || (v = ((s32 *)PS2_PTR(l->p))[i]) == 0) v = 0; else v -= 0x30; return v; }
static __inline__ s32 node_from_link(s32 v) { return v ? v - 0x30 : 0; }
static __inline__ s32 node_key(s32 o) { return ((const Node *)PS2_PTR(o))->node_key; }
static __inline__ void node_remove(s32 o) { const NodeVtable *v = (const NodeVtable *)PS2_PTR(((const Node *)PS2_PTR(o))->vt); PS2_CALLFN(void, (s32), v->f2)(o + v->o18); }
static __inline__ s32 node_update(s32 o, s32 q) { const NodeVtable *v = (const NodeVtable *)PS2_PTR(((const Node *)PS2_PTR(o))->vt2); return PS2_CALLFN(s32, (s32), v->f4)(q + v->o28); }
static __inline__ s32 same_key(s32 a, s32 c) { s32 ka = node_key(a); s32 kc = node_key(c); return kc == ka; }

/* Merges two key-sorted node lists: removes old nodes with no match, updates the current ones and starts newly hit ones. */
void func_00351FF0(s32 w, ps2_u128 q, Lists *c, s32 t) {
    if (*(s32 *)PS2_PTR(w + 0x1a0) != 0 && av1_fn_00365dc8(*(s32 *)PS2_PTR(w + 0x1a0)) != 0) {
        s32 j = 1;
        s32 i;
        s32 o;
        av1_fn_00352318(w, c, av1_fn_00365e28(*(s32 *)PS2_PTR(w + 0x1a0)));
        ((PtrList *)PS2_PTR(c->a))->n = av1_fn_00365e30(*(s32 *)PS2_PTR(w + 0x1a0), q, (s32 *)PS2_PTR(((PtrList *)PS2_PTR(c->a))->p), c->k, 1);
        o = list_at((PtrList *)PS2_PTR(c->b), 0);
        for (i = 0; i < ((PtrList *)PS2_PTR(c->a))->n; i++) {
            s32 e = node_from_link(((s32 *)PS2_PTR(((PtrList *)PS2_PTR(c->a))->p))[i]);
            s32 m = e + 0x30;
            s32 hit;
            s32 had;
            while (o != 0 && node_key(o) < node_key(e)) {
                node_remove(o);
                o = list_at((PtrList *)PS2_PTR(c->b), j++);
            }
            hit = av1_fn_00350ef8(e, t);
            had = ((const Node *)PS2_PTR(e))->o20 != 0;
            if (node_update(e, m) == 0) {
                node_remove(e);
            } else if (hit != 0 && had == 0) {
                av1_fn_00350fa8(e, w, t);
            }
            if (o != 0 && same_key(e, o)) o = list_at((PtrList *)PS2_PTR(c->b), j++);
        }
        while (o != 0) {
            node_remove(o);
            o = list_at((PtrList *)PS2_PTR(c->b), j++);
        }
        av1_fn_003523d8(w, c);
    }
}
