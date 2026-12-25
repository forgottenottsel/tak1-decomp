#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 a; s32 b; } Pair;
typedef struct { u16 kind; u16 name; s32 p4; u32 flags; s32 extra_off; s32 o10; s32 o14; u8 id[0xc]; s32 o24; s32 n; Pair pairs[1]; } ItemHeader;
typedef struct { s32 a; s32 b; s32 c; s32 d; } ItemEntry;
typedef struct { u8 p0[0x24]; s32 vt; s32 data; s32 a; s32 b; } SubObject;
extern void av1_fn_0039abb0(void *a0, const void *a1);
extern s32 av1_fn_0037bf08(const void *a0, s32 a1);
extern void av1_fn_0037c188(void *a0, s32 a1, s32 a2, void *a3, s32 t0, s32 t1, const void *t2, s32 t3, s32 s0, s32 s1);
extern const u8 av1_g_0041e190[];
static __inline__ const u8 *item_extra(const ItemHeader *h) { if (h->flags & 0x800000) return (const u8 *)h + h->extra_off; return 0; }
static __inline__ const u8 *item_entries(const ItemHeader *h) { const u8 *p = (const u8 *)&h->n; if (h->flags & 0x800000) { p = (const u8 *)h->pairs; p += h->n * 8; } return p; }
static __inline__ const ItemEntry *item_entry(const ItemHeader *h, s32 i) { return (const ItemEntry *)(const void *)item_entries(h) + i; }

/* Builds a sub-object from an item header and copies data pointer and two values from its entry number i. */
s32 func_0037BDA8(SubObject *s, const ItemHeader *h, s32 i, s32 name, s32 prev) {
    s32 id[4];
    const u8 *x;
    s32 n;
    av1_fn_0039abb0(id, h->id);
    n = av1_fn_0037bf08(h, i);
    x = item_extra(h);
    av1_fn_0037c188(s, h->name, h->flags | 0x200000, id, n, h->o14 + h->o24, x, h->p4, name, prev);
    s->vt = PS2_ADDR(av1_g_0041e190);
    s->data = PS2_ADDR((const u8 *)h + item_entry(h, i)->c);
    s->a = item_entry(h, i)->a;
    s->b = item_entry(h, i)->b;
    return PS2_ADDR(s);
}
