#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* 0x354258: one step of the timers. */

typedef struct {
    s16 delta;
    s16 pad;
    s32 call;
} Method;

typedef struct {
    u8 pad_00[0x48];
    Method now;         /* 0x48 */
} ClockTable;

typedef struct {
    u8 pad_00[0x20];
    s32 vtable;         /* 0x20: ClockTable */
} Clock;

typedef struct {
    u8 pad_00[0x20];
    Method expire;      /* 0x20 */
    Method restart;     /* 0x28 */
} TimerTable;

typedef struct {
    u8 pad_00[0x4c];
    s32 next;           /* 0x4c: Timer */
    s32 vtable;         /* 0x50: TimerTable */
} Timer;

typedef struct {
    s32 clock;          /* 0x00: Clock */
    u8 pad_04[0x44];
    s32 first;          /* 0x48: Timer */
    u8 pad_4c[0x10];
    s32 most_active;    /* 0x5c */
} Timers;

extern s32 av1_fn_00353600(s32 timer);              /* is it running? */
extern u32 av1_fn_00353678(s32 timer);              /* when it is due */
extern void av1_fn_00353698(s32 timer, u32 now);
extern s32 av1_fn_003536e0(s32 timer);              /* can it be removed? */
extern u32 av1_fn_00353778(s32 timer);              /* when it expires, or 0 */
extern s32 av1_fn_00353a80(s32 timer);
extern s32 av1_fn_00353a90(s32 timer);
extern s32 av1_fn_00353fc8(s32 timers, s32 timer);
extern void av1_fn_00354110(s32 timers, s32 timer); /* removes it */

#define TIMER(address) ((const Timer *)PS2_PTR(address))

static __inline__ u32 clock_now(const Clock *clock) {
    const ClockTable *table = (const ClockTable *)PS2_PTR(clock->vtable);
    return PS2_CALLFN(u32, (s32), table->now.call)(PS2_ADDR(clock) + table->now.delta);
}
static __inline__ void timer_expire(s32 timer, u32 now) {
    const TimerTable *table = (const TimerTable *)PS2_PTR(TIMER(timer)->vtable);
    PS2_CALLFN(void, (s32, u32), table->expire.call)(timer + table->expire.delta, now);
}
static __inline__ s32 timer_restart(s32 timer, u32 now) {
    const TimerTable *table = (const TimerTable *)PS2_PTR(TIMER(timer)->vtable);
    return PS2_CALLFN(s32, (s32, u32), table->restart.call)(timer + table->restart.delta, now);
}

/* Expires what has run out, counts the running timers, then restarts the ones that are due. */
void func_00354258(Timers *self) {
    s32 active = 0;
    u32 now = clock_now((const Clock *)PS2_PTR(self->clock));
    s32 timer;
    s32 next;

    for (timer = self->first; timer != 0; timer = next) {
        next = TIMER(timer)->next;
        if (av1_fn_00353778(timer) != 0 && now >= av1_fn_00353778(timer)) timer_expire(timer, now);
        if (av1_fn_00353600(timer)) active++;
        if (av1_fn_003536e0(timer)) av1_fn_00354110(PS2_ADDR(self), timer);
    }
    if (self->most_active < active) self->most_active = active;
    for (timer = self->first; timer != 0; timer = TIMER(timer)->next) {
        if (av1_fn_00353a90(timer) && !av1_fn_00353a80(timer) && !av1_fn_00353600(timer) && now >= av1_fn_00353678(timer)) {
            if (av1_fn_00353fc8(PS2_ADDR(self), timer)) {
                timer_restart(timer, now);
            } else {
                av1_fn_00353698(timer, now);
            }
        }
    }
}
