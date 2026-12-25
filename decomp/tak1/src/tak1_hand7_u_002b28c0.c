#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    ps2_u128 row[4];
} Mat4;

typedef struct {
    s32 v[8];
} Params;

typedef struct {
    s32 c[4];
} Scale;

typedef struct {
    s32 pad00[2];
    u32 flags;
    s32 pad0c;
    u16 pad10;
    u16 type;
    u16 group;
    u16 pad16;
    u32 handle;
    s32 pad1c[5];
    Mat4 mtx;
    s32 pad70;
    Params params;
    s32 pad94;
    Scale scale;
    s32 pada8[2];
} Instance;

extern s32 av1_fn_00380bf0(const void *a, const void *b, u32 n); /* memcmp */
extern s32 av1_g_0044140c[];
extern s32 av1_g_00440fd0[];
extern s32 av1_gp_00429d48[2];

#define KEEP 0xffff /* leaves the field unchanged */
#define SET_DEFAULT_PARAMS 0x10
#define SET_DEFAULT_SCALE 0x08
#define UNIFORM_SCALE 0x20

/* Updates the instance behind `handle`; null pointers and KEEP leave a field alone. Returns 0 for a stale handle. */
s32 func_002B28C0(u32 handle, u16 type, u16 group, u32 flags, const Mat4 *mtx, const Params *params, const Scale *scale) {
    Instance *obj = (Instance *)PS2_PTR(av1_g_0044140c[0]) + (handle & 0xffff);

    if (obj->handle != handle) {
        return 0;
    }
    if (flags & SET_DEFAULT_PARAMS) {
        obj->flags &= 0xfffffffdU;
        params = (const Params *)av1_g_00440fd0;
    }
    if (flags & SET_DEFAULT_SCALE) {
        obj->flags &= 0xfffffffbU;
        flags |= UNIFORM_SCALE;
        scale = (const Scale *)av1_gp_00429d48;
    }
    if (type != KEEP) {
        obj->type = type;
    }
    if (group != KEEP) {
        obj->group = group;
    }
    if (mtx != 0) {
        obj->mtx = *mtx;
    }
    if (params != 0) {
        obj->params = *params;
        obj->flags = (obj->flags & 0xffffffefU) | (flags & SET_DEFAULT_PARAMS);
    }
    if (scale != 0) {
        obj->scale = *scale;
        obj->flags = (obj->flags & 0xffffffd7U) | (flags & (SET_DEFAULT_SCALE | UNIFORM_SCALE));
        if (!(obj->flags & UNIFORM_SCALE)) {
            if (av1_fn_00380bf0(&scale->c[0], &scale->c[1], 4) == 0 &&
                av1_fn_00380bf0(&scale->c[0], &scale->c[2], 4) == 0 &&
                av1_fn_00380bf0(&scale->c[0], &scale->c[3], 4) == 0) {
                obj->flags |= UNIFORM_SCALE;
            }
        }
    }
    return 1;
}
