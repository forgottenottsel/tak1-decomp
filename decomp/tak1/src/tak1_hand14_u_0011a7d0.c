#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00335e80(void *help, u8 a1);
extern void av1_fn_00335e88(void *help, s32 which, const void *text, s32 texture, s32 frame);
extern void av1_fn_00336040(void *help, f32 a1, f32 a2, f32 a3);
extern void av1_fn_003360c8(void *help, s32 which, f32 a2, f32 a3, f32 a4);
extern void av1_fn_00336280(void *help, s32 which, f32 x, f32 y);
extern void av1_fn_003362c0(void *help, s32 which, f32 x, f32 y);
extern void av1_fn_0033b8e0(void *list); /* empties a list */
extern void av1_fn_0033bc00(void *list, const void *text, s32 event); /* adds a line to a list */
extern void av1_fn_0033bf08(void *list, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033bf28(void *list, f32 r, f32 g, f32 b, f32 a);
extern void av1_fn_0033bf48(void *list, f32 x, f32 y);
extern void av1_fn_0033bf60(void *list, s32 a1, s32 a2, s32 a3, s32 a4);
extern void av1_fn_0033bf80(void *list, f32 a1, f32 a2, f32 a3);
extern void av1_fn_0033bf98(void *list, f32 a1);
extern void av1_fn_0033c080(void *list, f32 left, f32 top, f32 right, f32 bottom);
extern f32 av1_fn_0033f728(void); /* the width of the screen */
extern f32 av1_fn_0033f760(void); /* the height of the screen */
extern void av1_fn_0033f838(void *sprite, s32 texture, s32 frame, s32 a3, s32 a4, s32 a5);
extern void av1_fn_00340248(void *part, f32 x, f32 y); /* places a part */
extern void av1_fn_003402f0(void *part, f32 x, f32 y);
extern void av1_fn_00340318(void *part, f32 x, f32 y); /* scales a part */
extern void av1_fn_00340328(void *part); /* hides a part */
extern void av1_fn_00340348(void *part, f32 width, f32 height);
extern void av1_fn_003403f0(void *part, s32 layer);
extern void av1_fn_003404c8(void *part, f32 r, f32 g, f32 b, f32 a); /* colours a part */
extern f32 av1_fn_00341120(const void *part); /* a part's width */
extern f32 av1_fn_00349948(void *sound); /* the volume of the sounds */
extern f32 av1_fn_003499a0(void *sound); /* the volume of the music */
extern s32 av1_fn_00349a58(void *sound); /* 1 for stereo */
extern void av1_fn_0034b9a8(void *sound, const void *name, f32 a2, f32 a3, s32 a4); /* starts a tune */
extern void av1_fn_0034e2e0(void *sound, s32 a1);
extern s32 av1_fn_00381438(const void *text); /* the length of a text */
extern s32 av1_g_00421628; /* the program */
extern s32 av1_g_00421f38; /* the session */
extern s32 av1_g_0042b988; /* the sound player */
extern s32 av1_g_003ded38[][7]; /* the levels; the third word is the name of the tune */
extern u8 av1_g_003efe70[]; /* "shell\\gadgets.dbl" */
extern u8 av1_g_004210d0[]; /* "Audio Setting" */
extern u8 av1_g_004210e0[]; /* "Sound Volume" */
extern u8 av1_g_004210f0[]; /* "Music Volume" */
extern u8 av1_g_00421100[]; /* "Vibration" */
extern u8 av1_g_00421110[]; /* "Default" */
extern u8 av1_g_00421118[]; /* "Done" */
extern u8 av1_g_00420da8[]; /* "Move" */
extern u8 av1_g_00420db0[]; /* "Select" */
extern u8 av1_g_00420db8[]; /* "Cancel" */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

typedef struct {
    u8 pad_0000[0x10];
    Method set_image;
} SpriteVtbl;

typedef struct {
    u8 pad_0000[0x1a0];
    s32 vtbl;
    u8 pad_01a4[0x8];
    s32 word_1ac;
} Sprite;

typedef struct {
    u8 pad_0000[0x10];
    Method set_image;
    u8 pad_0018[0x68];
    Method set_size;
    u8 pad_0088[0x28];
    Method set_anchor;
    u8 pad_00b8[0x48];
    Method set_colour;
    u8 pad_0108[0x218];
    Method show;
    Method fade;
    u8 pad_0330[0x18];
    Method method_348;
    u8 pad_0350[0x10];
    Method open;
    u8 pad_0368[0x8];
    Method texture;
    u8 pad_0378[0xa8];
    Method method_420;
    u8 pad_0428[0xe8];
    Method method_510;
} PanelVtbl;

typedef struct {
    u8 pad_0000[0x2f50];
    f32 height;
    u8 pad_2f54[0x48];
    s32 word_2f9c;
} Title;

typedef struct {
    u8 pad_0000[0x502c];
    f32 height;
    u8 pad_5030[0xc];
    s32 word_503c;
} Help;

typedef struct {
    u8 pad_0000[0x2c];
    f32 width;
    f32 height;
    u8 pad_0034[0xb308];
    s32 word_b33c;
} List;

/* The page with the sound settings. */
typedef struct {
    u8 pad_0000[0x2c];
    f32 width;
    f32 height;
    u8 pad_0034[0x16c];
    s32 vtbl;
    u8 pad_01a4[0x1c];
    Title title;
    u8 subtitle[0x31a0];
    Help help;
    List list;
    Sprite pointer;
    Sprite stereo;
    Sprite mono;
    Sprite vibration_on;
    Sprite vibration_off;
    Sprite sound_empty[10];
    Sprite sound_full[10];
    Sprite music_full[10];
    Sprite music_empty[10];
    u8 old_f8;
    u8 old_vibration;
    u8 vibration;
    u8 pad_1b273[0x1];
    f32 old_sound_volume;
    f32 old_music_volume;
    f32 sound_volume;
    f32 music_volume;
    s32 sound_mode;
} Panel;

typedef struct {
    u8 pad_0000[0x28];
    f32 sound_volume;
    f32 music_volume;
} Settings;

typedef struct {
    u8 pad_0000[0xc8];
    Settings settings;
    u8 flag_f8;
    u8 vibration;
} App;

typedef struct {
    u8 pad_0000[0x4];
    s32 level;
} Setup;

typedef struct {
    u8 pad_0000[0x21c];
    s32 setup;
} Session;

typedef struct {
    u8 pad_0000[0x7c];
    u8 flag_7c;
} SoundPlayer;

static __inline__ App *app(void) { return (App *)PS2_PTR(av1_g_00421628); }
static __inline__ Settings *settings(void) { return &app()->settings; }
static __inline__ SoundPlayer *sound(void) { return (SoundPlayer *)PS2_PTR(av1_g_0042b988); }
static __inline__ const PanelVtbl *vtbl(const Panel *self) { return (const PanelVtbl *)PS2_PTR(self->vtbl); }
static __inline__ const SpriteVtbl *sprite_vtbl(const Sprite *sprite) { return (const SpriteVtbl *)PS2_PTR(sprite->vtbl); }

/* The picture that holds all the small images. */
static __inline__ s32 texture(Panel *self) {
    const Method *method = &vtbl(self)->texture;
    return PS2_CALLFN(s32, (void *), method->fn)((u8 *)self + method->delta);
}

/* Opens the page with the sound settings and builds everything on it. */
void func_0011A7D0(Panel *self) {
    const void *tune;
    f32 width, height;
    s32 level, i;
    level = ((const Setup *)PS2_PTR(((const Session *)PS2_PTR(av1_g_00421f38))->setup))->level;
    self->old_f8 = app()->flag_f8;
    if (level == 33) level = 0;
    self->old_vibration = app()->vibration;
    {
        const Method *method = &vtbl(self)->open;
        PS2_CALLFN(void, (void *, const void *), method->fn)((u8 *)self + method->delta, av1_g_003efe70);
    }
    width = av1_fn_0033f728() * 0.7f;
    height = av1_fn_0033f760() * 0.62f;
    {
        const Method *method = &vtbl(self)->set_image;
        PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)self + method->delta, texture(self), 9, 0, 1, 1);
    }
    {
        const Method *method = &vtbl(self)->set_anchor;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)self + method->delta, 0.5f, 0.5f);
    }
    {
        const Method *method = &vtbl(self)->set_size;
        PS2_CALLFN(void, (void *, f32, f32), method->fn)((u8 *)self + method->delta, width, height);
    }
    {
        const Method *method = &vtbl(self)->set_colour;
        PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)self + method->delta, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    {
        const Method *method = &vtbl(self)->method_420;
        PS2_CALLFN(void, (void *, f32, f32, f32, f32), method->fn)((u8 *)self + method->delta, 0.0f, 0.0f, 0.0f, 40.0f);
    }
    {
        const Method *method = &vtbl(self)->method_348;
        PS2_CALLFN(void, (void *, f32, f32, f32), method->fn)((u8 *)self + method->delta, 50.0f, 0.0f, 0.5f);
    }
    av1_fn_003404c8(self->subtitle, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_0033b8e0(&self->list);
    av1_fn_0033bf80(&self->list, 32.0f, -4.0f, 0.0f);
    av1_fn_0033bf60(&self->list, 1, 255, 2, 2);
    av1_fn_0033bf98(&self->list, 1.0f);
    av1_fn_0033bf08(&self->list, 0.87f, 0.66f, 0.24f, 1.0f);
    av1_fn_0033bf28(&self->list, 0.91f, 0.79f, 0.55f, 1.0f);
    av1_fn_0033bf48(&self->list, 1.0f, 1.0f);
    av1_fn_0033bc00(&self->list, av1_g_004210d0, 0x102);
    av1_fn_0033bc00(&self->list, av1_g_004210e0, 0x103);
    av1_fn_0033bc00(&self->list, av1_g_004210f0, 0x104);
    av1_fn_0033bc00(&self->list, av1_g_00421100, 0x105);
    av1_fn_0033bc00(&self->list, av1_g_00421110, 0x106);
    av1_fn_0033bc00(&self->list, av1_g_00421118, -0x7fffffff);
    av1_fn_00340348(&self->list, self->width * 0.4f, self->height - self->title.height - self->help.height);
    av1_fn_0033c080(&self->list, 4.0f, 4.0f, 4.0f, 4.0f);
    av1_fn_00340248(&self->list, self->list.width * 0.5f, self->list.height * 0.5f + self->title.height);
    av1_fn_00335e88(&self->help, 0, av1_g_00420da8, texture(self), 30);
    av1_fn_00335e88(&self->help, 1, av1_g_00420db0, texture(self), 23);
    av1_fn_00335e88(&self->help, 2, av1_g_00420db8, texture(self), 22);
    av1_fn_00336040(&self->help, 32.0f, -4.0f, 0.0f);
    av1_fn_00340318(&self->help, 1.0f, 1.0f);
    av1_fn_00335e80(&self->help, 1);
    av1_fn_003362c0(&self->help, 0, 0.6f, 0.6f);
    av1_fn_003360c8(&self->help, 0, 53.3f, -4.0f, 0.0f);
    av1_fn_00336280(&self->help, 0, 0.0f, -5.0f);
    av1_fn_00336280(&self->help, 1, 150.0f, -18.0f);
    av1_fn_00336280(&self->help, 2, 275.0f, -18.0f);
    av1_fn_0033f838(&self->pointer, texture(self), 47, 0, 1, 1);
    av1_fn_00340318(&self->pointer, 0.8f, 0.8f);
    av1_fn_00340248(&self->pointer, av1_fn_00341120(&self->pointer) * 0.5f - 10.0f, 0.0f);
    av1_fn_003404c8(&self->pointer, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_003403f0(&self->pointer, 0x6000);
    self->sound_mode = av1_fn_00349a58(sound());
    if (self->sound_mode == 1) {
        av1_fn_0033f838(&self->stereo, texture(self), 50, 0, 1, 1);
        av1_fn_0033f838(&self->mono, texture(self), 53, 0, 1, 1);
    } else {
        av1_fn_0033f838(&self->stereo, texture(self), 51, 0, 1, 1);
        av1_fn_0033f838(&self->mono, texture(self), 52, 0, 1, 1);
    }
    av1_fn_003402f0(&self->stereo, 210.0f, 57.0f);
    av1_fn_003404c8(&self->stereo, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_003403f0(&self->stereo, 0x6000);
    av1_fn_003402f0(&self->mono, 300.0f, 57.0f);
    av1_fn_00340328(&self->mono);
    av1_fn_003404c8(&self->mono, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_003403f0(&self->mono, 0x6000);
    self->sound_volume = self->old_sound_volume = settings()->sound_volume;
    self->music_volume = self->old_music_volume = settings()->music_volume;
    for (i = 0; i < 10; i++) {
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->sound_full[i])->vtbl))->set_image;
            PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)(&self->sound_full[i]) + method->delta, texture(self), 49, 0, 1, 1);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->sound_empty[i])->vtbl))->set_image;
            PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)(&self->sound_empty[i]) + method->delta, texture(self), 48, 0, 1, 1);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->music_full[i])->vtbl))->set_image;
            PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)(&self->music_full[i]) + method->delta, texture(self), 49, 0, 1, 1);
        }
        {
            const Method *method = &((const SpriteVtbl *)PS2_PTR((&self->music_empty[i])->vtbl))->set_image;
            PS2_CALLFN(void, (void *, s32, s32, s32, s32, s32), method->fn)((u8 *)(&self->music_empty[i]) + method->delta, texture(self), 48, 0, 1, 1);
        }
    }
    {
        const Method *method = &vtbl(self)->method_510;
        PS2_CALLFN(void, (void *), method->fn)((u8 *)self + method->delta);
    }
    self->vibration = app()->vibration;
    if (self->vibration) {
        av1_fn_0033f838(&self->vibration_on, texture(self), 45, 0, 1, 1);
        av1_fn_0033f838(&self->vibration_off, texture(self), 43, 0, 1, 1);
    } else {
        av1_fn_0033f838(&self->vibration_on, texture(self), 46, 0, 1, 1);
        av1_fn_0033f838(&self->vibration_off, texture(self), 44, 0, 1, 1);
    }
    av1_fn_003402f0(&self->vibration_on, 210.0f, 155.0f);
    av1_fn_00340328(&self->vibration_on);
    av1_fn_003404c8(&self->vibration_on, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_003403f0(&self->vibration_on, 0x6000);
    av1_fn_003402f0(&self->vibration_off, 300.0f, 155.0f);
    av1_fn_00340328(&self->vibration_off);
    av1_fn_003404c8(&self->vibration_off, 1.0f, 1.0f, 1.0f, 1.0f);
    av1_fn_003403f0(&self->vibration_off, 0x6000);
    settings()->sound_volume = av1_fn_00349948(sound());
    settings()->music_volume = av1_fn_003499a0(sound());
    av1_fn_003403f0(&self->title, 0x4e20);
    av1_fn_0034e2e0(sound(), 0);
    tune = PS2_PTR(av1_g_003ded38[level][2]);
    if (av1_fn_00381438(tune)) av1_fn_0034b9a8(sound(), tune, 4.0f, 0.0f, 1);
    sound()->flag_7c = 0;
    {
        const Method *method = &vtbl(self)->fade;
        PS2_CALLFN(void, (void *, s32, f32), method->fn)((u8 *)self + method->delta, 0, 0.75f);
    }
    {
        const Method *method = &vtbl(self)->show;
        PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)self + method->delta, 1);
    }
}
