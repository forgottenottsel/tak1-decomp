#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Names of the values. */
extern const char av1_g_0042ac88[]; /* control mask of a part */
extern const char av1_g_0042ac98[]; /* mass of a part */
extern const char av1_g_004139d0[]; /* natural frequency of a part */
extern const char av1_g_0042aca0[]; /* damping factor of a part */
extern const char av1_g_004139e8[]; /* drag coefficient of a part */
extern const char av1_g_0042acb0[]; /* iteration rate */
extern const char av1_g_0042acc0[]; /* global damping */
extern const char av1_g_0042acd0[]; /* gravity */
extern const char av1_g_0042acd8[]; /* interactive box */
extern const char av1_g_0042ace8[]; /* box parent */
extern const char av1_g_0042acf8[]; /* empty */
extern const char av1_g_0042ad00[]; /* box location */
extern const char av1_g_0042ad10[]; /* box orientation */
extern const char av1_g_0042ad20[]; /* box size */
extern const char av1_g_0042ad28[]; /* constraint scale */
extern void av1_fn_0021d348(s32 block);
extern void av1_fn_002c5c40(void *self, void *value, const char *name, f32 normal, f32 low, f32 high, s32 group);
extern void av1_fn_002c5c88(void *self, void *value, const char *name, s32 normal, s32 low, s32 high, s32 group);
extern void av1_fn_002c5cc8(void *self, void *value, const char *name, s32 normal, s32 group);
extern void av1_fn_002c5d08(void *self, void *value, const char *name, const char *normal, s32 size, s32 group);
extern void av1_fn_002c5d98(void *self, void *value, const char *name, f32 x, f32 y, f32 z, f32 low_x, f32 low_y,
                            f32 low_z, f32 high_x, f32 high_y, f32 high_z, s32 group);
extern void av1_fn_002c5de8(void *self, void *value, const char *name, f32 normal, f32 low, f32 high, s32 group);
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    s32 unk_00;
    s32 control_mask;   /* 0x04 */
    u8 pad_08[0x68];
    f32 mass;           /* 0x70 */
    s32 unk_74;
    f32 frequency;      /* 0x78 */
    f32 damping;        /* 0x7c */
    f32 drag;           /* 0x80 */
    u8 pad_84[0x0c];
} Part;

typedef struct {
    u8 pad_000[8];
    s32 part_count;     /* 0x008 */
    u8 pad_00c[0x48];
    s32 parts;          /* 0x054: Part */
    f32 iteration_rate; /* 0x058 */
    f32 damping;        /* 0x05c */
    Vec4 gravity;       /* 0x060 */
    u8 pad_070[0x2e];
    u8 interactive;     /* 0x09e */
    char box_parent[0x11]; /* 0x09f */
    Vec4 box_location;  /* 0x0b0 */
    Vec4 box_orientation; /* 0x0c0 */
    u8 pad_0d0[0x50];
    Vec4 box_size;      /* 0x120 */
    u8 pad_130[0x50];
    f32 constraint_scale; /* 0x180 */
} Body;

typedef struct {
    u8 pad_00[0x30];
    s32 body;           /* 0x30: Body */
    s32 block;          /* 0x34 */
    f32 iteration_rate; /* 0x38 */
    f32 damping;        /* 0x3c */
    Vec4 gravity;       /* 0x40 */
    u8 interactive;     /* 0x50 */
    char box_parent[0x1f]; /* 0x51 */
    Vec4 box_location;  /* 0x70 */
    Vec4 box_orientation; /* 0x80 */
    Vec4 box_size;      /* 0x90 */
    f32 constraint_scale; /* 0xa0 */
} Settings;

#define BODY(address) ((Body *)PS2_PTR(address))
#define PARTS(address) ((Part *)PS2_PTR(address))

