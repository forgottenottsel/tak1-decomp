#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0028ab40(void *centre, void *extent, u8 *near_clip, u8 *far_clip, s32 mode);
extern void av1_fn_00377868(s32 p);
extern void av1_fn_002af628(void *entry, s32 obj, s32 pass);
extern u8 av1_g_00440f30[];

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))
#define U16AT(p, off) (*(u16 *)PS2_PTR((p) + (off)))
#define U8AT(p, off) (*(u8 *)PS2_PTR((p) + (off)))

#define WORDS(p) ((s32 *)PS2_PTR(p))

/* One entry of a draw list. */
typedef struct {
    s32 obj;
    s32 pad4[3];
    s32 next;
} DrawEntry;

typedef struct {
    u8 pad00[0x1c0];
    s32 entries[4];
} MeshCache;

/* Global state of the renderer. */
typedef struct {
    u8 pad00[0x34];
    s32 stats;
    u8 pad38[8];
    s32 layers[4]; /* 0x40: tables of layered list heads */
} DrawState;

#define DRAW ((DrawState *)(void *)av1_g_00440f30)

static __inline__ void count_drawn(DrawState *st) {
    if (st->stats != 0) S32AT(st->stats, 0x914)++;
}

static __inline__ void push_layer(DrawState *st, DrawEntry *e, s32 table, s32 layer) {
    s32 *layers = st->layers;
    e->next = WORDS(layers[table])[layer];
    WORDS(layers[table])[layer] = PS2_ADDR(e);
}

/* Culls one object against the view. Hidden objects free their cached data after three frames; visible
 * ones get their clip flags updated and are put on the draw list they belong to. */
void func_002AF448(DrawEntry *entry) {
    u8 clip[2];
    s32 obj = entry->obj;
    u32 flags = U16AT(obj, 2);

    if (flags & 1) return;
    if (av1_fn_0028ab40(PS2_PTR(obj + 0x50), PS2_PTR(obj + 0x60), &clip[0], &clip[1], (flags >> 9) & 1) == 0) {
        if (U8AT(obj, 0xa8) != 0 && S32AT(obj, 0x7c) != 0 && ++U8AT(obj, 0xa9) >= 3) {
            s32 owner;
            av1_fn_00377868(S32AT(obj, 0x7c));
            S32AT(obj, 0x7c) = 0;
            owner = S32AT(S32AT(obj, 0x94), 0x18);
            if (owner != 0) ((MeshCache *)PS2_PTR(S32AT(owner, 0xa4)))->entries[S32AT(owner, 0x174)] = 0;
        }
        if (DRAW->stats != 0) S32AT(DRAW->stats, 0x918)++;
        return;
    }

    if (U8AT(obj, 0xa8) != 0) U8AT(obj, 0xa9) = 0;
    count_drawn(DRAW);
    if (clip[0] != 0) {
        U8AT(obj, 1) |= 4;
        if (clip[0] == 2) U8AT(obj, 1) |= 0x40;
    } else {
        U8AT(obj, 1) &= 0xbb;
    }
    if (clip[1] != 0) U8AT(obj, 1) |= 8;
    else U8AT(obj, 1) &= 0xf7;

    if (U16AT(obj, 2) & 0x7000) {
        push_layer(DRAW, entry, (U16AT(obj, 2) & 0x400) ? 3 : 0, ((U16AT(obj, 2) & 0x7000) >> 12) - 1);
    } else if (U16AT(obj, 2) & 8) {
        av1_fn_002af628(entry, obj, 2);
    } else {
        av1_fn_002af628(entry, obj, 1);
    }
}
