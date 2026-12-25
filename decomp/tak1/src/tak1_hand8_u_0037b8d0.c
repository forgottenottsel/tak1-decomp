#include "ps2_types.h"

extern u32 av1_g_0045f720[]; /* texture address for each texture slot */
extern s32 av1_fn_0037bcb0(s32 a0, void *slots, s32 slot, s32 position);

/* Tag written over the first word after each packet. */
#define PACKET_END 0x17000000

/* Replaces texture slot numbers with addresses in every packet of a chain that starts at base + offset. */
void func_0037B8D0(s32 ctx, u32 *packet, u32 offset, s32 split) {
    u32 *addresses = av1_g_0045f720;
    u32 *head = packet;
    u32 i;

    while (offset != 0) {
        u32 *p;
        u32 tag;
        u32 heads;
        u32 count;

        head += offset / 4;
        tag = head[3];
        p = head;
        offset = tag & 0xffff;
        count = tag >> 24;
        heads = (tag >> 16) & 0xff;
        for (i = 0; i < heads; i++) {
            *p = addresses[*(u8 *)p];
            p += 4;
        }
        p++;
        if (split) {
            for (i = 0; i < count; i++) {
                s32 slot = *(u8 *)&p[3];
                if (i == 0) {
                    slot = av1_fn_0037bcb0(ctx, addresses, slot, 0);
                } else if (i == count - 1) {
                    slot = av1_fn_0037bcb0(ctx, addresses, slot, 1);
                } else {
                    slot = av1_fn_0037bcb0(ctx, addresses, slot, 2);
                }
                p[3] = (p[3] & 0xffffff00U) | slot;
                p += 8;
            }
        } else {
            for (i = 0; i < count; i++) {
                p[3] = addresses[*(u8 *)&p[3]];
                p += 4;
            }
            p += count * 4;
        }
        *p = PACKET_END;
    }
}
