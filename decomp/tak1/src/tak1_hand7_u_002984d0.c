#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00381908(void *dst, const char *src, s32 n);
extern s32 av1_fn_0038131c(void *dst, const char *src);
extern s32 av1_fn_00380ef8(void *dst, const char *src);
extern void av1_fn_0022a950(s32 menu, const char *name);
extern s32 av1_fn_0022ad28(s32 menu, const char *name, void *path);
extern void av1_fn_0022b3a8(s32 menu, const char *name, u8 *label, void *value, s32 step, s32 lo, s32 hi, s32 flags, s32 cb);
extern void av1_fn_0022b5c0(s32 menu, const char *name, u8 *label, void *value, f32 step, s32 lo, s32 hi, s32 flags, s32 cb);
extern void av1_fn_0022bcd8(s32 menu, const char *name, u8 *label, void *value, s32 lo, s32 hi, s32 flags, s32 cb);
extern void av1_fn_0022af58(s32 menu, const char *name);
extern s32 av1_g_004283ac;
extern u8 av1_g_00410bc8[];
extern u8 av1_g_00429b88[];
extern u8 av1_g_00410be0[];
extern u8 av1_g_00429b98[];
extern u8 av1_g_00410bf8[];
extern u8 av1_g_00410c10[];
extern u8 av1_g_00429ba8[];
extern u8 av1_g_00429bb8[];
extern u8 av1_g_00410c28[];
extern u8 av1_g_00429bc8[];
extern u8 av1_g_00429bd0[];
extern u8 av1_g_00429be0[];

typedef struct { f32 x, y, z; } Vec3;

typedef struct {
    u8 pad00[0xc];
    char name[0x10];
    u8 focus_flag;
    u8 high_flag;
    u8 medium_flag;
    u8 low_flag;
    u8 periphery_flag;
    u8 absent_flag;
    u8 pad22[2];
    f32 iteration_rate;
    f32 global_damping;
    f32 decay_time;
    Vec3 gravity;
    f32 drag;
    Vec3 constraint_dir;
} ParticleTuning;

static __inline__ void vec3_set(Vec3 *v, f32 x, f32 y, f32 z) { v->x = x; v->y = y; v->z = z; }

#define MENU av1_g_004283ac
#define ADD_FLAG(label, field) av1_fn_0022b3a8(MENU, name, label, &self->field, 1, 0, 0, -1, 0)
#define ADD_FLOAT(label, field) av1_fn_0022b5c0(MENU, name, label, &self->field, 1.0f, 0, 0, -1, 0)
#define ADD_VEC(label, field) av1_fn_0022bcd8(MENU, name, label, &self->field, 0, 0, -1, 0)

/* Sets the default tuning values of a simulated object and adds them to the debug menu under
 * `prefix` + `name`. */
void func_002984D0(ParticleTuning *self, const char *src_name, const char *prefix) {
    char path[0x80];
    char *name;

    av1_fn_00381908(self->name, src_name, 9);
    self->name[8] = 0;
    self->focus_flag = 0x6f;
    self->high_flag = 0x6f;
    self->medium_flag = 0x4f;
    self->low_flag = 0x47;
    self->periphery_flag = 7;
    self->absent_flag = 0;
    self->iteration_rate = 300.0f;
    self->global_damping = 1.0f;
    self->decay_time = 2.0f;
    vec3_set(&self->gravity, 0.0f, -9.81f, 0.0f);
    self->drag = 0.1f;
    vec3_set(&self->constraint_dir, 0.0f, -1.0f, 0.0f);

    if (prefix != 0 && *prefix != 0) {
        av1_fn_0038131c(path, prefix);
        av1_fn_00380ef8(path, self->name);
    } else {
        av1_fn_0038131c(path, self->name);
    }
    name = self->name;
    av1_fn_0022a950(MENU, name);
    av1_fn_0022ad28(MENU, name, path);
    ADD_FLAG(av1_g_00410bc8, focus_flag);
    ADD_FLAG(av1_g_00429b88, high_flag);
    ADD_FLAG(av1_g_00410be0, medium_flag);
    ADD_FLAG(av1_g_00429b98, low_flag);
    ADD_FLAG(av1_g_00410bf8, periphery_flag);
    ADD_FLAG(av1_g_00410c10, absent_flag);
    ADD_FLOAT(av1_g_00429ba8, iteration_rate);
    ADD_FLOAT(av1_g_00429bb8, global_damping);
    ADD_FLOAT(av1_g_00410c28, decay_time);
    ADD_VEC(av1_g_00429bc8, gravity);
    ADD_FLOAT(av1_g_00429bd0, drag);
    ADD_VEC(av1_g_00429be0, constraint_dir);
    av1_fn_0022af58(MENU, name);
    av1_fn_0022a950(MENU, name);
}
