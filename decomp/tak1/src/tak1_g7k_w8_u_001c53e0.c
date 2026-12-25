#include "ps2_types.h"

extern s32 func_001c4338(void *o, s32 i, s32 mask);
extern s32 func_001c53c0(void *a0);
extern void func_001c43d8(void *a0, s32 a1);
extern void func_001c44f0(void *a0, s32 a1, s32 a2, s32 a3);

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct {
    s32 f00;           /* 0x00 */
    s32 f04;           /* 0x04 */
    s32 f08;           /* 0x08 */
    s32 f0c;           /* 0x0c */
    u8 pad_10[0xc];
    Vec3 a[42];        /* 0x1c..0x213 */
    u8 pad_214[0xc];
    Vec3 b[5];         /* 0x220..0x25b */
    u8 pad_25c[0xc];
    Vec3 c[13];        /* 0x268..0x303 */
    s32 f304;          /* 0x304 */
    s32 f308;          /* 0x308 */
    s32 f30c;          /* 0x30c */
    s32 f310;          /* 0x310 */
    u8 f314;           /* 0x314 */
} SaveBuf;

#define W(p, off) (*((s32 *)((u8 *)(p) + (off))))
#define B(p, off) (*((u8 *)((u8 *)(p) + (off))))

void func_001C53E0(void *a0, SaveBuf *sb, s32 save) {
    u8 *p = (u8 *)a0;
    s32 i;

    if (save) {
        s32 idx = W(p, 0x318);
        s32 flag = 0;
        if (idx != 0 && __extension__ ({ u64 _f = *(u32 *)(*(u8 **)(p + 0x30c) + idx * 0xd0); (_f >> 1) & 1; })) {
            flag = 1;
            func_001c43d8(a0, 0);
        }
        for (i = 0; i < 42; i++) {
            sb->a[i] = ((Vec3 *)(p + 0x24))[i];
        }
        for (i = 0; i < 5; i++) {
            sb->b[i] = ((Vec3 *)(p + 0x228))[i];
        }
        for (i = 0; i < 13; i++) {
            sb->c[i] = ((Vec3 *)(p + 0x270))[i];
        }
        sb->f00 = W(p, 0x318);
        sb->f04 = W(p, 0x320);
        sb->f08 = W(p, 0x328);
        sb->f0c = W(p, 0x32c);
        sb->f304 = W(p, 0x31c);
        sb->f308 = W(p, 0x324);
        sb->f30c = W(p, 0x330);
        sb->f310 = W(p, 0x334);
        sb->f314 = B(p, 0x348);
        if (flag) {
            func_001c4338(a0, idx, 0);
        }
    } else {
        s32 id;
        for (i = 0; i < 42; i++) {
            ((Vec3 *)(p + 0x24))[i] = sb->a[i];
        }
        for (i = 0; i < 5; i++) {
            ((Vec3 *)(p + 0x228))[i] = sb->b[i];
        }
        for (i = 0; i < 13; i++) {
            ((Vec3 *)(p + 0x270))[i] = sb->c[i];
        }
        id = sb->f04;
        W(p, 0x320) = id;
        W(p, 0x328) = sb->f08;
        W(p, 0x32c) = sb->f0c;
        W(p, 0x324) = sb->f308;
        W(p, 0x318) = 0;
        if (id == 0x14 || id == 0x18 || id == 0x1a || id == 0x1f ||
            id == 0x20 || id == 0x21 || id == 0x22 || id == 0x23 || id == 0x25) {
            s32 cur = W(p, 0x320);
            W(p, 0x320) = 0;
            func_001c44f0(a0, cur, 0, 1);
        }
    }
    func_001c53c0(a0);
}
