#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00380e38(void *dst, s32 value, s32 size);

/* What one kind of object does when it meets another. */
typedef struct { u8 flag[10]; } PairRule;

typedef struct {
    s32 index;             /* 0x00 */
    u8 pad04[0x64];
    f32 scale_x;           /* 0x68 */
    f32 scale_y;           /* 0x6c */
    f32 offset_x;          /* 0x70 */
    f32 offset_y;          /* 0x74 */
    u8 changed;            /* 0x78 */
    u8 hidden;             /* 0x79 */
    u8 locked;             /* 0x7a */
    u8 pad7b;
    f32 angle;             /* 0x7c */
    f32 alpha;             /* 0x80 */
    u8 pad84[0x0c];
    ps2_u128 size;         /* 0x90 */
    ps2_u128 axis;         /* 0xa0 */
    u8 padb0[0x10];
} Channel;

typedef struct {
    u8 active;             /* 0x000 */
    u8 pad001[3];
    f32 f004, f008;
    u8 b00c, b00d, b00e, b00f, b010, b011;
    u8 pad012[2];
    f32 f014, f018, f01c;
    f32 f020;
    s32 w024, w028;
    u8 pad02c[0x64];
    Channel channel[5];    /* 0x090 */
    u8 b450, b451;
    u8 pad452[0x22];
    PairRule rule[10][10]; /* 0x474 */
    s32 w85c;
    f32 f860, f864, f868, f86c, f870, f874, f878, f87c, f880, f884, f888, f88c;
    f32 f890, f894, f898, f89c, f8a0;
    u8 pad8a4[0x0c];
    ps2_u128 v8b0;
    u8 pad8c0[0x10];
} Settings;

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ void rules_init(Settings *self) {
    s32 a, b;
    for (a = 0; a < 10; a++) {
        for (b = 0; b < 10; b++) {
            self->rule[a][b].flag[0] = 1;
            self->rule[a][b].flag[1] = 0;
            self->rule[a][b].flag[2] = 1;
            self->rule[a][b].flag[3] = 1;
            self->rule[a][b].flag[4] = 0;
            self->rule[a][b].flag[5] = 0;
            self->rule[a][b].flag[6] = 0;
            self->rule[a][b].flag[7] = 0;
            self->rule[a][b].flag[8] = 0;
            self->rule[a][b].flag[9] = 0;
        }
    }
}

static __inline__ void vec_store(ps2_u128 *out, ps2_u128 v) { *out = v; }

static __inline__ void channels_init(Settings *self) {
    s32 i;
    for (i = 0; i < 5; i++) {
        self->channel[i].index = i;
        self->channel[i].scale_x = 1.0f;
        self->channel[i].scale_y = 1.0f;
        self->channel[i].offset_x = 0.0f;
        self->channel[i].offset_y = 0.0f;
        vec_store(&self->channel[i].size, vec3(1.0f, 1.0f, 1.0f));
        vec_store(&self->channel[i].axis, vec3(0.0f, 1.0f, 0.0f));
        self->channel[i].angle = 0.0f;
        self->channel[i].alpha = 1.0f;
        self->channel[i].changed = 0;
        self->channel[i].hidden = 0;
        self->channel[i].locked = 0;
    }
}

/* Fills the settings with their defaults. */
void func_0027D028(Settings *self) {
    av1_fn_00380e38(self, 0, 0x8d0);
    self->active = 0;
    self->b450 = 1;
    self->b451 = 1;
    self->f004 = 1.0f;
    self->f008 = 1.0f;
    self->b00c = 127;
    self->b00d = 4;
    self->b00e = 0;
    self->b00f = 0;
    self->b010 = 0;
    self->b011 = 0;
    self->f014 = 0.5f;
    self->f018 = 0.9f;
    self->f01c = 1.0f;
    self->f020 = 0.0f;
    PS2_VU0J_SETI_K(y, self->v8b0, self->f020);
    self->w024 = 0;
    self->w028 = 0;
    self->w85c = 0;
    self->f860 = 0.0125f;
    self->f864 = 0.125f;
    self->f868 = 0.25f;
    self->f86c = 0.25f;
    self->f870 = 1.0f;
    self->f874 = 0.2f;
    self->f878 = 0.325f;
    self->f87c = self->f020;
    self->f880 = 0.1f;
    self->f884 = 1.0f;
    self->f888 = 1.0f;
    self->f88c = 0.2f;
    self->f890 = 0.02f;
    self->f894 = 0.1f;
    self->f898 = 0.1f;
    self->f8a0 = 10.0f;
    self->f89c = 3.14f;
    rules_init(self);
    channels_init(self);
}
