#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 call;
    s32 data;
} Handler;

/* A decoded picture. */
typedef struct {
    s32 blocks;   /* 0x00: address */
    s32 pad04[3];
    s32 rows;     /* 0x10: of blocks */
    s32 pad14[21];
} Frame;

typedef struct {
    s32 before; /* Frame * */
    s32 after; /* Frame * */
    s32 current; /* Frame * */
    s32 spare; /* Frame * */
} Pictures;

typedef struct {
    u8 pad000[0xc];
    Handler handler[7]; /* 0x00c: what to call for each kind of data */
    s32 samples;       /* 0x044 */
    s32 state48;         /* 0x048 */
    u8 pad04c[0x24];
    s32 state70;         /* 0x070 */
    s32 pad074;
    u64 state78;         /* 0x078 */
    s32 at;              /* 0x080 */
    s32 pad084;
    u64 kind;            /* 0x088 */
    s32 state90;         /* 0x090 */
    s32 last[3];         /* 0x094 */
    u8 pad0a0[0xc];
    s32 stateac;         /* 0x0ac */
    s32 two_fields;      /* 0x0b0 */
    s32 plane[6];        /* 0x0b4 */
    s32 width;           /* 0x0cc */
    s32 height;          /* 0x0d0 */
    s32 stated4[6];      /* 0x0d4 */
    s32 pad0ec;
    s64 time;            /* 0x0f0 */
    s32 statef8;         /* 0x0f8 */
    s32 memory[3];     /* 0x0fc */
    u32 pool[5]; /* 0x108: the memory that is left */
    u8 pad11c[0x9c];
    Pictures pictures[3]; /* 0x1b8: whole, upper fields, lower fields */
    Frame frame[3][3]; /* 0x1e8: the same */
    u8 pad590[0x28c];
    s32 scratch; /* 0x81c: address */
    u8 pad820[0x2c];
    s32 state84c;        /* 0x84c */
    s32 state850;        /* 0x850 */
    s32 state854;        /* 0x854 */
    s32 player;        /* 0x858 */
    u8 pad85c[0x864];
} Decoder;

typedef struct {
    s32 width;        /* 0x00 */
    s32 height;       /* 0x04 */
    s32 number;       /* 0x08: of the picture */
    s32 pad0c;
    s64 time[2];      /* 0x10 */
    u64 flags;        /* 0x20 */
    s64 last_time[2]; /* 0x28 */
    u64 last_flags;   /* 0x38 */
    s32 decoder; /* 0x40 */
} Player;

#define SAMPLES_SIZE 0x600
#define SCRATCH 0x70003600

extern void *av1_fn_00380e38(void *to, s32 value, u32 size); /* memset */
extern void av1_fn_00370208(void *decoder, const char *message);
extern const char av1_g_0041d790[];
extern void av1_fn_0036fad0(u32 *pool, u32 start, u32 size);
extern void av1_fn_0036fae8(u32 *pool);
extern void *av1_fn_0036fb08(void *decoder, u32 *pool, s32 size, u32 boundary); /* takes memory */
extern void av1_fn_00370a08(void *data);
extern void av1_fn_00370a18(void *data);
extern void av1_fn_003700a0(void *decoder);
extern void av1_fn_0036f950(void *player);
extern s32 av1_fn_0036f9a0(void *player);

/* Sets up a player in the memory it is given; returns the address of its part of the scratchpad, or 0 when the memory is too little. */
s32 func_0036F6D0(Player *player, u8 *memory, u32 size) {
    Decoder *decoder;
    u32 left;

    av1_fn_00380e38(memory, 0, size);
    decoder = (Decoder *)PS2_PTR(((u32)PS2_ADDR(memory) + 3) / 4 * 4);
    left = size - ((u32)PS2_ADDR(decoder) - (u32)PS2_ADDR(memory));
    if (left < sizeof(Decoder)) {
        av1_fn_00370208(decoder, av1_g_0041d790);
        return 0;
    }
    player->decoder = PS2_ADDR(decoder);
    av1_fn_0036fad0(decoder->pool, (u32)PS2_ADDR(decoder + 1), left - sizeof(Decoder));
    player->width = 0;
    player->height = 0;
    player->number = 0;
    player->time[0] = -1;
    player->time[1] = -1;
    player->flags = 0;
    player->last_time[0] = -1;
    player->last_time[1] = -1;
    player->last_flags = 0;
    decoder->plane[0] = 0;
    decoder->plane[1] = 0;
    decoder->plane[2] = 0;
    decoder->plane[3] = 0;
    decoder->plane[4] = 0;
    decoder->plane[5] = 0;
    decoder->width = 0;
    decoder->height = 0;
    decoder->stated4[0] = 0;
    decoder->stated4[1] = 0;
    decoder->stated4[2] = 0;
    decoder->stated4[3] = 0;
    decoder->stated4[4] = 0;
    decoder->stated4[5] = 0;
    decoder->time = -1;
    decoder->statef8 = 0;
    decoder->handler[0].call = 0;
    decoder->handler[1].call = 0;
    decoder->handler[2].call = PS2_ADDR(av1_fn_00370a08);
    decoder->handler[3].call = PS2_ADDR(av1_fn_00370a18);
    decoder->handler[4].call = 0;
    decoder->handler[5].call = 0;
    decoder->handler[6].call = 0;
    decoder->samples = PS2_ADDR(av1_fn_0036fb08(decoder, decoder->pool, SAMPLES_SIZE, 8));
    decoder->state48 = 0;
    decoder->memory[0] = 0;
    decoder->memory[1] = 0;
    decoder->memory[2] = 0;
    decoder->state70 = 0;
    decoder->state78 = 0;
    decoder->at = -1;
    decoder->kind = 0;
    decoder->state90 = 0;
    decoder->stateac = 0;
    decoder->last[0] = -1;
    decoder->last[1] = -1;
    decoder->last[2] = -1;
    decoder->two_fields = 1;
    decoder->player = PS2_ADDR(player);
    av1_fn_003700a0(decoder);
    av1_fn_0036f950(player);
    av1_fn_0036f9a0(player);
    decoder->pictures[0].before = PS2_ADDR(&decoder->frame[0][0]);
    decoder->pictures[0].after = PS2_ADDR(&decoder->frame[0][1]);
    decoder->pictures[0].spare = PS2_ADDR(&decoder->frame[0][2]);
    decoder->pictures[1].before = PS2_ADDR(&decoder->frame[1][0]);
    decoder->pictures[1].after = PS2_ADDR(&decoder->frame[1][1]);
    decoder->pictures[1].spare = PS2_ADDR(&decoder->frame[1][2]);
    decoder->pictures[2].before = PS2_ADDR(&decoder->frame[2][0]);
    decoder->pictures[2].after = PS2_ADDR(&decoder->frame[2][1]);
    decoder->pictures[2].spare = PS2_ADDR(&decoder->frame[2][2]);
    av1_fn_0036fae8(decoder->pool);
    decoder->state850 = -1;
    decoder->state854 = 0;
    decoder->state84c = 0;
    decoder->scratch = SCRATCH;
#if !defined(__mips__)
    return decoder->scratch; /* retail returns nothing in particular here, and this is what it leaves */
#endif
}
