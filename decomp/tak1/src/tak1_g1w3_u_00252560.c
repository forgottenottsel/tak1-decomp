#include "ps2_types.h"

extern void func_002529e0(void *a0, s32 a1);
extern void func_0025d6f0(void *a0);
extern void func_00380e38(void *dst, s32 val, u32 len);

struct Cam {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fc;
    f32 f10;
    f32 f14;
    u8 pad0[0x58];
    u8 dirty70;
    u8 pad1[0x1f];
    u8 dirty90;
    u8 pad2[0xf];
    u8 sub1[0x3e0];
    u8 sub2[0x3f0];
};

static inline void set_aspect(struct Cam *c, f32 v) {
    if (c->fc != v) {
        c->fc = v;
        c->dirty70 = c->dirty90 = 1;
    }
}
static inline void set_fov(struct Cam *c, f32 v) {
    if (c->f8 != v) {
        c->f8 = v;
        c->dirty70 = c->dirty90 = 1;
    }
}
static inline void set_near(struct Cam *c, f32 v) {
    if (c->f0 != v) {
        c->f0 = v;
        c->dirty70 = c->dirty90 = 1;
    }
}
static inline void set_far(struct Cam *c, f32 v) {
    if (c->f4 != v) {
        c->f4 = v;
        c->dirty70 = c->dirty90 = 1;
    }
}
static inline void set_f10(struct Cam *c, f32 v) {
    if (c->f10 != v) {
        c->f10 = v;
        c->dirty90 = 1;
    }
}
static inline void set_f14(struct Cam *c, f32 v) {
    if (c->f14 != v) {
        c->f14 = v;
        c->dirty90 = 1;
    }
}

void *func_00252560(struct Cam *c) {
    func_0025d6f0(c->sub1);
    func_0025d6f0(c->sub2);
    func_00380e38(c, 0, 0x870);
    set_aspect(c, 4.0f / 3.0f);
    set_fov(c, 65.0f);
    set_near(c, 1.0f);
    set_far(c, 100.0f);
    set_f10(c, 40.0f);
    set_f14(c, 100.0f);
    func_002529e0(c, 1);
    return c;
}
