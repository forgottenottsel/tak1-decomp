#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c0900(s32 tree, s32 *node, const char *name);
extern s32 av1_fn_002df6e8(void *self, const char *name);
extern s32 av1_fn_00381438(const char *s);
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern const char av1_g_00423308[]; /* "%s%d" */

typedef struct {
    u8 pad_00[0xc];
    s32 tree;            /* 0x0c */
    u8 matrix[4];        /* 0x10 */
} Model;

typedef struct {
    u8 pad_00[0x10];
    struct { s16 delta; s16 pad; s32 (*fn)(void *self); } destroy;                                  /* 0x10 */
    struct { s16 delta; s16 pad; s32 (*fn)(void *self, s32 count); } set_count;                     /* 0x18 */
    struct { s16 delta; s16 pad; s32 (*fn)(void *self, s32 index, s32 node); } set_node;            /* 0x20 */
    struct { s16 delta; s16 pad; s32 (*fn)(void *self, const Model *model, const void *matrix); } set_model; /* 0x28 */
} ChainVtbl;

typedef struct {
    u8 pad_00[0x40];
    const ChainVtbl *vt; /* 0x40 */
    u8 pad_44[0xc];
    f32 f50, f54, f58;   /* 0x50 */
    u8 pad_5c[4];
    f32 f60, f64, f68;   /* 0x60 */
    s32 i6c;             /* 0x6c */
    u8 pad_70[8];
    s32 i78, i7c, i80, i84, i88, i8c, i90; /* 0x78 */
    u8 pad_94[0x44];
    s32 id8, idc;        /* 0xd8 */
    u64 flags;           /* 0xe0 */
} Chain;

#define VCALL0(o, m) ((o)->vt->m.fn((u8 *)(o) + (o)->vt->m.delta))
#define VCALL(o, m, ...) ((o)->vt->m.fn((u8 *)(o) + (o)->vt->m.delta, __VA_ARGS__))

/* One more than the largest number that fits in a 16 character name after the given prefix. */
static __inline__ s32 number_limit(const char *prefix) {
    s32 digits = 16 - av1_fn_00381438(prefix);
    s32 limit = 1;
    for (; digits > 0; digits--) {
        if (limit > 0x7fffffff / 10) {
            limit = 0x7fffffff;
            break;
        }
        limit *= 10;
    }
    return limit;
}

/* Sets up a chain from the model's nodes prefix1, prefix2, ... */
s32 func_001A4330(Chain *self, const Model *model, const char *prefix, const void *matrix) {
    if (av1_fn_002df6e8(self, prefix)) {
        s32 limit = number_limit(prefix);
        s32 tree = model->tree;
        s32 count, i, node;
        char name[32];
        for (count = 1; count < limit; count++) {
            av1_fn_003821d0(name, av1_g_00423308, prefix, count);
            if (!av1_fn_002c0900(tree, &node, name)) {
                break;
            }
        }
        if (!VCALL(self, set_count, count)) {
            goto fail;
        }
        for (i = 1; i < count; i++) {
            av1_fn_003821d0(name, av1_g_00423308, prefix, i);
            av1_fn_002c0900(tree, &node, name);
            if (!VCALL(self, set_node, i, node)) {
                goto fail;
            }
        }
        if (!VCALL(self, set_model, model, matrix != 0 ? matrix : model->matrix)) {
            goto fail;
        }
        self->f50 = 3.6000001f;
        self->f54 = 0.25f;
        self->f58 = 0.6f;
        self->f60 = 300.0f;
        self->f64 = 0.94f;
        self->f68 = 0.1f;
        self->i80 = 0;
        self->i7c = 0;
        self->i88 = 0;
        self->i84 = 0;
        self->idc = 0;
        self->id8 = 0;
        self->i8c = 0;
        self->i90 = 0;
        self->i6c = 0;
        self->i78 = 0;
        self->flags &= ~(u64)1;
        self->flags &= ~(u64)2;
        self->flags &= ~(u64)4;
        return 1;
    }
fail:
    return VCALL0(self, destroy);
}
