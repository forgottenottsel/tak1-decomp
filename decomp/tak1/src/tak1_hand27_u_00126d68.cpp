#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_round.h"

extern "C" {
extern s32 av1_fn_001b1380(s32 thing); /* the name of a thing, as text */
extern void av1_fn_0021a288(s32 *free_bytes, s32 *free_handles, s32 *used_bytes, s32 *used_handles);
extern s32 av1_fn_0021a2e0(void);
extern void av1_fn_0021a360(void *a0, void *highest);
extern s32 av1_fn_0021a3a8(void);
extern s32 av1_fn_00223588(void);
extern s32 av1_fn_00223590(void);
extern s32 av1_fn_00223598(void);
extern void av1_fn_0033f5a8(void *screen, void *label);
extern void av1_fn_0033fcd8(void *screen);
extern s32 av1_fn_00343040(const char *format, ...); /* text built from a format */
extern void av1_fn_00343d20(void *label, s32 text);
extern s32 av1_g_003e53c0[];
extern const char av1_g_003f1860[]; /* "TakPos: X=%.0f Y=%.0f Z=%.0f" */
extern const char av1_g_003f1880[]; /* "%3ld Textures %7ld bytes Insts A/I: %ld/%ld" */
extern const char av1_g_003f18b0[]; /* " CPU: %7ld uS  %1.2f frames  %2d Hz  %4ld bones" */
extern const char av1_g_003f18e0[]; /* "Rend: %7ld uS  %1.2f frames  %2d Hz  %4ld bones" */
extern const char av1_g_003f1910[]; /* "Stal: %7ld uS  %7ld uS  Chunks: %d/%d/%d" */
extern const char av1_g_003f1940[]; /* "Vtxs: %7ld   %7ld/frame   %7ld/sec" */
extern const char av1_g_003f1968[]; /* "Not using Avalanche memory manager" */
extern const char av1_g_003f1990[]; /* "Heap:  0x%08x, %d, %d handles" */
extern const char av1_g_003f19b0[]; /* "Free: %d bytes, %d handles" */
extern const char av1_g_003f19d0[]; /* "Alloc: %d bytes, %d handles" */
extern const char av1_g_003f19f0[]; /* "High: %d bytes (%s)" */
extern const char av1_g_003f1a08[]; /* "Shadow tris/tris in frustum: %d/%d" */
extern const char av1_g_00421da8[]; /* "FPS %3.0f" */
extern const char av1_g_00421dc0[]; /* "On" */
extern const char av1_g_00421dc8[]; /* "Off" */
extern u8 av1_g_00441020[];
extern u8 av1_g_00441114[];
extern f32 av1_g_00427e94; /* the time the last frame took */
extern s32 av1_g_00421f38;
extern s32 av1_g_0042820c;

}

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

/* The object a virtual function is called on. */
static __inline__ void *adjusted(void *object, const Method *method) { return (u8 *)object + method->delta; }

typedef struct {
    u8 pad_000[0xa0];
    Method set_position;
    u8 pad_0a8[0x38];
    Method set_anchor;
    u8 pad_0e8[0x88];
    Method set_colour;
    u8 pad_178[0x1b0];
    Method set_text;
    u8 pad_330[0x78];
    Method set_size;
} LabelVtbl;

typedef struct {
    u8 pad_000[0x1a0];
    s32 vtbl;
} Widget;

struct Label : Widget {
    u8 pad_1a4[0x5c];
};

typedef struct {
    u8 pad_00[0x28];
    Method name;
} ThingVtbl;

typedef struct {
    u8 pad_00[0xc];
    s32 vtbl;
} Thing;

typedef struct {
    u8 pad_00[0x84];
    s32 touched;
} Picker;

typedef struct {
    u8 pad_0000[0x41f0];
    Label fps;
    Label position;
    u8 pad_45f0[0x6d0];
    Label touched;
    Label textures;
    Label cpu;
    Label render;
    Label stall;
    Label vertices;
    u8 pad_58c0[0x200];
    Label log[8];
    s32 first_line;
    u8 shown[4];
} DebugScreen;

typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;
} Player;

typedef struct {
    u8 pad_0000[0x24c];
    s32 player;
    u8 pad_0250[4];
    s32 has_player;
    u8 pad_0258[0x36aa];
    u8 show_memory;
} Session;

typedef struct {
    u8 pad_00[0x2c];
    s32 instances_a;
    s32 instances_b;
    u32 vertices;
    u8 pad_38[0x20];
    s32 textures;
    s32 texture_bytes;
    s32 render_time;
    s32 frame_time;
    s32 stall_a;
    s32 stall_b;
    s32 idle_time;
    s32 shadow_triangles;
    s32 shadow_in_view;
    s32 cpu_bones;
    s32 pad_80;
    s32 render_bones;
} Stats;

/* The method table of a label. */
#define LABEL_TABLE(label) ((const LabelVtbl *)PS2_PTR((label).Widget::vtbl))
/* Two ways to call a label's method. The text calls take the method's address once, before the text is built;
 * the calls on log[] look the table up again for the delta and for the function, as a compiler-made virtual call on
 * an array element does. The retail code differs in the same way: neither form alone gives it. */
/* Calls one method of a label. */
#define LABEL_CALL(label, method, params, ...) \
    PS2_CALLFN(void, params, LABEL_TABLE(label)->method.fn)((u8 *)&(label) + LABEL_TABLE(label)->method.delta, __VA_ARGS__)

/* Gives a label a new text. */
#define SET_TEXT(label, text) \
    { \
        const Method *method = &LABEL_TABLE(label)->set_text; \
        PS2_CALLFN(void, (void *, s32), method->fn)(adjusted(&(label), method), text); \
    }

static __inline__ const Session *session(void) { return (const Session *)PS2_PTR(av1_g_00421f38); }
static __inline__ const Player *session_player(void) { return (const Player *)PS2_PTR(session()->has_player ? session()->player : 0); }

static __inline__ f32 vec3_x(ps2_u128 v) {
    f32 x;
    PS2_MMI_W0_F(x, v);
    return x;
}

static __inline__ f32 vec3_y(ps2_u128 v) {
    f32 y;
    PS2_MMI_PROT3W_W1_NV(y, v);
    return y;
}

static __inline__ f32 vec3_z(ps2_u128 v) {
    f32 z;
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    return z;
}

enum { SHOW_ALL, SHOW_FPS, SHOW_POSITION, SHOW_TOUCHED };

static __inline__ u8 is_shown(const DebugScreen *self, s32 item) { return self->shown[item]; }

/* What the player is touching. */
static __inline__ s32 touched_name(const Picker *picker) {
    Thing *thing = (Thing *)PS2_PTR(picker->touched);
    const Method *method;
    if (!thing) return 0;
    method = &((const ThingVtbl *)PS2_PTR(thing->vtbl))->name;
    return PS2_CALLFN(s32, (void *), method->fn)(adjusted(thing, method));
}

