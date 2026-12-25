#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002c5ee0(void *random, s32 low, s32 high);
extern u8 av1_g_0042cdf0[8]; /* the game's random numbers */
extern u8 av1_g_00434c08[]; /* the dance moves, 200 at most */

typedef struct {
    s16 first;
    s16 second; /* pressed together with the first one, or 0 */
} Move;

static __inline__ s32 random_button(void) { return av1_fn_002c5ee0(av1_g_0042cdf0, 1, 4); }

/* How many moves pass before the next double one. */
static __inline__ s32 next_gap(s32 gap, s32 vary) {
    if (vary) return av1_fn_002c5ee0(av1_g_0042cdf0, gap - 1, gap + 1);
    return gap;
}

/* Makes up a random dance: every few moves press two buttons at once, more and more often. */
void func_001203B0(s32 gap, s32 shortest_gap, s32 doubles_per_gap, s32 repeats, s32 vary) {
    Move *move = (Move *)(void *)av1_g_00434c08;
    s32 doubles_left = doubles_per_gap;
    s32 last_first = -1;
    s32 last_second = -1;
    s32 until_double = next_gap(gap, vary);
    s32 i;
    for (i = 0; i < 199; i++) {
        s32 first;
        s32 second = 0;
        first = random_button();
        if (!repeats) {
            while (first == last_first) first = random_button();
        }
        last_first = first;
        until_double--;
        if (until_double == 0) {
            second = random_button();
        if (!repeats) {
            while (second == last_second) second = random_button();
        }
            last_second = second;
            doubles_left--;
            if (doubles_left == 0) {
                doubles_left = doubles_per_gap;
                gap--;
                if (gap < shortest_gap) gap = shortest_gap;
            }
            until_double = next_gap(gap, vary);
        }
        move->first = first;
        move->second = second;
        move++;
    }
    move->first = 0;
}
