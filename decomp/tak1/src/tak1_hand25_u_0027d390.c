#include "ps2_types.h"

extern s32 av1_fn_0022b298(s32 menu, const char *name, const void *label, void *value, s32 step, s32 lo, s32 hi, s32 flags, s32 cb);
extern s32 av1_fn_0022b3a8(s32 menu, const char *name, const void *label, void *value, s32 step, s32 lo, s32 hi, s32 flags, s32 cb);
extern s32 av1_fn_0022b5c0(s32 menu, const char *name, const void *label, void *value, s32 lo, f32 step, s32 hi, s32 flags, s32 cb);
extern s32 av1_fn_0022ba38(s32 menu, const char *name, const void *label, void *value, s32 lo, s32 flags, s32 cb);
extern s32 av1_fn_0022bbe8(s32 menu, const char *name, const void *label, void *value, s32 length, s32 lo, s32 flags, s32 cb);
extern s32 av1_fn_0022bcd8(s32 menu, const char *name, const void *label, void *value, s32 lo, s32 hi, s32 flags, s32 cb);
extern const char *av1_fn_0027e2d0(const void *prefix, s32 number, const void *suffix);
extern const char *av1_fn_0027e318(const void *prefix, s32 row, s32 column, const void *suffix);
extern s32 av1_g_004283ac;
extern u8 av1_g_0040fd90[];
extern u8 av1_g_0040fda8[];
extern u8 av1_g_0040fdc0[];
extern u8 av1_g_0040fdd8[];
extern u8 av1_g_0040fdf0[];
extern u8 av1_g_0040fe08[];
extern u8 av1_g_0040fe20[];
extern u8 av1_g_0040fe38[];
extern u8 av1_g_0040fe50[];
extern u8 av1_g_0040fe70[];
extern u8 av1_g_0040fe88[];
extern u8 av1_g_0040fea0[];
extern u8 av1_g_0040feb8[];
extern u8 av1_g_0040fed0[];
extern u8 av1_g_0040fee8[];
extern u8 av1_g_00428c58[];
extern u8 av1_g_00428de8[];
extern u8 av1_g_004291c0[];
extern u8 av1_g_004291d0[];
extern u8 av1_g_004291e0[];
extern u8 av1_g_004291f0[];
extern u8 av1_g_00429200[];
extern u8 av1_g_00429210[];
extern u8 av1_g_00429220[];
extern u8 av1_g_00429230[];
extern u8 av1_g_00429240[];
extern u8 av1_g_00429248[];
extern u8 av1_g_00429250[];
extern u8 av1_g_00429258[];
extern u8 av1_g_00429268[];
extern u8 av1_g_00429278[];
extern u8 av1_g_00429288[];
extern u8 av1_g_00429298[];
extern u8 av1_g_004292a8[];
extern u8 av1_g_004292b8[];
extern u8 av1_g_004292c8[];
extern u8 av1_g_004292d8[];
extern u8 av1_g_004292e8[];
extern u8 av1_g_004292f8[];
extern u8 av1_g_00429308[];
extern u8 av1_g_00429310[];
extern u8 av1_g_00429318[];
extern u8 av1_g_00429328[];
extern u8 av1_g_00429338[];
extern u8 av1_g_00429348[];
extern u8 av1_g_00429350[];
extern u8 av1_g_00429358[];
extern u8 av1_g_00429360[];
extern u8 av1_g_00429368[];
extern u8 av1_g_00429370[];
extern u8 av1_g_00429380[];
extern u8 av1_g_00429388[];
extern u8 av1_g_00429398[];
extern u8 av1_g_004293a0[];
extern u8 av1_g_004293b0[];
extern u8 av1_g_004293b8[];
extern u8 av1_g_004293c0[];
extern u8 av1_g_004293d0[];
extern u8 av1_g_004293e0[];
extern u8 av1_g_004293f0[];
extern u8 av1_g_00429400[];
extern u8 av1_g_00429408[];
extern u8 av1_g_00429418[];
extern u8 av1_g_00429428[];
extern u8 av1_g_00429438[];
extern u8 av1_g_00429448[];
extern u8 av1_g_00429458[];

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4;

/* One square of the water grid. */
typedef struct {
    u8 in_use;
    u8 receive_shadows;
    u8 run_physics;
    u8 collides;
    u8 clamp_n;
    u8 clamp_s;
    u8 clamp_e;
    u8 clamp_w;
    u8 scale_wave_on_depth;
    u8 slow_waves_on_depth;
} WaterCell;