/* Offers the values of the settings' body for tuning, or its own values when it has no body. */
void func_002F8468(void *settings) {
    Settings *self = (Settings *)settings;
    Body *body;
    if (self->block != 0) {
        av1_fn_0021d348(self->block);
    }
    body = BODY(self->body);
    if (body != 0) {
        char name[100];
        s32 i;
        for (i = 0; i < body->part_count; i++) {
            av1_fn_003821d0(name, av1_g_0042ac88, i);
            if (PARTS(body->parts)[i].control_mask == 0) {
                av1_fn_002c5c88(self, &PARTS(body->parts)[i].control_mask, name, 4, 0, 31, -1);
            } else {
                av1_fn_002c5c88(self, &PARTS(body->parts)[i].control_mask, name, PARTS(body->parts)[i].control_mask, 0, 31, -1);
            }
            av1_fn_003821d0(name, av1_g_0042ac98, i);
            av1_fn_002c5de8(self, &PARTS(body->parts)[i].mass, name, 1.0f, 0.0f, 100.0f, -1);
            av1_fn_003821d0(name, av1_g_004139d0, i);
            av1_fn_002c5c40(self, &PARTS(body->parts)[i].frequency, name, 6.0f, 0.0f, 50.0f, -1);
            av1_fn_003821d0(name, av1_g_0042aca0, i);
            av1_fn_002c5c40(self, &PARTS(body->parts)[i].damping, name, 1.0f, 0.0f, 3.0f, -1);
            av1_fn_003821d0(name, av1_g_004139e8, i);
            av1_fn_002c5c40(self, &PARTS(body->parts)[i].drag, name, 0.0f, 0.0f, 5.0f, -1);
        }
        av1_fn_002c5c40(self, &body->iteration_rate, av1_g_0042acb0, 300.0f, 0.0f, 3000.0f, -1);
        av1_fn_002c5c40(self, &body->damping, av1_g_0042acc0, 0.97f, 0.0f, 1.0f, -1);
        av1_fn_002c5d98(self, &body->gravity, av1_g_0042acd0, 0.0f, -9.81f, 0.0f, -50.0f, -50.0f, -50.0f, 50.0f, 50.0f, 50.0f, -1);
        av1_fn_002c5cc8(self, &body->interactive, av1_g_0042acd8, 0, -1);
        av1_fn_002c5d08(self, body->box_parent, av1_g_0042ace8, av1_g_0042acf8, 16, -1);
        av1_fn_002c5d98(self, &body->box_location, av1_g_0042ad00, 0.0f, 0.0f, 0.0f, -0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f, -1);
        av1_fn_002c5d98(self, &body->box_orientation, av1_g_0042ad10, 0.0f, 0.0f, 0.0f, -1.58f, -1.58f, -1.58f, 1.58f, 1.58f, 1.58f,
                    -1);
        av1_fn_002c5d98(self, &body->box_size, av1_g_0042ad20, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f, -1);
        av1_fn_002c5c40(self, &body->constraint_scale, av1_g_0042ad28, 1.0f, 0.0f, 2.0f, -1);
    } else {
        self->body = 0;
        self->block = 0;
        av1_fn_002c5c40(self, &self->iteration_rate, av1_g_0042acb0, 300.0f, 0.0f, 3000.0f, -1);
        av1_fn_002c5c40(self, &self->damping, av1_g_0042acc0, 0.97f, 0.0f, 1.0f, -1);
        av1_fn_002c5d98(self, &self->gravity, av1_g_0042acd0, 0.0f, -9.81f, 0.0f, -50.0f, -50.0f, -50.0f, 50.0f, 50.0f, 50.0f, -1);
        av1_fn_002c5cc8(self, &self->interactive, av1_g_0042acd8, 0, -1);
        av1_fn_002c5d08(self, self->box_parent, av1_g_0042ace8, av1_g_0042acf8, 16, -1);
        av1_fn_002c5d98(self, &self->box_location, av1_g_0042ad00, 0.0f, 0.0f, 0.0f, -0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f, -1);
        av1_fn_002c5d98(self, &self->box_orientation, av1_g_0042ad10, 0.0f, 0.0f, 0.0f, -1.58f, -1.58f, -1.58f, 1.58f, 1.58f, 1.58f,
                    -1);
        av1_fn_002c5d98(self, &self->box_size, av1_g_0042ad20, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f, -1);
        av1_fn_002c5c40(self, &self->constraint_scale, av1_g_0042ad28, 1.0f, 0.0f, 2.0f, -1);
    }
}