/* Fills in and draws the debug screen: frame rate, player position, render statistics, memory use and the log. */
extern "C" void func_00126D68(DebugScreen *self) {
    if (is_shown(self, SHOW_ALL) || is_shown(self, SHOW_FPS)) av1_fn_00343d20(&self->fps, av1_fn_00343040(av1_g_00421da8, (f64)(1.0f / av1_g_00427e94)));
    if (is_shown(self, SHOW_ALL) || is_shown(self, SHOW_POSITION)) {
        ps2_u128 position = session_player()->position;
        av1_fn_00343d20(&self->position, av1_fn_00343040(av1_g_003f1860, (f64)vec3_x(position), (f64)vec3_y(position), (f64)vec3_z(position)));
    }
    if (is_shown(self, SHOW_ALL) || is_shown(self, SHOW_TOUCHED)) av1_fn_00343d20(&self->touched, av1_fn_001b1380(touched_name((const Picker *)PS2_PTR(av1_g_0042820c))));
    if (self->shown[SHOW_ALL]) {
        f32 render_time = (f32)((const Stats *)av1_g_00441020)->render_time;
        f32 render_frames = render_time * 5.9939994e-05f;
        s32 render_rate = 60U / (u32)ps2_ceil(render_frames);
        f32 cpu_time = (f32)(((const Stats *)av1_g_00441020)->frame_time - ((const Stats *)av1_g_00441020)->idle_time);
        f32 cpu_frames = cpu_time * 5.9939994e-05f;
        s32 cpu_rate = (u32)ps2_ceil(60.0f / cpu_frames);
        u32 vertices = ((const Stats *)av1_g_00441020)->vertices;
        s32 frame_vertices = (u32)((f32)vertices / render_frames);
        s32 second_vertices = frame_vertices * 60;
        f32 stall_b = (f32)((const Stats *)av1_g_00441020)->stall_b;
        f32 stall_a = (f32)((const Stats *)av1_g_00441020)->stall_a;
        s32 i, first;
        SET_TEXT(self->textures, av1_fn_00343040(av1_g_003f1880, ((const Stats *)av1_g_00441020)->textures, ((const Stats *)av1_g_00441020)->texture_bytes, ((const Stats *)av1_g_00441020)->instances_a, ((const Stats *)av1_g_00441020)->instances_b));
        SET_TEXT(self->cpu, av1_fn_00343040(av1_g_003f18b0, (u32)cpu_time, (f64)cpu_frames, cpu_rate, ((const Stats *)av1_g_00441020)->cpu_bones));
        SET_TEXT(self->render, av1_fn_00343040(av1_g_003f18e0, (u32)render_time, (f64)render_frames, render_rate, ((const Stats *)av1_g_00441020)->render_bones));
        SET_TEXT(self->stall, av1_fn_00343040(av1_g_003f1910, (u32)stall_b, (u32)stall_a, av1_fn_00223598(), av1_fn_00223590(), av1_fn_00223588()));
        SET_TEXT(self->vertices, av1_fn_00343040(av1_g_003f1940, vertices, frame_vertices, second_vertices));
        if (session()->show_memory) {
            if (!av1_g_003e53c0[2]) {
                SET_TEXT(self->render, PS2_ADDR(av1_g_003f1968));
            } else {
                s32 free_bytes, free_handles, used_bytes, used_handles, highest;
                av1_fn_0021a288(&free_bytes, &free_handles, &used_bytes, &used_handles);
                av1_fn_0021a360(0, &highest);
                SET_TEXT(self->textures, av1_fn_00343040(av1_g_003f1990, av1_g_003e53c0[2], av1_fn_0021a3a8(), av1_g_003e53c0[1]));
                SET_TEXT(self->cpu, av1_fn_00343040(av1_g_003f19b0, free_bytes, free_handles));
                SET_TEXT(self->render, av1_fn_00343040(av1_g_003f19d0, used_bytes, used_handles));
                SET_TEXT(self->stall, av1_fn_00343040(av1_g_003f19f0, highest, av1_fn_0021a2e0() ? av1_g_00421dc0 : av1_g_00421dc8));
            }
        }
        if (av1_g_00441114[0]) {
            SET_TEXT(self->render, av1_fn_00343040(av1_g_003f1a08, ((const Stats *)av1_g_00441020)->shadow_triangles, ((const Stats *)av1_g_00441020)->shadow_in_view));
        }
        first = self->first_line;
        for (i = 0; i < 8; i++) {
            s32 index = (first + i) % 8;
            av1_fn_0033f5a8(self, &self->log[index]);
            LABEL_CALL(self->log[index], set_anchor, (void *, f32, f32), 1.0f, 0.0f);
            LABEL_CALL(self->log[index], set_position, (void *, f32, f32), 608.0f, i * 20.0f + 60.0f);
            LABEL_CALL(self->log[index], set_colour, (void *, s32, s32, s32, s32), 0xc0, 0xc0, 0xc0, 0xff);
            LABEL_CALL(self->log[index], set_size, (void *, f32), 24.0f);
        }
    }
    av1_fn_0033fcd8(self);
}
