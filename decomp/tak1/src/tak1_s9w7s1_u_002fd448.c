#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_s9w7s1_fn_0021d158(s32 a0);
extern void *av1_s9w7s1_fn_00364310(s32 a0, s32 a1, u32 a2);
extern void av1_s9w7s1_fn_003643c0(void *a0, s32 a1);

struct av1_s9w7s1_vec3 {
    f32 x;
    f32 y;
    f32 z;
};

struct av1_s9w7s1_src_elem {
    struct av1_s9w7s1_vec3 v0;
    struct av1_s9w7s1_vec3 v1;
    f32 f18;
    u8 pad1c[8];
    f32 m[9];
    struct av1_s9w7s1_vec3 v2;
    u8 pad54[4];
};

struct av1_s9w7s1_dst_elem {
    u8 pad0[8];
    struct av1_s9w7s1_vec3 v0;
    struct av1_s9w7s1_vec3 v1;
    f32 f20;
    u8 pad24[8];
    f32 m[9];
    struct av1_s9w7s1_vec3 v2;
};

struct av1_s9w7s1_obj {
    u8 pad0[8];
    s32 elems; /* struct av1_s9w7s1_dst_elem * */
    u32 count;
};

struct av1_s9w7s1_self {
    s32 vtbl; /* u8 * */
    s32 f4; /* struct av1_s9w7s1_obj * */
};

s32 av1_s9w7s1_002fd448(void *arg0_raw, void *arg1_raw, u32 arg2) {
    struct av1_s9w7s1_self *arg0 = (struct av1_s9w7s1_self *)arg0_raw;
    struct av1_s9w7s1_obj *obj;
    s32 tmp_s0;
    u32 i;

    if (arg0->f4 != 0) {
        av1_s9w7s1_fn_003643c0((struct av1_s9w7s1_obj *)PS2_PTR(arg0->f4), 3);
    }
    if (arg1_raw == NULL) {
        arg0->f4 = 0;
        return 1;
    }
    tmp_s0 = (*(s32 (**)(void *))(((u8 *)PS2_PTR(arg0->vtbl)) + 0x7C))((u8 *)arg0 + *(s16 *)(((u8 *)PS2_PTR(arg0->vtbl)) + 0x78));
    obj = (struct av1_s9w7s1_obj *)av1_s9w7s1_fn_00364310(av1_s9w7s1_fn_0021d158(0x18), tmp_s0, arg2);
    arg0->f4 = PS2_ADDR(obj);
    if (obj == NULL) {
        return 0;
    }
    obj->count = arg2;
    for (i = 0; i < obj->count; i++) {
        struct av1_s9w7s1_src_elem *src = &((struct av1_s9w7s1_src_elem *)((u8 *)arg1_raw + 4))[i];
        struct av1_s9w7s1_dst_elem *dst = (struct av1_s9w7s1_dst_elem *)(size_t)((i * sizeof(struct av1_s9w7s1_dst_elem)) + (size_t)obj->elems);
        f32 *sm = src->m;
        f32 *dm = dst->m;

        dst->v0 = src->v0;
        dst->v1 = src->v1;
        dst->f20 = src->f18;
        dm[0] = sm[0];
        dm[1] = sm[1];
        dm[2] = sm[2];
        dm[3] = sm[3];
        dm[4] = sm[4];
        dm[5] = sm[5];
        dm[6] = sm[6];
        dm[7] = sm[7];
        dm[8] = sm[8];
        dst->v2 = src->v2;
    }
    return 1;
}
