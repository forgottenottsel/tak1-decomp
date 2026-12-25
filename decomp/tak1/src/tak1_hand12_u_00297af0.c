#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00380e38(void *to, s32 value, u32 size);
extern void av1_fn_00381908(void *to, const char *from, u32 size);
extern const char av1_g_00429b28[];

typedef struct { f32 x, y, z; } Vec3;
typedef struct { ps2_u128 row[4]; } Matrix;

/* 0x40 bytes the caller provides next to the node. */
typedef struct {
    s32 first;
    s32 links[2];
    u8 pad0c[8];
    s32 field14;
    s32 field18;
    s32 pad1c;
    char name[32];
} NodeInfo;

typedef struct {
    u8 pad00;
    u8 kind;
    s16 flags;
    u8 pad04[12];
    Matrix transform;   /* 0x10 */
    Vec3 position;      /* 0x50 */
    s32 field5c;
    Vec3 low;           /* 0x60 */
    Vec3 high;          /* 0x6c */
    s32 field78;
    u8 pad7c[0x10];
    f32 scale;          /* 0x8c */
    s32 field90;
    s32 info;           /* 0x94 */
    u8 pad98[0x18];
} Node;

#define INFO(node) ((NodeInfo *)PS2_PTR((node)->info))

static __inline__ void identity(Matrix *m) {
    ps2_u128 x, y, z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2_VF0(0x30, m);
    m->row[0] = x;
}
static __inline__ void clear(Vec3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

static __inline__ u32 smaller(u32 a, u32 b) {
    u32 r;
    PS2_MMI_PMINW_NV(r, a, b);
    return r;
}

/* Sets up an empty node and the information that belongs to it. */
void func_00297AF0(Node *self, NodeInfo *info) {
    s32 i;

    av1_fn_00380e38(self, 0, sizeof(*self));
    av1_fn_00380e38(info, 0, sizeof(*info));
    self->info = PS2_ADDR(info);
    self->kind = 0x20;
    self->field78 = 0;
    identity(&self->transform);
    self->flags = 0;
    INFO(self)->first = 0;
    for (i = 0; i < 2; i++) INFO(self)->links[i] = 0;
    self->scale = 1.0f;
    av1_fn_00381908(INFO(self)->name, av1_g_00429b28, smaller(20, sizeof(info->name)));
    INFO(self)->field14 = 0;
    INFO(self)->field18 = 0;
    clear(&self->position);
    self->field5c = 0;
    clear(&self->low);
    clear(&self->high);
    self->field90 = 0;
}
