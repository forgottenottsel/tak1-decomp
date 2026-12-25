#include "ps2_types.h"

extern void func_0028e0b0(void);
extern s32 g_00444360;
extern u8 g_00429a40[];
extern u8 *func_0028d5c0(s32 a0, u8 *a1, s32 a2, s32 a3);
extern u8 *func_0028e020(u8 *a0, u32 a1);

struct hdr_0028e120 {
    u16 count;
} __attribute__((packed));

struct word_0028e120 {
    u32 val;
} __attribute__((packed));

void func_0028e120(struct word_0028e120 *a0, s32 a1) {
    struct word_0028e120 *dst = a0;
    u8 *obj = func_0028d5c0(0x60, g_00429a40, g_00444360, 0);
    if (obj != 0) {
        u32 i;
        for (i = 0; i < ((struct hdr_0028e120 *)obj)->count; i++) {
            struct word_0028e120 *item = (struct word_0028e120 *)func_0028e020(obj, i);
            if (a1 != 0) {
                *dst++ = *item;
            } else {
                *item = *a0++;
            }
        }
    }
    func_0028e0b0();
}
