#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_002126d0(f32 seconds);

typedef struct {
    u8 pad_00[0x38];
    s32 pending;         /* 0x38 */
} Source;

typedef struct {
    u8 pad_00[8];
    s8 depth;            /* 0x08 */
    u8 pad_09[0xb];
    s32 expired;         /* 0x14 */
    u8 pad_18[4];
    s32 source;          /* 0x1c: Source */
    u8 pad_20[0x10];
    s32 stack;           /* 0x30: u32[] */
} Channel;

typedef struct {
    u8 pad_00[0xf0];
    s32 channels[6];     /* 0xf0: Channel */
    struct {
        u16 delay;       /* tenths of a second */
        u8 pad[0x12];
    } timers[1];         /* 0x108 */
} Script;

static __inline__ u32 channel_pop(Channel *channel) {
    return ((const u32 *)PS2_PTR(channel->stack))[channel->depth--];
}

static __inline__ void set_expired(Channel *channel, f32 seconds, u32 start) {
    channel->expired = av1_fn_002126d0(seconds) >= start;
}

/* Script command: pops a timer and a start time, and tells whether that timer has run out. */
s32 func_002BD1C0(Script *self, s32 index, s32 *cursor) {
    Channel *channel = (Channel *)PS2_PTR(self->channels[index]);
    s32 timer;
    u32 start;
    if (channel != 0 && ((const Source *)PS2_PTR(channel->source))->pending != 0) {
        *cursor += 4;
    }
    timer = (s32)channel_pop(channel);
    start = channel_pop(channel);
    set_expired((Channel *)PS2_PTR(self->channels[index]), (f32)self->timers[timer].delay * 0.1f, start);
    return 0;
}
