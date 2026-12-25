#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0011f1b8(s32 slot); /* the arrow is where it should be hit */
extern void av1_fn_0011f270(s32 slot); /* the arrow was missed */
extern void av1_fn_0011f340(s32 slot);
extern void av1_fn_0011f420(void); /* fades the glow of the bar */
extern void *av1_fn_0021d158(s32 size); /* allocates memory */
extern s32 av1_fn_0033f410(void *sprite); /* a sprite's constructor; gives the sprite back */
extern s32 av1_gp_004214cc; /* the texture that holds the sprites */
extern f32 av1_gp_00421540; /* the scale of the bar */
extern f32 av1_gp_00421544; /* the time until the next arrow */
extern u8 av1_g_004215f8[]; /* the bar's picture for each kind of arrow */
extern s32 av1_g_00421f38; /* the session */
extern u8 av1_g_0042ca80[8]; /* which arrows were hit */
extern f32 av1_g_0042ca8c; /* how far off the screen everything has slid */
extern s32 av1_g_00434b70[]; /* the parts of the bar */
extern s32 av1_g_00434b90[]; /* the arrows on the bar */
extern u8 av1_g_00434bb8[]; /* the note each arrow stands for */
extern s32 av1_g_00434be0[];
extern u8 av1_g_00434c08[]; /* the notes of the song */
extern u8 av1_g_0043f9a0[]; /* the game clock */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_000[0x8];
    Method destroy;
    Method set_image;
    u8 pad_018[0x88];
    Method set_position;
    Method get_position;
    u8 pad_0b0[0x10];
    Method set_scale;
    u8 pad_0c8[0x18];
    Method set_anchor;
    u8 pad_0e8[0x20];
    Method set_colour;
    Method set_frame;
    Method set_alpha;
    u8 pad_120[0x70];
    Method set_layer;
} SpriteVtbl;

typedef struct {
    u8 pad_000[0x1a0];
    s32 vtbl;
    u8 pad_1a4[0xc];
} Sprite;

/* One step of the song: the arrow to hit and, if not 0, a second one beside it. */
typedef struct {
    u16 arrow;
    u16 second;
} Note;

typedef struct {
    s32 frame[4];
} BarFrames;

typedef struct {
    u8 pad_00[0x1c];
    f32 frame_time;
} Clock;

typedef struct {
    u8 pad_000[0x1b0];
    s32 texture;
} Fonts;

typedef struct {
    u8 pad_0000[0x38d8];
    s32 fonts;
} Session;

static __inline__ Sprite *sprite(s32 address) { return (Sprite *)PS2_PTR(address); }
static __inline__ const SpriteVtbl *vtbl(s32 address) { return (const SpriteVtbl *)PS2_PTR(sprite(address)->vtbl); }
static __inline__ const Clock *game_clock(void) { return (const Clock *)av1_g_0043f9a0; }
static __inline__ Note *notes(void) { return (Note *)av1_g_00434bb8; }
static __inline__ s32 second_texture(void) { return ((const Fonts *)PS2_PTR(((const Session *)PS2_PTR(av1_g_00421f38))->fonts))->texture; }

/* Makes a new sprite and keeps it in one of the places on the bar. (C++: arrows[slot] = new Sprite;) */
static __inline__ void add_sprite(s32 slot) {
    void *sprite;
    av1_g_00434b90[slot] = (sprite = av1_fn_0021d158(sizeof(Sprite)), av1_fn_0033f410(sprite));
}

/* Tells the caller which arrows are to be hit now. */
static __inline__ void report(s32 *arrow, s32 *second, s32 now) {
    *arrow = now;
    *second = now;
}

/* Moves a time toward 0 by one step, without going past it. */
static __inline__ void run_down(f32 *time, f32 target, f32 step) {
    if (*time > target) {
        *time -= step;
        if (*time < target) *time = target;
    } else if (*time < target) {
        *time += step;
        if (*time > target) *time = target;
    }
}

/* Runs the row of arrows for one frame: adds the next arrow of the song when its time has come, slides the
   arrows down and reports which one is in the place where it has to be hit. */
