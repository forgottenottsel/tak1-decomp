#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Sound {
    char name[32];  /* 0x00 */
    s32 unknown20;
    u8 used;        /* 0x24 */
    u8 pad25[3];
};

enum { VOICES = 48, MOST_BLOCKS = 306, MOST_STREAMS = 300, NOW = 0 };
enum { VOICE_OFF, VOICE_ON, VOICE_FADING, VOICE_ENDED, VOICE_FREE };

struct Player {
    u8 pad000[0x5c];
    s32 blocks;           /* 0x05c */
    s32 most_blocks;      /* 0x060 */
    u8 pad064[0x4b0];
    s32 streams;          /* 0x514 */
    s32 most_streams;     /* 0x518 */
    Sound sounds[VOICES]; /* 0x51c */
    s32 sound_count;      /* 0xc9c */
    s32 most_sounds;      /* 0xca0 */
};

#if defined(__mips__)
#define IN_REG register
#else
#define IN_REG
#endif

extern "C" {
extern const char av1_g_0041a7a0[];
extern const char av1_g_0041a7c8[];
extern const char av1_g_0041a7f0[];
extern const char av1_g_0041a818[];
extern const char av1_g_0041a840[];
extern const char av1_gp_0042bcd0[8];
extern const char av1_gp_0042bcd8[8];
extern const char av1_gp_0042bce0[8];
extern const char av1_g_0041a858[];
extern const char av1_gp_0042bce8[8];
extern const char av1_gp_0042bcf0[8];
extern const char av1_gp_0042bcf8[8];
extern const char av1_gp_0042bd00[8];
extern const char av1_gp_0042bd08[8];
extern const char av1_gp_0042bd10[8];
extern const char av1_g_0041a4a8[];
extern const char av1_g_0041a898[];
extern const char av1_g_0041a8d0[];
extern void av1_fn_00357d80(s32 wait);           /* sends the waiting sound commands */
extern u32 av1_fn_00361d28(void);                /* free sound memory */
extern void av1_fn_00381fe8(const char *format, ...); /* prints */
extern u32 av1_fn_0035d9e8(s32 voice);           /* a voice's state */
extern s32 av1_fn_00359d30(const void *list);    /* how many streams there are */
extern s32 av1_fn_00359d90(const void *list, s32 number);
extern const char *av1_fn_0034c228(s32 stream);  /* its name */
}

/* Prints what the sound player holds: memory, voices and streams. */
extern "C" void func_003593B8(IN_REG Player *self) {
    s32 i;
    av1_fn_00357d80(NOW);
    av1_fn_00381fe8(av1_g_0041a7a0, av1_fn_00361d28());
    av1_fn_00381fe8(av1_g_0041a7c8, self->blocks, self->most_blocks, MOST_BLOCKS);
    av1_fn_00381fe8(av1_g_0041a7f0, self->streams, self->most_streams, MOST_STREAMS);
    av1_fn_00381fe8(av1_g_0041a818, self->sound_count, self->most_sounds, VOICES);
    av1_fn_00381fe8(av1_g_0041a840);
    for (i = 0; i < VOICES; i++) {
        if (self->sounds[i].used) {
            av1_fn_00381fe8(av1_gp_0042bcd0);
        } else {
            av1_fn_00381fe8(av1_gp_0042bcd8);
        }
    }
    av1_fn_00381fe8(av1_gp_0042bce0);
    av1_fn_00381fe8(av1_g_0041a858);
    for (i = 0; i < VOICES; i++) {
        u32 state = av1_fn_0035d9e8(i);
        switch (state) {
        case VOICE_OFF:
            av1_fn_00381fe8(av1_gp_0042bce8);
            break;
        case VOICE_ON:
            av1_fn_00381fe8(av1_gp_0042bcf0);
            break;
        case VOICE_FADING:
            av1_fn_00381fe8(av1_gp_0042bcf8);
            break;
        case VOICE_ENDED:
            av1_fn_00381fe8(av1_gp_0042bd00);
            break;
        case VOICE_FREE:
            av1_fn_00381fe8(av1_gp_0042bd08);
            break;
        default:
            av1_fn_00381fe8(av1_gp_0042bd10);
            break;
        }
    }
    av1_fn_00381fe8(av1_gp_0042bce0);
    for (i = 0; i < VOICES; i++) {
        s32 state = av1_fn_0035d9e8(i);
        if (state == VOICE_FREE && !self->sounds[i].used) av1_fn_00381fe8(av1_g_0041a4a8, i, self->sounds[i].name);
    }
    av1_fn_00381fe8(av1_g_0041a898, av1_fn_00359d30(self));
    for (s32 number = 0; number < av1_fn_00359d30(self); number++) {
        s32 stream = av1_fn_00359d90(self, number);
        av1_fn_00381fe8(av1_g_0041a8d0, number, av1_fn_0034c228(stream));
    }
}