/* One texture layer of the surface. */
typedef struct {
    s32 texture_index;
    u8 pointsample;
    char method[0x20];
    char blend[0x20];
    char map_type[0x20];
    u8 pad65[3];
    f32 u_wrap;
    f32 v_wrap;
    f32 u_flow_rate;
    f32 v_flow_rate;
    u8 fade_edges;
    u8 fade_center;
    u8 fade_height;
    u8 pad7b;
    f32 opacity_over_time;
    f32 opacity;
    u8 pad84[0xc];
    Vec4 vertex_adj;
    Vec4 normal_adj;
    Vec4 light;
} WaterLayer;

typedef struct {
    u8 disable_vis_region;
    u8 pad01[3];
    f32 cell_size_x;
    f32 cell_size_z;
    u8 sub_div_nodes;
    u8 max_sub_div_depth;
    u8 min_sub_div_depth;
    u8 dampen_sub_divisions;
    u8 shadow_sub_divisions;
    u8 physics_sub_divisions;
    u8 pad12[2];
    f32 physics_wave_speed;
    f32 physics_elasticity;
    f32 physics_force;
    f32 physics_trail_affector;
    f32 sprite_flow_x;
    f32 sprite_flow_z;
    char texture_file[0x64];
    WaterLayer layers[5];
    u8 cells_x;
    u8 cells_z;
    u8 pad452[0xe];
    Vec4 position;
    f32 angle;
    WaterCell cells[10][10];
    s32 wake_point_count;
    f32 wake_radius;
    f32 wake_height;
    f32 wake_lifetime;
    f32 wake_forward_contribution;
    f32 wake_perpendicular_contribution;
    f32 unk874;
    f32 wake_trail_affector;
    f32 wake_delay;
    f32 ring_attack;
    f32 ring_sustain;
    f32 ring_release;
    f32 ring_grow_rate;
    f32 ring_wave_length;
    f32 ring_wave_start_position;
    f32 ring_wave_height;
    f32 ring_wave_phase_shift;
    u8 pad8a0[0x10];
    Vec4 noise_scale;
    f32 noise_frequency;
} WaterSettings;

/* The debug menu that is being filled. */
static __inline__ s32 debug_menu(void) { return av1_g_004283ac; }

#define ADD_BOOL(label, value) av1_fn_0022ba38(debug_menu(), name, label, value, 0, -1, 0)
#define ADD_BYTE(label, value) av1_fn_0022b3a8(debug_menu(), name, label, value, 0, 0, 0, -1, 0)
#define ADD_INT(label, value) av1_fn_0022b298(debug_menu(), name, label, value, 0, 0, 0, -1, 0)
#define ADD_FLOAT(label, value) av1_fn_0022b5c0(debug_menu(), name, label, value, 0, 1.0f, 0, -1, 0)
#define ADD_VEC(label, value) av1_fn_0022bcd8(debug_menu(), name, label, value, 0, 0, -1, 0)
#define ADD_TEXT(label, value) av1_fn_0022bbe8(debug_menu(), name, label, value, sizeof(value) - 1, 0, -1, 0)
#define CELL_LABEL(suffix) av1_fn_0027e318(av1_g_00429308, i, j, suffix)
#define LAYER_LABEL(suffix) av1_fn_0027e2d0(av1_g_00429368, i, suffix)

