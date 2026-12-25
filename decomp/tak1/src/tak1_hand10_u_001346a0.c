#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[0x1a0]; s32 vtable; } Widget;

/* Virtual call: table entry at byte offset `off`, `this` adjusted by the entry's delta. */
#define ENTRY(w, off) ((const VEntry *)PS2_PTR((w)->vtable + (off)))
#define SELF(w, entry) (PS2_ADDR(w) + (entry)->delta)
#define VCALL(ret, types, w, off) PS2_CALLFN(ret, types, ENTRY(w, off)->fn)

typedef struct {
    u8 pad0[0x1a0]; s32 vtable; u8 pad1a4[0x9e6c];
    s32 up_delay; s32 down_delay; s32 level; u8 state; u8 pada01d[3]; s32 blink; u8 enabled; u8 pada025; u8 slots; u8 chapter;
} Picker;
typedef struct { s32 name; s32 id; u8 chapter; u8 kind; u8 pada[0x1e]; } Level;
typedef struct { u8 pad0[0x104]; u8 counters[4]; } Save;

/* Level table entry: name, id, chapter it belongs to, kind. */
#define LEVEL_NAME(i) (((const Level *)(const void *)av1_g_0042d780[i])->name)
#define LEVEL_ID(i) (av1_g_0042d780[i][1])
#define LEVEL_CHAPTER(i) (((const Level *)(const void *)av1_g_0042d780[i])->chapter)
#define LEVEL_KIND(i) (((const Level *)(const void *)av1_g_0042d780[i])->kind)
#define SAVE ((Save *)PS2_PTR(av1_gp_00421628))
#define METHOD(self, off) VCALL(void, (s32), self, off)(SELF(self, ENTRY(self, off)))

extern s32 av1_fn_001213e0(void *save, s32 level, s32 a2);
extern s32 av1_fn_00123770(void *counters, void *format, void *a2, s32 level);
extern s32 av1_fn_00287fe0(void *sound, s32 a1, f32 volume, f32 a3);
extern s32 av1_fn_003811d0(s32 a, void *b);
extern u8 av1_g_00420b48[];
extern u8 av1_g_00420c78[];
extern u8 av1_g_00421130[];
extern s32 av1_gp_00421628;
extern u8 av1_g_00421c10[];
extern u8 av1_g_00421f08[];
extern s32 av1_g_0042d780[][10];

/* Handles "next" in the level picker: steps forward to the nearest level that can be selected. */
void func_001346A0(Picker *self) {
    if (self->state == 2) {
        s32 last = self->slots - 1;

        self->down_delay++;
        if (self->down_delay > last) {
            self->down_delay = last;
            return;
        }
        av1_fn_00287fe0(av1_g_00421130, 0, 1.0f, 0.0f);
        METHOD(self, 0x428);
    } else if (self->enabled) {
        s32 start = self->level;
        s32 found, i;

        do {
            found = 0;
            i = 0;
            METHOD(self, 0x3e0);
            if (av1_fn_00123770(SAVE->counters, av1_g_00421f08, av1_g_00420b48, self->level) != 0) {
                for (; av1_fn_003811d0(LEVEL_NAME(i), av1_g_00421c10) != 0 && !found; i++) {
                    if (LEVEL_KIND(i) < 4) {
                        if (self->state == 0 && LEVEL_KIND(i) == 0 && LEVEL_ID(i) == self->level) {
                            if (LEVEL_CHAPTER(i) <= self->chapter) found = 1;
                        }
                        if (self->state == 1 && LEVEL_KIND(i) == 0 && LEVEL_ID(i) == self->level)
                            found = 1;
                    }
                }
            }
            if (start == self->level) found = 1;
        } while (av1_fn_001213e0(SAVE, self->level, 0) == 0 || !found);
        if (start != self->level) {
            self->up_delay = 0;
            METHOD(self, 0x408);
            METHOD(self, 0x3f8);
            self->down_delay = 0;
            av1_fn_00287fe0(av1_g_00420c78, 0, 1.0f, 0.0f);
            if (self->state == 0) METHOD(self, 0x418);
            else METHOD(self, 0x420);
        }
    } else if (self->state == 0) {
        s32 count = 0;
        s32 i;

        for (i = 0; av1_fn_003811d0(LEVEL_NAME(i), av1_g_00421c10) != 0; i++) {
            if (LEVEL_ID(i) == self->level && LEVEL_CHAPTER(i) <= self->chapter && LEVEL_KIND(i) < 4) count++;
        }
        METHOD(self, 0x3d0);
        if (self->up_delay > count - 1) {
            self->up_delay = count - 1;
            return;
        }
        av1_fn_00287fe0(av1_g_00421130, 0, 1.0f, 0.0f);
        METHOD(self, 0x418);
    } else {
        s32 before = self->blink;

        self->blink = before + 1;
        if (self->blink > self->chapter) self->blink = 0;
        if (before != self->blink) {
            av1_fn_00287fe0(av1_g_00421130, 0, 1.0f, 0.0f);
            METHOD(self, 0x420);
        }
    }
}
