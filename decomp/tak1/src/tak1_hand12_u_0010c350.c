#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010cc10(void *self);
extern s32 av1_fn_0010b390(void *self, s32 token, s32 low, s32 high);
extern void *av1_fn_0028e020(const void *bank, s32 index);
extern s32 av1_fn_00385298(const void *a, const void *b);
extern void av1_fn_002cdd80(void *curve, const void *name);
extern s32 av1_g_0045ec88[]; /* the loaded animation banks */
extern s32 av1_gp_00420b00;  /* how many there are */

/* Plays a list of timed events on an actor. */
typedef struct {
    u8 pad_000[0x3c];
    s32 first_wave, second_wave;
    u8 pad_044[0xc];
    ps2_u128 position;
    ps2_u128 rotation;
    ps2_u128 scale;
    u8 pad_080[0x60];
    f32 next_time;
    s32 flags;
    u8 pad_0e8[0x6c];
    s32 option;
    u8 pad_158[4];
    char effect_name[0x64];
    s32 event;
    s32 tracks;
    s32 track_limit;
    s32 track_count;
} Animator;

typedef struct {
    s32 channel;
    u8 curve[0x38];
} Track;

/* A loaded bank starts with its number of animations; it can sit at an odd address. */
typedef struct {
    u16 count;
} __attribute__((packed)) Bank;

/* Puts the named animation on the track of the channel, adding a track when there is room for one. */
s32 func_0010C350(Animator *self) {
    s32 channel = av1_fn_0010cc10(self);
    void *name;
    s32 track;
    s32 i, j;
    if (channel == 0) return 0;
    if (!av1_fn_0010b390(self, 23, -1, -1)) return 0;
    name = 0;
    for (i = 0; i < av1_gp_00420b00; i++) {
        const Bank *bank = (const Bank *)PS2_PTR(av1_g_0045ec88[i]);
        for (j = 0; j < bank->count; j++) {
            name = av1_fn_0028e020(bank, j);
            if (av1_fn_00385298(self->effect_name, name) == 0) break;
            name = 0;
        }
        if (j < bank->count) break;
    }
    if (name == 0) return 0;
    track = 0x7fffffff;
    for (i = 0; i < self->track_count; i++) {
        if (channel == ((const Track *)PS2_PTR(self->tracks))[i].channel) {
            track = i;
            break;
        }
    }
    if (track < self->track_count) {
        av1_fn_002cdd80(((Track *)PS2_PTR(self->tracks))[track].curve, name);
    } else if (self->track_count < self->track_limit) {
        av1_fn_002cdd80(((Track *)PS2_PTR(self->tracks))[self->track_count].curve, name);
        ((Track *)PS2_PTR(self->tracks))[self->track_count].channel = channel;
        self->track_count++;
    } else {
        return 0;
    }
    return 1;
}
