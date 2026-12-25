#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
/* the clock stands still */
extern u8 av1_gp_00427e8c;
/* the time it stands at */
extern u32 av1_gp_00427e90;
/* the time */
extern u32 av1_gp_00427e98;
/* the cycle counter when it was last read */
extern u32 av1_gp_00427e9c;
/* the clock, as two words */
extern s32 av1_gp_00427f1c;
/* the whole clock as one number */
extern u64 av1_g_0042cb48[];
}

/* Cycles since the start: the low word, and how often the counter has wrapped. */
#define CLOCK ((u32 *)PS2_PTR(av1_gp_00427f1c))
enum { CYCLES_PER_TICK = 0x48000 };

/* Brings the clock up to date and returns the time in ticks. */
extern "C" u32 func_0021FF30(void) {
    if (av1_gp_00427e8c) return av1_gp_00427e90;
    u32 now = 0;
    PS2_EE_MFC0_COUNT(now);
    if (now < av1_gp_00427e9c) CLOCK[1] = CLOCK[1] + 1;
    av1_gp_00427e9c = now;
    CLOCK[0] = now;
    av1_gp_00427e98 = av1_g_0042cb48[0] / CYCLES_PER_TICK;
    return av1_gp_00427e98;
}
typedef struct {
    u8 pad000[0x1d0];
    u64 start;        /* 0x1d0 */
    s32 is_apart;     /* 0x1d8: runs next to the others */
    char name[0x40];  /* 0x1dc */
    u8 pad21c[0xc];
} Counter;

extern "C" {
extern u32 av1_fn_0021ff30(void);
/* the counters */
extern s32 av1_gp_00427ea0;
/* the counters are running */
extern u8 av1_g_0042cb68[];
/* how many counters have been started */
extern s32 av1_g_0042cb6c[];
/* their slots, the newest one last */
extern s32 av1_g_00436650[];
/* stops a counter for a while */
extern void av1_fn_00220bf8(s32 slot);
}

#define COUNTERS ((Counter *)PS2_PTR(av1_gp_00427ea0))
#define NO_SLOT 0xffffffffU

/* Starts a counter. The one that was running stops until this one ends, unless the new one runs on its own. */
extern "C" void func_00220980(u32 slot) {
    if (!av1_gp_00427ea0 || slot == NO_SLOT) return;
    if (!av1_g_0042cb68[0]) return;
    av1_fn_0021ff30();
    if (COUNTERS[slot].is_apart == 1) {
        COUNTERS[slot].start = av1_g_0042cb48[0];
        return;
    }
    if (av1_g_0042cb6c[0] > 0) {
        av1_fn_00220bf8(av1_g_00436650[av1_g_0042cb6c[0] - 1]);
    }
    av1_g_00436650[av1_g_0042cb6c[0]++] = slot;
    COUNTERS[slot].start = av1_g_0042cb48[0];
}
