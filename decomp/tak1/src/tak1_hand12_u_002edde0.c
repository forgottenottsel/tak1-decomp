#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c0900(s32 tree, s32 *node, const char *name);
extern s32 av1_fn_002df6e8(void *self, const char *name);
extern s32 av1_fn_00381438(const char *s);
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);
extern const char av1_g_0042ad38[]; /* "%s%d" */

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
s32 func_002EDDE0(Chain *self, const Model *model, const char *prefix, const void *matrix) {
    if (av1_fn_002df6e8(self, prefix)) {
        s32 limit = number_limit(prefix);
        s32 tree = model->tree;
        s32 count, i, node;
        char name[32];
        for (count = 1; count < limit; count++) {
            av1_fn_003821d0(name, av1_g_0042ad38, prefix, count);
            if (!av1_fn_002c0900(tree, &node, name)) {
                break;
            }
        }
        if (!VCALL(self, set_count, count)) {
            return VCALL0(self, destroy);
        }
        for (i = 1; i < count; i++) {
            av1_fn_003821d0(name, av1_g_0042ad38, prefix, i);
            av1_fn_002c0900(tree, &node, name);
            if (!VCALL(self, set_node, i, node)) {
                return VCALL0(self, destroy);
            }
        }
        if (!VCALL(self, set_model, model, matrix != 0 ? matrix : model->matrix)) {
            return VCALL0(self, destroy);
        }
        return 1;
    }
    return VCALL0(self, destroy);
}
