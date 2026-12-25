#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_002be0f8(s32 thread, s32 stack);
extern s32 av1_g_004283ac;
extern s32 av1_gp_00421628;
extern void *av1_gp_00423460; /* PtrList *: the indicator effects now shown */
extern u8 av1_g_003f9628[];
extern u8 av1_g_003f9640[]; /* "INDICA..." effect names */
extern u8 av1_g_00424148[];
extern u8 av1_g_00424158[];
extern s32 av1_fn_00143170(s32 list);
extern s32 av1_fn_001431f0(s32 list);
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0021d208(s32 size);
extern void av1_fn_0021d2b8(void *memory);
extern void av1_fn_0022a780(s32 a0, const char *text, ...);
extern s32 av1_fn_002a8610(const char *name, const void *position, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void av1_fn_002aa140(s32 effect, s32 a1, f32 size);
extern void av1_fn_00380c84(s32 to, s32 from, s32 size);
extern void av1_fn_00380d34(s32 to, s32 from, s32 size);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define QAT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

/* A growing array of pointers. */
typedef struct {
    s32 items;      /* 0x00 */
    s32 count;      /* 0x04 */
    s32 capacity;   /* 0x08 */
    s32 grow;       /* 0x0c */
    u8 clear;       /* 0x10: zero the new room when growing */
    u8 flag11;      /* 0x11 */
} PtrList;

typedef struct { u8 bytes[4]; } Item;

static __inline__ PtrList *list_create(s32 capacity, s32 grow) {
    PtrList *list = (PtrList *)PS2_PTR(av1_fn_0021d158(sizeof(PtrList)));
    list->items = av1_fn_0021d208(capacity * 4);
    list->count = 0;
    list->capacity = capacity;
    list->grow = grow;
    list->clear = 0;
    list->flag11 = 0;
    return list;
}

/* Inserts an item, growing the array first when it is full. Does nothing when there is no memory. */
static __inline__ void list_insert(PtrList *list, s32 index, const Item *item) {
    s32 slot;
    s32 after;
    if (list->count == list->capacity) {
        s32 old_size = index * 4;
        s32 new_size = (index + list->grow) * 4;
        s32 items = av1_fn_0021d208(new_size);
        if (items == 0) return;
        if (list->items != 0) {
            av1_fn_00380c84(items, list->items, old_size);
            if (list->items != 0) av1_fn_0021d2b8(PS2_PTR(list->items));
        }
        list->items = items;
        list->capacity += list->grow;
        if (list->clear) av1_fn_00380e38(PS2_PTR(items + old_size), 0, (u32)(new_size - old_size));
    }
    slot = list->items + index * 4;
    after = list->count - index;
    if (after != 0) av1_fn_00380d34(slot + 4, slot, after * 4);
    *(Item *)PS2_PTR(slot) = *item;
    list->count++;
}

static __inline__ void list_push(PtrList *list, const Item *item) { list_insert(list, list->count, item); }

static __inline__ void with_z(ps2_u128 *out, const ps2_u128 *in, f32 z) { ps2_u128 v = *in; PS2_VU0J_SETI_K(z, v, z); *out = v; }
static __inline__ void with_y(ps2_u128 *out, const ps2_u128 *in, f32 y) { ps2_u128 v = *in; PS2_VU0J_SETI_K(y, v, y); *out = v; }
static __inline__ void with_x(ps2_u128 *out, const ps2_u128 *in, f32 x) { ps2_u128 v = *in; PS2_VU0J_SETI_K(x, v, x); *out = v; }

static __inline__ s32 show_indicator(const char *name, const ps2_u128 *position) {
    return av1_fn_002a8610(name, position, 0, 0, 0, 0, 1, 0, -1);
}

/* Script op: shows an indicator effect for each entry of the level's list, at its position scaled by the popped factor
 * and moved by the popped offset, and keeps them in the global indicator list. */
void func_0017C410(s32 thread, s32 stack) {
    s32 entries = S32AT(av1_gp_00421628, 0x51e0);
    ps2_u128 position;
    s32 effect;
    ps2_u128 unset, offset_z, offset_yz, offset; /* the offset as its lanes are filled in */
    f32 scale;
    s32 entry;

    av1_fn_0022a780(av1_g_004283ac, (const char *)av1_g_003f9628);
    scale = av1_fn_002be0f8(thread, stack);
#if !defined(__mips__)
    unset = PS2_U128_ZERO;
    position = PS2_U128_ZERO;
#endif
    with_z(&offset_z, &unset, av1_fn_002be0f8(thread, stack));
    with_y(&offset_yz, &offset_z, av1_fn_002be0f8(thread, stack));
    with_x(&offset, &offset_yz, av1_fn_002be0f8(thread, stack));
    for (entry = av1_fn_00143170(entries); entry != 0; entry = av1_fn_001431f0(entries)) {
    }
    av1_gp_00423460 = list_create(8, 8);
    for (entry = av1_fn_00143170(entries); entry != 0; entry = av1_fn_001431f0(entries)) {
        ps2_u128 k;
        PS2_VU0J_VBCK_VF0(add, x, x, position, QAT(entry, 0));
        PS2_VU0J_VBCK_VF0(add, y, y, position, QAT(entry, 0));
        PS2_VU0J_VBCK_VF0(add, z, z, position, QAT(entry, 0));
        PS2_VU0J_QMTC2(k, scale);
        PS2_VU0J_VBC(mul, x, xyzw, position, position, k);
        PS2_VU0J_V3(add, xyzw, position, position, offset);
        switch (S32AT(entry, 0x14)) {
        case 1:
        case 20:
            effect = show_indicator((const char *)av1_g_003f9640, &position);
            av1_fn_002aa140(effect, 0, 0.35f);
            list_push((PtrList *)av1_gp_00423460, (const Item *)(const void *)&effect);
            break;
        case 13:
        case 21:
            effect = show_indicator((const char *)av1_g_00424148, &position);
            list_push((PtrList *)av1_gp_00423460, (const Item *)(const void *)&effect);
            break;
        case 12:
            effect = show_indicator((const char *)av1_g_00424158, &position);
            list_push((PtrList *)av1_gp_00423460, (const Item *)(const void *)&effect);
            break;
        }
    }
}
