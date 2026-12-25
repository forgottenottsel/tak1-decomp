/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* One block for the copier between the two processors. */
typedef struct {
    s32 from; /* addresses */
    s32 to;
    s32 size;
    s32 flags;
} Transfer;

/* Start of every command packet. */
typedef struct {
    u32 size : 8; /* of the packet */
    u32 data_size : 24;
    s32 data; /* address of the data at the receiver */
    u32 command;
} Header;

#define IN_INTERRUPT 1
#define WRITE_BACK 4
#define INTERRUPT_AT_END 0x44

extern s32 av1_g_0045a7e0[]; /* address of the packet buffer of the other processor */
extern void av1_fn_0038d900(void *at, s32 size); /* writes the data cache back */
extern s32 av1_fn_0038b820(void *list, s32 n);
extern s32 av1_fn_0038b830(void *list, s32 n); /* the same from an interrupt */

/* Sends a command, and data before it, to the other processor; returns 0 when it cannot. */
s32 func_0038D620(u32 command, s32 mode, void *packet, s32 size, void *from, s32 to, s32 n) {
    Transfer list[2];
    Header *header = (Header *)packet;
    s32 count;

    if ((u32)(size - 16) > 96) return 0;
    count = 0;
    if (n > 0) {
        header->data_size = (u32)n;
        list[count].from = PS2_ADDR(from);
        list[count].to = to;
        header->data = to;
        list[count].size = n;
        list[count].flags = 0;
        count++;
        if (mode & WRITE_BACK) av1_fn_0038d900(from, n);
    } else {
        header->data_size = 0;
        header->data = 0;
    }
    list[count].from = PS2_ADDR(packet);
    list[count].to = av1_g_0045a7e0[0];
    list[count].size = size;
    header->size = (u32)size;
    header->command = command;
    list[count].flags = INTERRUPT_AT_END;
    count++;
    av1_fn_0038d900(packet, size);
    if (mode & IN_INTERRUPT) return av1_fn_0038b830(list, count);
    return av1_fn_0038b820(list, count);
}