/* Adds all settings of a water surface to the debug menu page `name`. */
void func_0027D390(const char *name, WaterSettings *self) {
    s32 i, j;

    ADD_BOOL(av1_g_0040fd90, &self->disable_vis_region);
    ADD_FLOAT(av1_g_004291c0, &self->cell_size_x);
    ADD_FLOAT(av1_g_004291d0, &self->cell_size_z);
    ADD_BYTE(av1_g_004291e0, &self->sub_div_nodes);
    ADD_BYTE(av1_g_004291f0, &self->max_sub_div_depth);
    ADD_BYTE(av1_g_00429200, &self->min_sub_div_depth);
    ADD_BYTE(av1_g_0040fda8, &self->dampen_sub_divisions);
    ADD_BYTE(av1_g_0040fdc0, &self->shadow_sub_divisions);
    ADD_BYTE(av1_g_0040fdd8, &self->physics_sub_divisions);
    ADD_FLOAT(av1_g_0040fdf0, &self->physics_wave_speed);
    ADD_FLOAT(av1_g_0040fe08, &self->physics_elasticity);
    ADD_FLOAT(av1_g_00429210, &self->physics_force);
    ADD_FLOAT(av1_g_0040fe20, &self->physics_trail_affector);
    ADD_FLOAT(av1_g_00429220, &self->sprite_flow_x);
    ADD_FLOAT(av1_g_00429230, &self->sprite_flow_z);
    ADD_BYTE(av1_g_00429240, &self->cells_x);
    ADD_BYTE(av1_g_00429248, &self->cells_z);
    ADD_VEC(av1_g_00428c58, &self->position);
    ADD_FLOAT(av1_g_00429250, &self->angle);
    ADD_INT(av1_g_00429258, &self->wake_point_count);
    ADD_FLOAT(av1_g_00429268, &self->wake_radius);
    ADD_FLOAT(av1_g_00429278, &self->wake_height);
    ADD_FLOAT(av1_g_00429288, &self->wake_lifetime);
    ADD_FLOAT(av1_g_0040fe38, &self->wake_forward_contribution);
    ADD_FLOAT(av1_g_0040fe50, &self->wake_perpendicular_contribution);
    ADD_FLOAT(av1_g_0040fe70, &self->wake_trail_affector);
    ADD_FLOAT(av1_g_00429298, &self->wake_delay);
    ADD_FLOAT(av1_g_004292a8, &self->ring_attack);
    ADD_FLOAT(av1_g_004292b8, &self->ring_sustain);
    ADD_FLOAT(av1_g_004292c8, &self->ring_release);
    ADD_FLOAT(av1_g_004292d8, &self->ring_grow_rate);
    ADD_FLOAT(av1_g_004292e8, &self->ring_wave_length);
    ADD_FLOAT(av1_g_0040fe88, &self->ring_wave_start_position);
    ADD_FLOAT(av1_g_004292f8, &self->ring_wave_height);
    ADD_FLOAT(av1_g_0040fea0, &self->ring_wave_phase_shift);
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            ADD_BYTE(CELL_LABEL(av1_g_00429310), &self->cells[i][j].in_use);
            ADD_BYTE(CELL_LABEL(av1_g_00429318), &self->cells[i][j].receive_shadows);
            ADD_BYTE(CELL_LABEL(av1_g_00429328), &self->cells[i][j].run_physics);
            ADD_BYTE(CELL_LABEL(av1_g_00429338), &self->cells[i][j].collides);
            ADD_BYTE(CELL_LABEL(av1_g_00429348), &self->cells[i][j].clamp_n);
            ADD_BYTE(CELL_LABEL(av1_g_00429350), &self->cells[i][j].clamp_s);
            ADD_BYTE(CELL_LABEL(av1_g_00429358), &self->cells[i][j].clamp_e);
            ADD_BYTE(CELL_LABEL(av1_g_00429360), &self->cells[i][j].clamp_w);
            ADD_BYTE(CELL_LABEL(av1_g_0040feb8), &self->cells[i][j].scale_wave_on_depth);
            ADD_BYTE(CELL_LABEL(av1_g_0040fed0), &self->cells[i][j].slow_waves_on_depth);
        }
    }
    ADD_TEXT(av1_g_00428de8, self->texture_file);
    for (i = 0; i < 5; i++) {
        ADD_INT(LAYER_LABEL(av1_g_00429370), &self->layers[i].texture_index);
        ADD_TEXT(LAYER_LABEL(av1_g_00429380), self->layers[i].method);
        ADD_BYTE(LAYER_LABEL(av1_g_00429388), &self->layers[i].pointsample);
        ADD_TEXT(LAYER_LABEL(av1_g_00429398), self->layers[i].blend);
        ADD_TEXT(LAYER_LABEL(av1_g_004293a0), self->layers[i].map_type);
        ADD_FLOAT(LAYER_LABEL(av1_g_004293b0), &self->layers[i].u_wrap);
        ADD_FLOAT(LAYER_LABEL(av1_g_004293b8), &self->layers[i].v_wrap);
        ADD_FLOAT(LAYER_LABEL(av1_g_004293c0), &self->layers[i].u_flow_rate);
        ADD_FLOAT(LAYER_LABEL(av1_g_004293d0), &self->layers[i].v_flow_rate);
        ADD_VEC(LAYER_LABEL(av1_g_004293e0), &self->layers[i].vertex_adj);
        ADD_VEC(LAYER_LABEL(av1_g_004293f0), &self->layers[i].normal_adj);
        ADD_VEC(LAYER_LABEL(av1_g_00429400), &self->layers[i].light);
        ADD_BOOL(LAYER_LABEL(av1_g_00429408), &self->layers[i].fade_edges);
        ADD_BOOL(LAYER_LABEL(av1_g_00429418), &self->layers[i].fade_center);
        ADD_BOOL(LAYER_LABEL(av1_g_00429428), &self->layers[i].fade_height);
        ADD_FLOAT(LAYER_LABEL(av1_g_0040fee8), &self->layers[i].opacity_over_time);
        ADD_FLOAT(LAYER_LABEL(av1_g_00429438), &self->layers[i].opacity);
    }
    ADD_VEC(av1_g_00429448, &self->noise_scale);
    ADD_FLOAT(av1_g_00429458, &self->noise_frequency);
}
