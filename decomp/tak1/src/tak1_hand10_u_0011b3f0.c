#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[0x1a0]; s32 vtable; u8 pad1a4[0xc]; } Widget;

/* Virtual call: table entry at byte offset `off`, `this` adjusted by the entry's delta. */
#define ENTRY(w, off) ((const VEntry *)PS2_PTR((w)->vtable + (off)))
#define SELF(w, entry) (PS2_ADDR(w) + (entry)->delta)
#define VCALL(ret, types, w, off) PS2_CALLFN(ret, types, ENTRY(w, off)->fn)

typedef struct {
    u8 pad0[0x16ef0]; Widget music_off[10]; Widget music_on[10]; Widget effects_on[10]; Widget effects_off[10];
    f32 pad1b270[3]; f32 music; f32 effects;
} SoundScreen;

#define LOAD(w, image) VCALL(void, (s32, s32, s32, s32, s32), w, 0x68)(SELF(w, ENTRY(w, 0x68)), image, 0, 1, 1)
#define CENTER(w) VCALL(void, (s32), w, 0x78)(SELF(w, ENTRY(w, 0x78)))
#define SET_COLOR(w, r, g, b, a) VCALL(void, (s32, f32, f32, f32, f32), w, 0x100)(SELF(w, ENTRY(w, 0x100)), r, g, b, a)
#define SET_LAYER(w, layer) VCALL(void, (s32, s32), w, 0x190)(SELF(w, ENTRY(w, 0x190)), layer)
#define SHOW(w) VCALL(void, (s32), w, 0x1a0)(SELF(w, ENTRY(w, 0x1a0)))
#define HIDE(w) VCALL(void, (s32), w, 0x1b0)(SELF(w, ENTRY(w, 0x1b0)))
#define WIDTH(w) VCALL(f32, (s32), w, 0x200)(SELF(w, ENTRY(w, 0x200)))
/* Puts mark `i` of a row next to the previous one. */
#define PLACE_IN_ROW(w, y) \
    { \
        const VEntry *move = ENTRY(w, 0xe8); \
        s32 self = SELF(w, move); \
        PS2_CALLFN(void, (s32, f32, f32), move->fn)(self, WIDTH(w) * (f32)i + 210.0f, y); \
    }

/* Builds the two volume bars (music and sound effects): ten lit and ten dark marks each, one of each pair shown. */
void func_0011B3F0(SoundScreen *screen) {
    s32 i;

    for (i = 0; i < 10; i++) {
        LOAD(&screen->music_on[i], 0x31);
        CENTER(&screen->music_on[i]);
        PLACE_IN_ROW(&screen->music_on[i], 100.0f)
        SET_COLOR(&screen->music_on[i], 1.0f, 1.0f, 1.0f, 1.0f);
        SET_LAYER(&screen->music_on[i], 0x6000);
        HIDE(&screen->music_on[i]);

        LOAD(&screen->music_off[i], 0x30);
        PLACE_IN_ROW(&screen->music_off[i], 100.0f)
        CENTER(&screen->music_off[i]);
        SET_COLOR(&screen->music_off[i], 1.0f, 1.0f, 1.0f, 1.0f);
        SET_LAYER(&screen->music_off[i], 0x6000);
        HIDE(&screen->music_off[i]);
        if (i < (s32)(screen->music * 10.0f + 0.5f) && screen->music > 0.0f) SHOW(&screen->music_on[i]);
        else SHOW(&screen->music_off[i]);

        LOAD(&screen->effects_on[i], 0x31);
        CENTER(&screen->effects_on[i]);
        PLACE_IN_ROW(&screen->effects_on[i], 130.0f)
        SET_COLOR(&screen->effects_on[i], 1.0f, 1.0f, 1.0f, 1.0f);
        SET_LAYER(&screen->effects_on[i], 0x6000);
        HIDE(&screen->effects_on[i]);

        LOAD(&screen->effects_off[i], 0x30);
        CENTER(&screen->effects_off[i]);
        PLACE_IN_ROW(&screen->effects_off[i], 130.0f)
        SET_COLOR(&screen->effects_off[i], 1.0f, 1.0f, 1.0f, 1.0f);
        SET_LAYER(&screen->effects_off[i], 0x6000);
        HIDE(&screen->effects_off[i]);
        if (i < (s32)(screen->effects * 10.0f + 0.5f) && screen->effects > 0.0f) SHOW(&screen->effects_on[i]);
        else SHOW(&screen->effects_off[i]);
    }
}
