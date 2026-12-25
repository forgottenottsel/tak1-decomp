#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0xe8]; s16 reset_delta; s16 padea; s32 reset; } Methods;
typedef struct {
    s32 pad00;
    s32 methods;         /* 0x04 */
    s32 speed[2];        /* 0x08: the values in use, and the ones they go back to */
    u8 pad10[8];
    s32 turn[2];         /* 0x18 */
    s32 height[2];       /* 0x20 */
    s32 idle;            /* 0x28 */
    s32 look;            /* 0x2c */
    u8 pad30[0x68];
    s32 current;         /* 0x98 */
    u8 current_data[0x10]; /* 0x9c */
    u8 turn_data[0x10];  /* 0xac */
    u8 height_data[0x10]; /* 0xbc */
    u8 speed_data[0x10]; /* 0xcc */
    u8 idle_data[0x10];  /* 0xdc */
    u8 look_data[0xf28]; /* 0xec */
    s32 delay;           /* 0x1014 */
    f32 blend_in;        /* 0x1018 */
    f32 blend_out;       /* 0x101c */
    u8 pad1020[0xc];
    s32 wait_short;      /* 0x102c */
    s32 wait;            /* 0x1030 */
    s32 wait_long;       /* 0x1034 */
    u8 pad1038[4];
    f32 step;            /* 0x103c */
} Brain;

#define METHODS(self) ((const Methods *)PS2_PTR((self)->methods))

extern s32 av1_gp_00421f38;      /* the game */
extern s32 av1_g_004283ac;       /* the settings console */
extern const char av1_g_00421800[]; /* name of this group of settings */
extern const char av1_g_003fc7d8[];
extern const char av1_g_003fc7f0[];
extern const char av1_g_003fc808[];
extern const char av1_g_00426108[];
extern const char av1_g_003fc828[];
extern const char av1_g_003fc840[];
extern const char av1_g_003fc858[];
extern s32 av1_fn_00138790(s32 game, char *path, const char *name);
extern s32 av1_fn_0022a950(s32 console, const char *group);
extern s32 av1_fn_0022ad28(s32 console, const char *group, const char *path);
extern void av1_fn_0022af58(s32 console, const char *group);
extern s32 av1_fn_0022b270(s32 console, const char *group, const char *name, s32 *value, s32 low, s32 high, s32 flags, s32 t3);
extern s32 av1_fn_0022b5c0(s32 console, const char *group, const char *name, f32 *value, f32 scale, s32 low, s32 high, s32 flags, s32 t3);
extern void av1_fn_001c9880(void *brain);

#define ADD_NUMBER(name, value) av1_fn_0022b270(av1_g_004283ac, av1_g_00421800, name, value, 0, 0, -1, 0)
#define ADD_FRACTION(name, value) av1_fn_0022b5c0(av1_g_004283ac, av1_g_00421800, name, value, 1.0f, 0, 0, -1, 0)
static __inline__ void load_settings(void) {
    char path[0x80];
    av1_fn_00138790(av1_gp_00421f38, path, av1_g_00421800);
    av1_fn_0022a950(av1_g_004283ac, av1_g_00421800);
    av1_fn_0022ad28(av1_g_004283ac, av1_g_00421800, path);
}

/* Registers and loads the settings of the creature's brain, then points it at its own data. */
void func_001C9608(Brain *self) {
    load_settings();
    self->step = 0.2f;
    ADD_FRACTION(av1_g_003fc7d8, &self->step);
    self->delay = 20000;
    ADD_NUMBER(av1_g_003fc7f0, &self->delay);
    self->blend_in = 0.2f;
    ADD_FRACTION(av1_g_003fc808, &self->blend_in);
    self->blend_out = 2.5f;
    ADD_FRACTION(av1_g_00426108, &self->blend_out);
    self->wait_short = 8000;
    ADD_NUMBER(av1_g_003fc828, &self->wait_short);
    self->wait = 16000;
    ADD_NUMBER(av1_g_003fc840, &self->wait);
    self->wait_long = 32000;
    ADD_NUMBER(av1_g_003fc858, &self->wait_long);
    av1_fn_0022af58(av1_g_004283ac, av1_g_00421800);
    av1_fn_0022a950(av1_g_004283ac, av1_g_00421800);
    PS2_CALLFN(void, (s32), METHODS(self)->reset)(PS2_ADDR(self) + METHODS(self)->reset_delta);
    av1_fn_001c9880(self);
    self->current = PS2_ADDR(self->current_data);
    self->turn[1] = self->turn[0] = PS2_ADDR(self->turn_data);
    self->height[1] = self->height[0] = PS2_ADDR(self->height_data);
    self->speed[1] = self->speed[0] = PS2_ADDR(self->speed_data);
    self->idle = PS2_ADDR(self->idle_data);
    self->look = PS2_ADDR(self->look_data);
}
