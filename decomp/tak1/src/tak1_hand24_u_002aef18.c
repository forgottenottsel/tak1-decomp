#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 first[11];  /* 0x00 */
    s32 other[7];   /* 0x2c: not added up */
    s32 second[5];  /* 0x48 */
} Counters;

typedef struct {
    u8 pad000[0x914];
    Counters counters; /* 0x914 */
} View;

typedef struct {
    s32 frame;         /* 0x00 */
    s32 views[10];     /* 0x04: View * */
    Counters total;    /* 0x2c */
    s32 view_count;    /* 0x88 */
} FrameStats;

extern u8 av1_g_00441020[];
extern void *av1_fn_00380e38(void *to, s32 value, u32 size);

#define STATS ((FrameStats *)av1_g_00441020)
#define VIEW(address) ((const View *)PS2_PTR(address))

static __inline__ void stats_add(FrameStats *stats, const Counters *from) {
    stats->total.first[0] += from->first[0];
    stats->total.first[1] += from->first[1];
    stats->total.first[3] += from->first[3];
    stats->total.first[4] += from->first[4];
    stats->total.first[5] += from->first[5];
    stats->total.first[6] += from->first[6];
    stats->total.first[2] += from->first[2];
    stats->total.first[7] += from->first[7];
    stats->total.first[8] += from->first[8];
    stats->total.first[9] += from->first[9];
    stats->total.first[10] += from->first[10];
    stats->total.second[0] += from->second[0];
    stats->total.second[1] += from->second[1];
    stats->total.second[2] += from->second[2];
    stats->total.second[3] += from->second[3];
    stats->total.second[4] += from->second[4];
}

/* Ends a frame: counts it, then adds up the counters of all views. */
void func_002AEF18(void) {
    s32 i;

    STATS->frame++;
    if (STATS->view_count == 1) {
        STATS->total = VIEW(STATS->views[0])->counters;
    } else {
        av1_fn_00380e38(&STATS->total, 0, sizeof(Counters));
        if (STATS->view_count >= 2) {
            for (i = 0; i < STATS->view_count; i++) stats_add(STATS, &VIEW(STATS->views[i])->counters);
        }
    }
}