void func_0011F970(f32 *speed, s32 *step, s32 *arrow, s32 *second, f32 faster, f32 top_speed, s32 hit) {
    BarFrames frames = *(const BarFrames *)av1_g_004215f8;
    Note note;
    f32 left, top, x, y;
    const Method *method;
    s32 slot, other;
    method = &vtbl(av1_g_00434b70[0])->get_position;
    PS2_CALLFN(void, (void *, f32 *, f32 *), method->fn)((u8 *)sprite(av1_g_00434b70[0]) + method->delta, &left, &top);
    run_down(&av1_gp_00421544, 0.0f, game_clock()->frame_time);
    if (av1_gp_00421544 == 0.0f) {
        note = ((const Note *)av1_g_00434c08)[*step];
        if (note.arrow) {
            for (slot = 0; slot < 10 && av1_g_00434b90[slot]; slot++) {
            }
            add_sprite(slot);
            method = &vtbl(av1_g_00434b90[slot])->set_image;
            PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b90[slot]) + method->delta, av1_gp_004214cc, note.arrow + 1, 0, 1, 1);
            method = &vtbl(av1_g_00434b90[slot])->set_anchor;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b90[slot]) + method->delta, 0.5f, 0.5f);
            switch (note.arrow) {
            case 1:
            case 3:
                method = &vtbl(av1_g_00434b90[slot])->set_position;
                PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b90[slot]) + method->delta, 15.0f - av1_g_0042ca8c + av1_gp_00421540 * 110.0f, av1_gp_00421540 * 30.0f + 140.0f);
                break;
            case 4:
                method = &vtbl(av1_g_00434b90[slot])->set_position;
                PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b90[slot]) + method->delta, 15.0f - av1_g_0042ca8c + av1_gp_00421540 * 140.0f, av1_gp_00421540 * 30.0f + 140.0f);
                break;
            case 2:
                method = &vtbl(av1_g_00434b90[slot])->set_position;
                PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b90[slot]) + method->delta, 15.0f - av1_g_0042ca8c + av1_gp_00421540 * 80.0f, av1_gp_00421540 * 30.0f + 140.0f);
                break;
            }
            method = &vtbl(av1_g_00434b90[slot])->set_layer;
            PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(av1_g_00434b90[slot]) + method->delta, 0x2002);
            method = &vtbl(av1_g_00434b90[slot])->set_colour;
            PS2_CALLFN(void, (void *, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b90[slot]) + method->delta, 255, 255, 255, 255);
            method = &vtbl(av1_g_00434b90[slot])->set_alpha;
            PS2_CALLFN(void, (void *, f32), method->fn)((u8 *)sprite(av1_g_00434b90[slot]) + method->delta, 0.75f);
            method = &vtbl(av1_g_00434b90[slot])->set_scale;
            PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b90[slot]) + method->delta, av1_gp_00421540 * 1.1f, av1_gp_00421540 * 1.1f);
            av1_g_0042ca80[slot] = 0;
            notes()[slot] = note;
            if (note.second) {
                for (other = 0; other < 10 && av1_g_00434b90[other]; other++) {
                }
                method = &vtbl(av1_g_00434b90[slot])->get_position;
                PS2_CALLFN(void, (void *, f32 *, f32 *), method->fn)((u8 *)sprite(av1_g_00434b90[slot]) + method->delta, &x, &y);
                add_sprite(other);
                method = &vtbl(av1_g_00434b90[other])->set_image;
                PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b90[other]) + method->delta, second_texture(), note.second + 21, 0, 1, 1);
                method = &vtbl(av1_g_00434b90[other])->set_anchor;
                PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b90[other]) + method->delta, 0.5f, 0.5f);
                method = &vtbl(av1_g_00434b90[other])->set_position;
                PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b90[other]) + method->delta, x + av1_gp_00421540 * 32.0f, y);
                method = &vtbl(av1_g_00434b90[other])->set_layer;
                PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)sprite(av1_g_00434b90[other]) + method->delta, 0x2002);
                method = &vtbl(av1_g_00434b90[other])->set_colour;
                PS2_CALLFN(void, (void *, s32, s32, s32, s32), method->fn)((u8 *)sprite(av1_g_00434b90[other]) + method->delta, 255, 255, 255, 255);
                method = &vtbl(av1_g_00434b90[other])->set_alpha;
                PS2_CALLFN(void, (void *, f32), method->fn)((u8 *)sprite(av1_g_00434b90[other]) + method->delta, 1.0f);
                method = &vtbl(av1_g_00434b90[other])->set_scale;
                PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)sprite(av1_g_00434b90[other]) + method->delta, av1_gp_00421540 * 1.1f, av1_gp_00421540 * 1.1f);
                av1_g_0042ca80[other] = 0;
                notes()[other] = note;
            }
            av1_gp_00421544 = 150.0f / *speed;
            (*step)++;
            *speed += faster;
            if (*speed > top_speed) *speed = top_speed;
        }
    }
    av1_fn_0011f420();
    report(arrow, second, 0);
    for (slot = 0; slot < 10; slot++) {
        if (av1_g_00434b90[slot]) {
            f32 from;
            PS2_CALLFN(void, (void *, f32 *, f32 *), vtbl(av1_g_00434b90[slot])->get_position.fn)((u8 *)sprite(av1_g_00434b90[slot]) + vtbl(av1_g_00434b90[slot])->get_position.delta, &x, &y);
            from = y;
            y += *speed * av1_gp_00421540 * game_clock()->frame_time;
            PS2_CALLFN(void, (void *, f32, f32), vtbl(av1_g_00434b90[slot])->set_position.fn)((u8 *)sprite(av1_g_00434b90[slot]) + vtbl(av1_g_00434b90[slot])->set_position.delta, x, y);
            if (y >= top + av1_gp_00421540 * 400.0f) {
                if (av1_g_00434b90[slot]) {
                    PS2_CALLFN(void, (void *, s32), vtbl(av1_g_00434b90[slot])->destroy.fn)((u8 *)sprite(av1_g_00434b90[slot]) + vtbl(av1_g_00434b90[slot])->destroy.delta, 3);
                }
                av1_g_00434b90[slot] = 0;
            } else if (y >= top + av1_gp_00421540 * 330.0f && from < top + av1_gp_00421540 * 330.0f) {
                PS2_CALLFN(void, (void *, f32), vtbl(av1_g_00434b90[slot])->set_alpha.fn)((u8 *)sprite(av1_g_00434b90[slot]) + vtbl(av1_g_00434b90[slot])->set_alpha.delta, 0.25f);
                report(arrow, second, -1);
            } else if (y >= top + av1_gp_00421540 * 230.0f && from < top + av1_gp_00421540 * 230.0f) {
                PS2_CALLFN(void, (void *, f32), vtbl(av1_g_00434b90[slot])->set_alpha.fn)((u8 *)sprite(av1_g_00434b90[slot]) + vtbl(av1_g_00434b90[slot])->set_alpha.delta, 1.0f);
                PS2_CALLFN(void, (void *, s32), vtbl(av1_g_00434b70[4])->set_frame.fn)((u8 *)sprite(av1_g_00434b70[4]) + vtbl(av1_g_00434b70[4])->set_frame.delta, frames.frame[notes()[slot].arrow - 1]);
                *arrow = notes()[slot].arrow;
                *second = notes()[slot].second;
                av1_g_00434be0[slot] = 0;
            }
            if (av1_g_00434b90[slot]) {
                if (y >= top + av1_gp_00421540 * 230.0f && y < top + av1_gp_00421540 * 330.0f) {
                    av1_fn_0011f1b8(slot);
                    if (hit) av1_g_0042ca80[slot] = 1;
                    av1_fn_0011f340(slot);
                } else if (y >= top + av1_gp_00421540 * 330.0f) {
                    av1_fn_0011f270(slot);
                }
            }
        }
    }
}
