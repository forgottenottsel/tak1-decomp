#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Kinds of things in the world: the wanted bits, the bits to look at and, for four of them, bits that must be clear. */
extern u32 av1_g_0042c820[3];
extern u32 av1_g_0042c830[3];
extern u32 av1_g_0042c850[3];
extern u32 av1_g_0042c860[2];
extern u32 av1_g_0042c890[2];
extern u32 av1_g_0042c8a0[2];
extern u32 av1_g_0042c910[2];
extern u32 av1_g_0042c940[2];
extern u32 av1_g_0042c970[3];
extern u32 av1_g_0042c980[2];
extern u32 av1_g_0042c990[2];

typedef struct {
    u32 kind;
} Thing;

/* The kinds themselves. */
static __inline__ const u32 *kind_820(void) { return av1_g_0042c820; }
static __inline__ const u32 *kind_830(void) { return av1_g_0042c830; }
static __inline__ const u32 *kind_850(void) { return av1_g_0042c850; }
static __inline__ const u32 *kind_860(void) { return av1_g_0042c860; }
static __inline__ const u32 *kind_890(void) { return av1_g_0042c890; }
static __inline__ const u32 *kind_8a0(void) { return av1_g_0042c8a0; }
static __inline__ const u32 *kind_910(void) { return av1_g_0042c910; }
static __inline__ const u32 *kind_940(void) { return av1_g_0042c940; }
static __inline__ const u32 *kind_970(void) { return av1_g_0042c970; }
static __inline__ const u32 *kind_980(void) { return av1_g_0042c980; }
static __inline__ const u32 *kind_990(void) { return av1_g_0042c990; }

static __inline__ s32 matches(u32 kind, const u32 *wanted) { return (kind & wanted[1]) == wanted[0]; }

/* A yes or no answer. */
typedef struct {
    s8 yes;
} Answer;

static __inline__ Answer is_kind(u32 kind, const u32 *wanted) {
    Answer answer;
    answer.yes = matches(kind, wanted) && !(kind & wanted[2]);
    return answer;
}

/* How a thing is saved: 0 to 3 by its kind, 4 for anything else. */
s32 func_00143740(void *self, const Thing *thing) {
    u32 kind = thing->kind;
    (void)self;
    if (matches(kind, kind_980())) return 0;
    if (matches(kind, kind_860())) return 1;
    if (matches(kind, kind_890())) return 2;
    if (is_kind(kind, kind_820()).yes ||
        is_kind(kind, kind_830()).yes ||
        matches(kind, kind_910()) ||
        is_kind(kind, kind_850()).yes ||
        is_kind(kind, kind_970()).yes ||
        matches(kind, kind_8a0()) ||
        matches(kind, kind_990()) ||
        matches(kind, kind_940())) return 3;
    return 4;
}
