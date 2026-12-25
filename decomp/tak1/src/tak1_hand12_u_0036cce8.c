#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* One controller. */
typedef struct {
    s32 pad00;
    s32 command;   /* 0x04 */
    s32 other;       /* 0x08: address of its two buffers on the other processor */
    s32 transfer;    /* 0x0c: number of the last transfer */
    s32 pad10[3];
} Pad;

typedef struct {
    s32 count;
    s32 pad04[7];
} Command;

/* One block for the copier between the two processors. */
typedef struct {
    s32 from; /* addresses */
    s32 to;
    s32 size;
    s32 flags;
} Transfer;

#define SLOTS 4
extern s32 av1_g_003e96e4[]; /* whether to print messages */
extern void av1_fn_00381fe8(const char *fmt, ...); /* printf */
typedef struct {
    Pad pad[2][SLOTS];
} Pads;
#define PADS ((Pads *)(void *)av1_g_00456b90)
extern u8 av1_g_00456b90[];
extern const char av1_g_0041d568[];
extern s32 av1_fn_0038b800(s32 transfer); /* negative once it is over */
extern void av1_fn_0038bca0(void *from, void *end); /* writes the data cache back */
extern s32 av1_fn_0038b820(void *list, s32 n);

/* Sends the command of a controller to the other processor; returns whether it could. */
s32 func_0036CCE8(s32 port, s32 slot) {
    Transfer list[16];
    Command *command = (Command *)PS2_PTR(PADS->pad[port][slot].command);
    s32 count;
    s32 to;
    s32 transfer;

    if (PADS->pad[port][slot].transfer != 0 && av1_fn_0038b800(PADS->pad[port][slot].transfer) >= 0) {
        if (av1_g_003e96e4[0]) av1_fn_00381fe8(av1_g_0041d568);
        return 0;
    }
    count = command->count + 1;
    to = PADS->pad[port][slot].other + (count & 1) * (s32)sizeof(Command);
    command->count = count;
    av1_fn_0038bca0(command, command + 1);
    list[0].to = to;
    list[0].from = PS2_ADDR(command);
    list[0].size = sizeof(Command);
    list[0].flags = 0;
    transfer = av1_fn_0038b820(list, 1);
    if (transfer == 0) {
        if (av1_g_003e96e4[0]) av1_fn_00381fe8(av1_g_0041d568);
        return 0;
    }
    PADS->pad[port][slot].transfer = transfer;
    return 1;
}
