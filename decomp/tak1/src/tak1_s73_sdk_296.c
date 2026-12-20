#include "ps2_types.h"

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

void av1_s73as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73as_ptr_read(const void *base, s32 off);

static inline s16 av1_s73as_rd_s16_296(const void *b, s32 o) {
    s16 v = 0;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline u64 av1_s73as_rd_u64_296(const void *b, s32 o) {
    u64 v = 0ULL;
    if (b != NULL) { memcpy(&v, (const u8 *)b + o, sizeof(v)); }
    return v;
}
static inline void av1_s73as_wr_s32_296(void *b, s32 o, s32 v) {
    if (b != NULL) { memcpy((u8 *)b + o, &v, sizeof(v)); }
}
#endif

/* Tak 1 (SLUS-20519) Sprint 7.3 SDK Unit (ee-gcc-2.96):
 * ee-gcc-2.96 -O2 -G8 -fno-common -mips3 -mcpu=r5900 -mabi=eabi -ffunction-sections
 */

extern void *av1_s73as_003ea4dc;
extern s32 av1_s73as_003ea840;
extern s32 av1_s73as_003ea844;
extern s32 av1_s73as_003eb56c;
extern s32 av1_s73as_003eace0;

extern void av1_s73as_00381ae0(void);
extern char *av1_s73as_0038102c(const char *s, s32 c);
extern void *av1_s73as_003840c8(void *reent, u32 a1, s32 a2);
extern void *av1_s73as_00385030(void *reent, void *a1, u32 a2, s32 a3);
extern void *av1_s73as_00214640(void *p);
extern void av1_s73as_00385f38(void *reent, void *p);
extern void *av1_s73as_003857f0(void *reent, u32 sz);
extern void *av1_s73as_003863a0(void *reent, void *p, u32 sz);
extern void *av1_s73as_00389fc0(void *a0, s32 a1);
extern s32 av1_s73as_0038b350(void);
extern void av1_s73as_0038b480(s32 sid);
extern void av1_s73as_0038b4a0(s32 sid);
extern s32 av1_s73as_0038bb20(s32 a0);
extern s32 av1_s73as_0038bb28(s32 a0, void *a1, u32 a2);
extern s32 av1_s73as_0038baa8(s32 a0, void *a1, u32 a2);
extern s32 av1_s73as_0038bbe0(s32 a0, void *a1);
extern s32 av1_s73as_0038bb30(const char *p);
extern s32 av1_s73as_0038ba28(s32 a0, s32 a1, s32 a2);

/* Forward declarations for mutual calls inside this unit */
void *av1_s73as_00384fd8(u32 a0, s32 a1);
void *av1_s73as_00385008(u32 a0, s32 a1);
void av1_s73as_00383618(void *unused);
void av1_s73as_00383678(void *unused);
s32 av1_s73as_00389bf0(s32 *perr, s32 fd);

/* 0x00375e88 (28 B): read top `bits` bits of 64-bit word */
s32 av1_s73as_00375e88(const u64 *p, s32 bits)
{
#if !defined(__mips__)
    u64 v;
    s32 sh;
    if (p == NULL) {
        return 0;
    }
    v = av1_s73as_rd_u64_296(p, 0);
    sh = 64 - bits;
    if (sh < 0 || sh >= 64) {
        return 0;
    }
    return (s32)(u32)(v >> sh);
#else
    return (s32)(*p >> (64 - bits));
#endif
}

/* 0x00382048 (28 B): wrapper calling global cleanup */
void av1_s73as_00382048(void)
{
    av1_s73as_00381ae0();
}

/* 0x00384fd8 (44 B): _malloc_r(reent, sz) */
void *av1_s73as_00384fd8(u32 sz, s32 flag)
{
    return av1_s73as_003840c8(av1_s73as_003ea4dc, sz, flag);
}

/* 0x00385008 (36 B): _malloc_r + align/hook wrapper */
void *av1_s73as_00385008(u32 sz, s32 flag)
{
    return av1_s73as_00214640(av1_s73as_00384fd8(sz, flag));
}

/* 0x00383178 (28 B): alloc wrapper flag 0 */
void *av1_s73as_00383178(u32 sz)
{
    return av1_s73as_00384fd8(sz, 0);
}

/* 0x00383198 (28 B): alloc wrapper flag 0 + post-hook */
void *av1_s73as_00383198(u32 sz)
{
    return av1_s73as_00385008(sz, 0);
}

/* 0x00385278 (28 B): strchr wrapper */
char *av1_s73as_00385278(const char *s, s32 c)
{
    return av1_s73as_0038102c(s, c);
}

/* 0x00389bf0 (88 B): _close_r syscall */
s32 av1_s73as_00389bf0(s32 *perr, s32 fd)
{
    s32 r;
    av1_s73as_003eace0 = 0;
    r = av1_s73as_0038bb20(fd);
    if (r == -1 && av1_s73as_003eace0 != 0) {
#if !defined(__mips__)
        av1_s73as_wr_s32_296(perr, 0, av1_s73as_003eace0);
#else
        *perr = av1_s73as_003eace0;
#endif
    }
    return r;
}

/* 0x00382440 (32 B): close file stream fd */
s32 av1_s73as_00382440(u8 *fp)
{
#if !defined(__mips__)
    if (fp == NULL) {
        return -1;
    }
    return av1_s73as_00389bf0((s32 *)av1_s73as_ptr_read(fp, 0x54),
                              (s32)av1_s73as_rd_s16_296(fp, 0x0e));
#else
    return av1_s73as_00389bf0(*(s32 **)(fp + 0x54), (s32)*(s16 *)(fp + 0x0e));
#endif
}

/* 0x00385240 (52 B): _realloc_r(reent, ptr, sz) */
void *av1_s73as_00385240(void *p, u32 sz, s32 flag)
{
    return av1_s73as_00385030(av1_s73as_003ea4dc, p, sz, flag);
}

/* 0x0038a428 (56 B): register callback node */
void av1_s73as_0038a428(void *a0, void *val)
{
#if !defined(__mips__)
    u8 *node = (u8 *)av1_s73as_00389fc0(a0, 1);
    if (node != NULL) {
        av1_s73as_ptr32_write(node, 0x14, val);
        av1_s73as_wr_s32_296(node, 0x10, 1);
    }
#else
    u8 *node = (u8 *)av1_s73as_00389fc0(a0, 1);
    *(void **)(node + 0x14) = val;
    *(s32 *)(node + 0x10) = 1;
#endif
}

/* 0x00383618 (96 B): __malloc_lock */
void av1_s73as_00383618(void *unused)
{
    s32 tid = av1_s73as_0038b350();
    (void)unused;
    if (av1_s73as_003ea840 != tid) {
        av1_s73as_0038b4a0(av1_s73as_003eb56c);
        av1_s73as_003ea840 = tid;
    }
    av1_s73as_003ea844++;
}

/* 0x00383678 (64 B): __malloc_unlock */
void av1_s73as_00383678(void *unused)
{
    (void)unused;
    if (--av1_s73as_003ea844 == 0) {
        av1_s73as_003ea840 = -1;
        av1_s73as_0038b480(av1_s73as_003eb56c);
    }
}

/* 0x00383290 (72 B): thread-safe free */
void av1_s73as_00383290(void *p)
{
    av1_s73as_00383618(av1_s73as_003ea4dc);
    av1_s73as_00385f38(av1_s73as_003ea4dc, p);
    av1_s73as_00383678(av1_s73as_003ea4dc);
}

/* 0x00383240 (80 B): thread-safe malloc */
void *av1_s73as_00383240(u32 sz)
{
    void *p;
    av1_s73as_00383618(av1_s73as_003ea4dc);
    p = av1_s73as_003857f0(av1_s73as_003ea4dc, sz);
    av1_s73as_00383678(av1_s73as_003ea4dc);
    return p;
}

/* 0x003831e0 (96 B): thread-safe realloc */
void *av1_s73as_003831e0(void *ptr, u32 sz)
{
    void *p;
    av1_s73as_00383618(av1_s73as_003ea4dc);
    p = av1_s73as_003863a0(av1_s73as_003ea4dc, ptr, sz);
    av1_s73as_00383678(av1_s73as_003ea4dc);
    return p;
}

/* 0x00389c48 (92 B): _fstat_r syscall */
s32 av1_s73as_00389c48(s32 *perr, s32 fd, void *st)
{
    s32 r;
    av1_s73as_003eace0 = 0;
    r = av1_s73as_0038bbe0(fd, st);
    if (r == -1 && av1_s73as_003eace0 != 0) {
#if !defined(__mips__)
        av1_s73as_wr_s32_296(perr, 0, av1_s73as_003eace0);
#else
        *perr = av1_s73as_003eace0;
#endif
    }
    return r;
}

/* 0x00389d68 (92 B): _stat_r syscall */
s32 av1_s73as_00389d68(s32 *perr, const char *path)
{
    s32 r;
    av1_s73as_003eace0 = 0;
    r = av1_s73as_0038bb30(path);
    if (r == -1 && av1_s73as_003eace0 != 0) {
#if !defined(__mips__)
        av1_s73as_wr_s32_296(perr, 0, av1_s73as_003eace0);
#else
        *perr = av1_s73as_003eace0;
#endif
    }
    return r;
}

/* 0x00389ca8 (96 B): _read_r syscall */
s32 av1_s73as_00389ca8(s32 *perr, s32 fd, void *buf, u32 n)
{
    s32 r;
    av1_s73as_003eace0 = 0;
    r = av1_s73as_0038bb28(fd, buf, n);
    if (r == -1 && av1_s73as_003eace0 != 0) {
#if !defined(__mips__)
        av1_s73as_wr_s32_296(perr, 0, av1_s73as_003eace0);
#else
        *perr = av1_s73as_003eace0;
#endif
    }
    return r;
}

/* 0x00389d08 (96 B): _write_r syscall */
s32 av1_s73as_00389d08(s32 *perr, s32 fd, void *buf, u32 n)
{
    s32 r;
    av1_s73as_003eace0 = 0;
    r = av1_s73as_0038baa8(fd, buf, n);
    if (r == -1 && av1_s73as_003eace0 != 0) {
#if !defined(__mips__)
        av1_s73as_wr_s32_296(perr, 0, av1_s73as_003eace0);
#else
        *perr = av1_s73as_003eace0;
#endif
    }
    return r;
}

/* 0x00389dc8 (96 B): _open_r syscall */
s32 av1_s73as_00389dc8(s32 *perr, s32 a0, s32 a1, s32 a2)
{
    s32 r;
    av1_s73as_003eace0 = 0;
    r = av1_s73as_0038ba28(a0, a1, a2);
    if (r == -1 && av1_s73as_003eace0 != 0) {
#if !defined(__mips__)
        av1_s73as_wr_s32_296(perr, 0, av1_s73as_003eace0);
#else
        *perr = av1_s73as_003eace0;
#endif
    }
    return r;
}
