/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 number;       /* of the last call */
    void *packets;    /* 0x04: for calls */
    s32 packet_count;
    s32 pad0c[2];
    void *answers;    /* 0x14: for answers */
    s32 answer_count;
    void *others;     /* 0x1c */
    s32 other_count;
    s32 next;         /* 0x24 */
} Rpc;

typedef struct {
    s32 command[3];
    s32 value; /* 0x0c */
} Start;

#define START 0x80000002U
#define ANSWER 0x80000008U
#define BIND 0x80000009U
#define CALL 0x8000000aU
#define READ 0x8000000cU
#define UNCACHED(at) PS2_PTR(PS2_ADDR(at) | 0x20000000)

extern s32 av1_g_003eb4b8[]; /* set once done */
extern u8 av1_g_0045c180[];  /* state of remote calls */
extern u8 av1_g_0045a980[];
extern u8 av1_g_0045b180[];
extern u8 av1_g_0045b980[];
#define RPC ((Rpc *)(void *)av1_g_0045c180)
extern s32 av1_fn_00390218(void); /* interrupts off */
extern s32 av1_fn_00390260(void); /* and on */
extern void av1_fn_0038d310(void);
extern void av1_fn_0038dcb0(void *packet, void *arg);
extern void av1_fn_0038de18(void *packet, void *arg);
extern void av1_fn_0038e008(void *packet, void *arg);
extern void av1_fn_0038dd68(void *packet, void *arg);
extern void av1_fn_0038d5c8(u32 command, void (*handler)(void *packet, void *arg), void *arg);
extern s32 av1_fn_0038b870(u32 which);          /* reads a register shared with the other processor */
extern s32 av1_fn_0038b860(u32 which, s32 value); /* writes it */
extern s32 av1_fn_0038d758(u32 command, void *packet, s32 size, void *from, s32 to, s32 n);
extern s32 av1_fn_0038d2e8(s32 i);

/* Prepares remote calls between the two processors. */
void func_0038D9B0(void) {
    Start *start;

    av1_fn_00390218();
    if (av1_g_003eb4b8[0]) {
        av1_fn_00390260();
        return;
    }
    av1_g_003eb4b8[0] = 1;
    av1_fn_00390260();
    av1_fn_0038d310();
    av1_fn_00390218();
    RPC->packets = UNCACHED(av1_g_0045a980);
    RPC->packet_count = 32;
    RPC->pad0c[0] = 0;
    RPC->pad0c[1] = 0;
    RPC->answers = UNCACHED(av1_g_0045b180);
    RPC->answer_count = 32;
    RPC->others = UNCACHED(av1_g_0045b980);
    RPC->other_count = 32;
    RPC->next = 0;
    RPC->number = 1;
    av1_fn_0038d5c8(ANSWER, av1_fn_0038dcb0, RPC);
    av1_fn_0038d5c8(BIND, av1_fn_0038de18, RPC);
    av1_fn_0038d5c8(CALL, av1_fn_0038e008, RPC);
    av1_fn_0038d5c8(READ, av1_fn_0038dd68, RPC);
    av1_fn_00390260();
    if (av1_fn_0038b870(START)) return;
    start = (Start *)(void *)(av1_g_0045a980 + 0x40);
    start->value = 1;
    av1_fn_0038d758(START, start, sizeof(Start), 0, 0, 0);
    while (av1_fn_0038d2e8(0) == 0) {
    }
    av1_fn_0038b860(START, 1);
}
