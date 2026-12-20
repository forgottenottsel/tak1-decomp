#include "ps2_types.h"
#if !defined(__mips__)
#include <stddef.h>
#include <stdint.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 6 Newlib / Libc / Libgcc Functions (0x0037c000..0x00394000).
 * Compiled with ee-gcc 2.9-ee-991111-01 (-O2 -G8 -fno-common -mips3 -mcpu=r5900 -mabi=eabi -ffunction-sections).
 */

typedef struct Av1S6SdkReent {
    u8 pad0[0x58];
    u32 rand_next;
} Av1S6SdkReent;

typedef struct Av1S6SdkReentPtrWrap {
    Av1S6SdkReent *ptr;
    u8 pad[12];
} Av1S6SdkReentPtrWrap;

extern Av1S6SdkReentPtrWrap av1_s6sdk_003ea4dc;
extern void av1_s6sdk_003822f0(void);
extern void av1_s6sdk_00382358(void);
extern void av1_s6sdk_003823d8(void);
extern void av1_s6sdk_00382440(void);

/* 0x00381bf0 (88 B): newlib FILE / __sf_fake init */
typedef void (*Av1S6SdkVoidFn)(void);

typedef struct Av1Sdk381BF0Obj {
    u32 f00;
    u32 f04;
    u32 f08;
    s16 f0c;
    s16 f0e;
    u32 f10;
    u32 f14;
    u32 f18;
    void *f1c;
    Av1S6SdkVoidFn f20;
    Av1S6SdkVoidFn f24;
    Av1S6SdkVoidFn f28;
    Av1S6SdkVoidFn f2c;
    u32 pad30[9];
    u32 f54;
} Av1Sdk381BF0Obj;


/* 0x00380be0 (12 B): _impure_ptr getter */
Av1S6SdkReent *av1_libc_00380be0(void) {
    return av1_s6sdk_003ea4dc.ptr;
}

/* 0x00384098 (48 B): rand() — matches av1_cal_00384098_a1 ABI */
s32 av1_cal_00384098_a1(void *a0) {
    Av1S6SdkReent *r = av1_s6sdk_003ea4dc.ptr;
    u32 next;
    (void)a0;
#if !defined(__mips__)
    if (r == NULL) {
        return 0;
    }
#endif
    next = r->rand_next * 1103515245U + 12345U;
    r->rand_next = next;
    return (s32)(next & 0x7fffffffU);
}

/* 0x0038a2e0 (132 B): count leading zeros (clzsi2) */
s32 av1_libc_0038a2e0(u32 x) {
    s32 n = 0;
    if ((x & 0xffff0000U) == 0U) { n = 16; x <<= 16; }
    if ((x & 0xff000000U) == 0U) { n += 8; x <<= 8; }
    if ((x & 0xf0000000U) == 0U) { n += 4; x <<= 4; }
    if ((x & 0xc0000000U) == 0U) { n += 2; x <<= 2; }
    if ((s32)x >= 0) {
        n += 1;
        if ((x & 0x40000000U) == 0U) {
            return 32;
        }
    }
    return n;
}

#if defined(__mips__)
/* 0x00380bf0 (148 B) */
__asm__(
    ".section .text.av1_libc_memcmp_00380bf0,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_libc_memcmp_00380bf0\n"
    ".ent av1_libc_memcmp_00380bf0\n"
    "av1_libc_memcmp_00380bf0:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  sltiu $2, $6, 16\n"
    "  bne $2, $0, 2f\n"
    "  or $2, $4, $5\n"
    "  andi $2, $2, 0xf\n"
    "  bne $2, $0, 2f\n"
    "  nop\n"
    "1:\n"
    "  lq $3, 0($4)\n"
    "  sltiu $7, $6, 32\n"
    "  lq $2, 0($5)\n"
    "  addiu $4, $4, 16\n"
    "  pxor $8, $2, $3\n"
    "  addiu $2, $5, 16\n"
    "  pcpyud $10, $8, $7\n"
    "  or $9, $10, $8\n"
    "  movz $5, $2, $9\n"
    "  bnel $9, $0, 2f\n"
    "  addiu $4, $4, -16\n"
    "  beq $7, $0, 1b\n"
    "  addiu $6, $6, -16\n"
    "2:\n"
    "  lui $2, 0xffff\n"
    "  addiu $6, $6, -1\n"
    "  ori $2, $2, 0xffff\n"
    "  beq $6, $2, 5f\n"
    "  nop\n"
    "  lui $7, 0xffff\n"
    "  ori $7, $7, 0xffff\n"
    "3:\n"
    "  lbu $3, 0($4)\n"
    "  lbu $2, 0($5)\n"
    "  beq $3, $2, 4f\n"
    "  addiu $4, $4, 1\n"
    "  jr $31\n"
    "  subu $2, $3, $2\n"
    "4:\n"
    "  addiu $6, $6, -1\n"
    "  bne $6, $7, 3b\n"
    "  addiu $5, $5, 1\n"
    "5:\n"
    "  jr $31\n"
    "  daddu $2, $0, $0\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_libc_memcmp_00380bf0\n"
);

/* 0x00380c84 (176 B) */
__asm__(
    ".section .text.av1_libc_memcpy_00380c84,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_libc_memcpy_00380c84\n"
    ".ent av1_libc_memcpy_00380c84\n"
    "av1_libc_memcpy_00380c84:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  daddu $8, $4, $0\n"
    "  sltiu $2, $6, 32\n"
    "  bne $2, $0, 3f\n"
    "  daddu $3, $8, $0\n"
    "  or $2, $5, $8\n"
    "  andi $2, $2, 0xf\n"
    "  bnel $2, $0, 4f\n"
    "  addiu $6, $6, -1\n"
    "  daddu $7, $8, $0\n"
    "1:\n"
    "  lq $3, 0($5)\n"
    "  addiu $6, $6, -32\n"
    "  addiu $5, $5, 16\n"
    "  sltiu $4, $6, 32\n"
    "  sq $3, 0($7)\n"
    "  addiu $7, $7, 16\n"
    "  lq $2, 0($5)\n"
    "  addiu $5, $5, 16\n"
    "  sq $2, 0($7)\n"
    "  beq $4, $0, 1b\n"
    "  addiu $7, $7, 16\n"
    "  sltiu $2, $6, 8\n"
    "  bne $2, $0, 3f\n"
    "  daddu $3, $7, $0\n"
    "2:\n"
    "  ld $3, 0($5)\n"
    "  addiu $6, $6, -8\n"
    "  addiu $5, $5, 8\n"
    "  sltiu $2, $6, 8\n"
    "  sd $3, 0($7)\n"
    "  beq $2, $0, 2b\n"
    "  addiu $7, $7, 8\n"
    "  daddu $3, $7, $0\n"
    "3:\n"
    "  addiu $6, $6, -1\n"
    "4:\n"
    "  addiu $2, $0, -1\n"
    "  beq $6, $2, 6f\n"
    "  daddu $4, $2, $0\n"
    "5:\n"
    "  lbu $2, 0($5)\n"
    "  addiu $6, $6, -1\n"
    "  addiu $5, $5, 1\n"
    "  sb $2, 0($3)\n"
    "  nop\n"
    "  bne $6, $4, 5b\n"
    "  addiu $3, $3, 1\n"
    "6:\n"
    "  jr $31\n"
    "  daddu $2, $8, $0\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_libc_memcpy_00380c84\n"
);

/* 0x00380d34 (260 B) */
__asm__(
    ".section .text.av1_libc_memmove_00380d34,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_libc_memmove_00380d34\n"
    ".ent av1_libc_memmove_00380d34\n"
    "av1_libc_memmove_00380d34:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  daddu $8, $4, $0\n"
    "  sltu $2, $5, $8\n"
    "  beq $2, $0, 2f\n"
    "  daddu $3, $8, $0\n"
    "  addu $7, $5, $6\n"
    "  sltu $2, $8, $7\n"
    "  beq $2, $0, 2f\n"
    "  addiu $2, $0, -1\n"
    "  addu $3, $8, $6\n"
    "  addiu $6, $6, -1\n"
    "  beq $6, $2, 8f\n"
    "  daddu $5, $7, $0\n"
    "  daddu $4, $2, $0\n"
    "1:\n"
    "  addiu $5, $5, -1\n"
    "  addiu $3, $3, -1\n"
    "  lbu $2, 0($5)\n"
    "  addiu $6, $6, -1\n"
    "  nop\n"
    "  bne $6, $4, 1b\n"
    "  sb $2, 0($3)\n"
    "  jr $31\n"
    "  daddu $2, $8, $0\n"
    "2:\n"
    "  sltiu $2, $6, 32\n"
    "  bnel $2, $0, 6f\n"
    "  addiu $6, $6, -1\n"
    "  or $2, $5, $3\n"
    "  andi $2, $2, 0xf\n"
    "  bnel $2, $0, 6f\n"
    "  addiu $6, $6, -1\n"
    "  daddu $7, $3, $0\n"
    "3:\n"
    "  lq $3, 0($5)\n"
    "  addiu $6, $6, -32\n"
    "  addiu $5, $5, 16\n"
    "  sltiu $4, $6, 32\n"
    "  sq $3, 0($7)\n"
    "  addiu $7, $7, 16\n"
    "  lq $2, 0($5)\n"
    "  addiu $5, $5, 16\n"
    "  sq $2, 0($7)\n"
    "  beq $4, $0, 3b\n"
    "  addiu $7, $7, 16\n"
    "  sltiu $2, $6, 8\n"
    "  bne $2, $0, 5f\n"
    "  daddu $3, $7, $0\n"
    "4:\n"
    "  ld $3, 0($5)\n"
    "  addiu $6, $6, -8\n"
    "  addiu $5, $5, 8\n"
    "  sltiu $2, $6, 8\n"
    "  sd $3, 0($7)\n"
    "  beq $2, $0, 4b\n"
    "  addiu $7, $7, 8\n"
    "  daddu $3, $7, $0\n"
    "5:\n"
    "  addiu $6, $6, -1\n"
    "6:\n"
    "  addiu $2, $0, -1\n"
    "  beq $6, $2, 8f\n"
    "  daddu $4, $2, $0\n"
    "7:\n"
    "  lbu $2, 0($5)\n"
    "  addiu $6, $6, -1\n"
    "  addiu $5, $5, 1\n"
    "  sb $2, 0($3)\n"
    "  nop\n"
    "  bne $6, $4, 7b\n"
    "  addiu $3, $3, 1\n"
    "8:\n"
    "  jr $31\n"
    "  daddu $2, $8, $0\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_libc_memmove_00380d34\n"
);

/* 0x00380e38 (192 B) */
__asm__(
    ".section .text.av1_memset_00380e38,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_memset_00380e38\n"
    ".ent av1_memset_00380e38\n"
    "av1_memset_00380e38:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  sltiu $2, $6, 8\n"
    "  bne $2, $0, 4f\n"
    "  daddu $3, $4, $0\n"
    "  andi $2, $4, 0xf\n"
    "  bne $2, $0, 4f\n"
    "  daddu $7, $4, $0\n"
    "  andi $9, $5, 0xff\n"
    "  sltiu $10, $6, 32\n"
    "  daddu $8, $9, $0\n"
    "  dsll $3, $8, 8\n"
    "  or $8, $3, $9\n"
    "  pcpyh $3, $8\n"
    "  bne $10, $0, 3f\n"
    "  sltiu $2, $6, 8\n"
    "  pcpyld $8, $3, $3\n"
    "1:\n"
    "  sq $8, 0($7)\n"
    "  addiu $6, $6, -32\n"
    "  addiu $7, $7, 16\n"
    "  sltiu $2, $6, 32\n"
    "  sq $8, 0($7)\n"
    "  beq $2, $0, 1b\n"
    "  addiu $7, $7, 16\n"
    "  beq $0, $0, 3f\n"
    "  sltiu $2, $6, 8\n"
    "2:\n"
    "  addiu $6, $6, -8\n"
    "  addiu $7, $7, 8\n"
    "  sltiu $2, $6, 8\n"
    "3:\n"
    "  nop\n"
    "  nop\n"
    "  beql $2, $0, 2b\n"
    "  sd $3, 0($7)\n"
    "  daddu $3, $7, $0\n"
    "4:\n"
    "  lui $2, 0xffff\n"
    "  addiu $6, $6, -1\n"
    "  ori $2, $2, 0xffff\n"
    "  beq $6, $2, 6f\n"
    "  nop\n"
    "  lui $2, 0xffff\n"
    "  ori $2, $2, 0xffff\n"
    "5:\n"
    "  sb $5, 0($3)\n"
    "  addiu $6, $6, -1\n"
    "  nop\n"
    "  nop\n"
    "  nop\n"
    "  bne $6, $2, 5b\n"
    "  addiu $3, $3, 1\n"
    "6:\n"
    "  jr $31\n"
    "  daddu $2, $4, $0\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_memset_00380e38\n"
);

/* 0x00380ef8 (308 B) */
__asm__(
    ".section .text.av1_strcat_00380ef8,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_strcat_00380ef8\n"
    ".ent av1_strcat_00380ef8\n"
    "av1_strcat_00380ef8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  addiu $29, $29, -32\n"
    "  sq $16, 0($29)\n"
    "  daddu $16, $4, $0\n"
    "  andi $2, $16, 0x7\n"
    "  bne $2, $0, 4f\n"
    "  sq $31, 16($29)\n"
    "  andi $2, $16, 0xf\n"
    "  ori $3, $0, 0x8080\n"
    "  dsll $3, $3, 16\n"
    "  ori $3, $3, 0x8080\n"
    "  dsll $3, $3, 16\n"
    "  ori $3, $3, 0x8080\n"
    "  dsll $3, $3, 9\n"
    "  ori $3, $3, 0x101\n"
    "  ori $4, $0, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  bne $2, $0, 2f\n"
    "  ld $6, 0($16)\n"
    "  lq $2, 0($16)\n"
    "  pcpyld $7, $3, $3\n"
    "  pcpyld $8, $4, $4\n"
    "  psubb $3, $2, $7\n"
    "  pnor $2, $0, $2\n"
    "  pand $3, $3, $2\n"
    "  pand $3, $3, $8\n"
    "  pcpyud $2, $3, $3\n"
    "  or $3, $2, $3\n"
    "  bne $3, $0, 4f\n"
    "  daddu $4, $16, $0\n"
    "  addiu $6, $4, 16\n"
    "1:\n"
    "  lq $2, 0($6)\n"
    "  pnor $3, $0, $2\n"
    "  psubb $2, $2, $7\n"
    "  pand $2, $2, $3\n"
    "  pand $2, $2, $8\n"
    "  pcpyud $3, $2, $2\n"
    "  or $2, $2, $3\n"
    "  beql $2, $0, 1b\n"
    "  addiu $6, $6, 16\n"
    "  beq $0, $0, 4f\n"
    "  daddu $4, $6, $0\n"
    "2:\n"
    "  daddu $7, $3, $0\n"
    "  daddu $8, $4, $0\n"
    "  dsubu $3, $6, $3\n"
    "  nor $2, $0, $6\n"
    "  and $3, $3, $2\n"
    "  and $3, $3, $4\n"
    "  bne $3, $0, 4f\n"
    "  daddu $4, $16, $0\n"
    "  addiu $6, $16, 8\n"
    "3:\n"
    "  ld $2, 0($6)\n"
    "  nor $3, $0, $2\n"
    "  dsubu $2, $2, $7\n"
    "  and $2, $2, $3\n"
    "  and $2, $2, $8\n"
    "  beql $2, $0, 3b\n"
    "  addiu $6, $6, 8\n"
    "  daddu $4, $6, $0\n"
    "4:\n"
    "  lb $2, 0($4)\n"
    "  nop\n"
    "  nop\n"
    "  nop\n"
    "  nop\n"
    "  bnel $2, $0, 4b\n"
    "  addiu $4, $4, 1\n"
    "  jal av1_strcpy_0038131c\n"
    "  nop\n"
    "  daddu $2, $16, $0\n"
    "  lq $31, 16($29)\n"
    "  lq $16, 0($29)\n"
    "  jr $31\n"
    "  addiu $29, $29, 32\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_strcat_00380ef8\n"
);

/* 0x0038102c (420 B) */
__asm__(
    ".section .text.av1_strchr_0038102c,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_strchr_0038102c\n"
    ".ent av1_strchr_0038102c\n"
    "av1_strchr_0038102c:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  andi $2, $4, 0x7\n"
    "  bne $2, $0, 5f\n"
    "  andi $5, $5, 0xff\n"
    "  dsll $3, $5, 8\n"
    "  ori $6, $0, 0x8080\n"
    "  dsll $6, $6, 16\n"
    "  ori $6, $6, 0x8080\n"
    "  dsll $6, $6, 16\n"
    "  ori $6, $6, 0x8080\n"
    "  dsll $6, $6, 9\n"
    "  ori $6, $6, 0x101\n"
    "  daddu $10, $3, $5\n"
    "  andi $3, $4, 0xf\n"
    "  dsll $2, $10, 16\n"
    "  ori $8, $0, 0x8080\n"
    "  dsll $8, $8, 16\n"
    "  ori $8, $8, 0x8080\n"
    "  dsll $8, $8, 16\n"
    "  ori $8, $8, 0x8080\n"
    "  dsll $8, $8, 16\n"
    "  ori $8, $8, 0x8080\n"
    "  daddu $2, $2, $10\n"
    "  dsll32 $10, $2, 0\n"
    "  bne $3, $0, 2f\n"
    "  daddu $7, $2, $10\n"
    "1:\n"
    "  lq $9, 0($4)\n"
    "  pcpyld $10, $6, $6\n"
    "  pnor $3, $0, $9\n"
    "  psubb $2, $9, $10\n"
    "  pcpyld $6, $8, $8\n"
    "  pand $2, $2, $3\n"
    "  pcpyld $8, $7, $7\n"
    "  pand $2, $2, $6\n"
    "  pcpyud $3, $2, $7\n"
    "  or $3, $2, $3\n"
    "  bnel $3, $0, 6f\n"
    "  lbu $2, 0($4)\n"
    "  pxor $2, $9, $8\n"
    "  psubb $3, $2, $10\n"
    "  pnor $2, $0, $2\n"
    "  ori $8, $0, 0x8080\n"
    "  dsll $8, $8, 16\n"
    "  ori $8, $8, 0x8080\n"
    "  dsll $8, $8, 16\n"
    "  ori $8, $8, 0x8080\n"
    "  dsll $8, $8, 16\n"
    "  ori $8, $8, 0x8080\n"
    "  pand $3, $3, $2\n"
    "  pand $3, $3, $6\n"
    "  ori $6, $0, 0x8080\n"
    "  dsll $6, $6, 16\n"
    "  ori $6, $6, 0x8080\n"
    "  dsll $6, $6, 16\n"
    "  ori $6, $6, 0x8080\n"
    "  dsll $6, $6, 9\n"
    "  ori $6, $6, 0x101\n"
    "  pcpyud $2, $3, $5\n"
    "  or $3, $2, $3\n"
    "  beql $3, $0, 1b\n"
    "  addiu $4, $4, 16\n"
    "  beq $0, $0, 6f\n"
    "  lbu $2, 0($4)\n"
    "2:\n"
    "  ld $9, 0($4)\n"
    "  nor $3, $0, $9\n"
    "  dsubu $2, $9, $6\n"
    "  and $2, $2, $3\n"
    "  and $2, $2, $8\n"
    "  bnel $2, $0, 6f\n"
    "  lbu $2, 0($4)\n"
    "  xor $2, $9, $7\n"
    "  dsubu $3, $2, $6\n"
    "  nor $2, $0, $2\n"
    "  and $3, $3, $2\n"
    "  and $3, $3, $8\n"
    "  bnel $3, $0, 6f\n"
    "  lbu $2, 0($4)\n"
    "  daddu $9, $6, $0\n"
    "  addiu $4, $4, 8\n"
    "3:\n"
    "  ld $6, 0($4)\n"
    "  dsubu $2, $6, $9\n"
    "  nor $3, $0, $6\n"
    "  and $2, $2, $3\n"
    "  and $2, $2, $8\n"
    "  bne $2, $0, 5f\n"
    "  xor $2, $6, $7\n"
    "  nor $3, $0, $2\n"
    "  dsubu $2, $2, $9\n"
    "  and $2, $2, $3\n"
    "  and $2, $2, $8\n"
    "  beql $2, $0, 3b\n"
    "  addiu $4, $4, 8\n"
    "  beq $0, $0, 6f\n"
    "  lbu $2, 0($4)\n"
    "4:\n"
    "  beql $2, $5, 7f\n"
    "  lbu $3, 0($4)\n"
    "  addiu $4, $4, 1\n"
    "5:\n"
    "  lbu $2, 0($4)\n"
    "6:\n"
    "  nop\n"
    "  bne $2, $0, 4b\n"
    "  nop\n"
    "  lbu $3, 0($4)\n"
    "7:\n"
    "  daddu $2, $0, $0\n"
    "  xor $3, $3, $5\n"
    "  jr $31\n"
    "  movz $2, $4, $3\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_strchr_0038102c\n"
);

/* 0x003811d0 (332 B) */
__asm__(
    ".section .text.av1_libc_strcmp_003811d0,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_libc_strcmp_003811d0\n"
    ".ent av1_libc_strcmp_003811d0\n"
    "av1_libc_strcmp_003811d0:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  or $8, $4, $5\n"
    "  andi $2, $8, 0x7\n"
    "  bnel $2, $0, 7f\n"
    "  lb $2, 0($4)\n"
    "  andi $9, $8, 0xf\n"
    "  ori $7, $0, 0x8080\n"
    "  dsll $7, $7, 16\n"
    "  ori $7, $7, 0x8080\n"
    "  dsll $7, $7, 16\n"
    "  ori $7, $7, 0x8080\n"
    "  dsll $7, $7, 9\n"
    "  ori $7, $7, 0x101\n"
    "  ori $6, $0, 0x8080\n"
    "  dsll $6, $6, 16\n"
    "  ori $6, $6, 0x8080\n"
    "  dsll $6, $6, 16\n"
    "  ori $6, $6, 0x8080\n"
    "  dsll $6, $6, 16\n"
    "  ori $6, $6, 0x8080\n"
    "  bne $9, $0, 3f\n"
    "  ld $2, 0($5)\n"
    "  lq $3, 0($4)\n"
    "  pcpyld $8, $7, $7\n"
    "  lq $2, 0($5)\n"
    "  pcpyld $10, $6, $6\n"
    "  psubw $7, $2, $3\n"
    "  pcpyud $6, $7, $4\n"
    "  or $3, $6, $7\n"
    "  bnel $3, $0, 7f\n"
    "  lb $2, 0($4)\n"
    "  lq $2, 0($4)\n"
    "  pnor $3, $0, $2\n"
    "1:\n"
    "  psubb $2, $2, $8\n"
    "  pand $2, $2, $3\n"
    "  pand $2, $2, $10\n"
    "  pcpyud $3, $2, $4\n"
    "  or $6, $3, $2\n"
    "  beq $6, $0, 2f\n"
    "  addiu $4, $4, 16\n"
    "  jr $31\n"
    "  daddu $2, $0, $0\n"
    "2:\n"
    "  addiu $5, $5, 16\n"
    "  lq $2, 0($4)\n"
    "  lq $3, 0($5)\n"
    "  psubw $7, $2, $3\n"
    "  pcpyud $6, $7, $4\n"
    "  or $9, $6, $7\n"
    "  beql $9, $0, 1b\n"
    "  pnor $3, $0, $2\n"
    "  beq $0, $0, 7f\n"
    "  lb $2, 0($4)\n"
    "3:\n"
    "  ld $3, 0($4)\n"
    "  bnel $3, $2, 7f\n"
    "  lb $2, 0($4)\n"
    "  ld $2, 0($4)\n"
    "  nor $8, $0, $2\n"
    "4:\n"
    "  dsubu $2, $2, $7\n"
    "  and $2, $2, $8\n"
    "  and $2, $2, $6\n"
    "  beq $2, $0, 5f\n"
    "  addiu $4, $4, 8\n"
    "  jr $31\n"
    "  daddu $2, $0, $0\n"
    "5:\n"
    "  addiu $5, $5, 8\n"
    "  ld $2, 0($4)\n"
    "  ld $3, 0($5)\n"
    "  beql $3, $2, 4b\n"
    "  nor $8, $0, $2\n"
    "  beq $0, $0, 7f\n"
    "  lb $2, 0($4)\n"
    "6:\n"
    "  sll $2, $3, 24\n"
    "  lb $3, 0($5)\n"
    "  sra $2, $2, 24\n"
    "  bnel $2, $3, 8f\n"
    "  lbu $3, 0($4)\n"
    "  addiu $4, $4, 1\n"
    "  addiu $5, $5, 1\n"
    "  lb $2, 0($4)\n"
    "7:\n"
    "  bne $2, $0, 6b\n"
    "  lbu $3, 0($4)\n"
    "8:\n"
    "  lbu $2, 0($5)\n"
    "  jr $31\n"
    "  subu $2, $3, $2\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_libc_strcmp_003811d0\n"
);

/* 0x0038131c (284 B) */
__asm__(
    ".section .text.av1_strcpy_0038131c,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_strcpy_0038131c\n"
    ".ent av1_strcpy_0038131c\n"
    "av1_strcpy_0038131c:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  daddu $7, $4, $0\n"
    "  or $8, $5, $7\n"
    "  andi $2, $8, 0x7\n"
    "  bne $2, $0, 5f\n"
    "  daddu $3, $7, $0\n"
    "  andi $2, $8, 0xf\n"
    "  ori $9, $0, 0x8080\n"
    "  dsll $9, $9, 16\n"
    "  ori $9, $9, 0x8080\n"
    "  dsll $9, $9, 16\n"
    "  ori $9, $9, 0x8080\n"
    "  dsll $9, $9, 9\n"
    "  ori $9, $9, 0x101\n"
    "  ori $4, $0, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  bnel $2, $0, 2f\n"
    "  ld $10, 0($5)\n"
    "  pcpyld $10, $9, $9\n"
    "  lq $9, 0($5)\n"
    "  pcpyld $8, $4, $4\n"
    "  psubb $2, $9, $10\n"
    "  pnor $3, $0, $9\n"
    "  pand $2, $2, $3\n"
    "  pand $2, $2, $8\n"
    "  pcpyud $4, $2, $9\n"
    "  or $3, $2, $4\n"
    "  bne $3, $0, 4f\n"
    "  daddu $6, $7, $0\n"
    "1:\n"
    "  sq $9, 0($6)\n"
    "  addiu $5, $5, 16\n"
    "  lq $9, 0($5)\n"
    "  psubb $2, $9, $10\n"
    "  pnor $3, $0, $9\n"
    "  pand $2, $2, $3\n"
    "  pand $2, $2, $8\n"
    "  pcpyud $4, $2, $9\n"
    "  or $3, $2, $4\n"
    "  beq $3, $0, 1b\n"
    "  addiu $6, $6, 16\n"
    "  beq $0, $0, 5f\n"
    "  daddu $3, $6, $0\n"
    "2:\n"
    "  dsubu $2, $10, $9\n"
    "  nor $3, $0, $10\n"
    "  and $2, $2, $3\n"
    "  and $2, $2, $4\n"
    "  bne $2, $0, 4f\n"
    "  daddu $6, $7, $0\n"
    "3:\n"
    "  sd $10, 0($6)\n"
    "  addiu $5, $5, 8\n"
    "  ld $10, 0($5)\n"
    "  nor $2, $0, $10\n"
    "  dsubu $3, $10, $9\n"
    "  and $3, $3, $2\n"
    "  and $3, $3, $4\n"
    "  beq $3, $0, 3b\n"
    "  addiu $6, $6, 8\n"
    "4:\n"
    "  daddu $3, $6, $0\n"
    "5:\n"
    "  lbu $2, 0($5)\n"
    "  addiu $5, $5, 1\n"
    "  sb $2, 0($3)\n"
    "  sll $2, $2, 24\n"
    "  nop\n"
    "  bne $2, $0, 5b\n"
    "  addiu $3, $3, 1\n"
    "  jr $31\n"
    "  daddu $2, $7, $0\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_strcpy_0038131c\n"
);

/* 0x00381438 (328 B) */
__asm__(
    ".section .text.av1_strlen_00381438,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_strlen_00381438\n"
    ".ent av1_strlen_00381438\n"
    "av1_strlen_00381438:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  andi $2, $4, 0x7\n"
    "  bne $2, $0, 4f\n"
    "  daddu $7, $4, $0\n"
    "  andi $3, $4, 0xf\n"
    "  ori $2, $0, 0x8080\n"
    "  dsll $2, $2, 16\n"
    "  ori $2, $2, 0x8080\n"
    "  dsll $2, $2, 16\n"
    "  ori $2, $2, 0x8080\n"
    "  dsll $2, $2, 9\n"
    "  ori $2, $2, 0x101\n"
    "  bne $3, $0, 2f\n"
    "  daddu $5, $4, $0\n"
    "  lq $3, 0($5)\n"
    "  pcpyld $8, $2, $2\n"
    "  ori $4, $0, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  psubb $2, $3, $8\n"
    "  pnor $3, $0, $3\n"
    "  pcpyld $9, $4, $4\n"
    "  pand $2, $2, $3\n"
    "  pand $2, $2, $9\n"
    "  pcpyud $3, $2, $8\n"
    "  or $6, $3, $2\n"
    "  bnel $6, $0, 4f\n"
    "  daddu $4, $5, $0\n"
    "  addiu $5, $5, 16\n"
    "1:\n"
    "  lq $2, 0($5)\n"
    "  pnor $3, $0, $2\n"
    "  psubb $2, $2, $8\n"
    "  pand $2, $2, $3\n"
    "  pand $4, $2, $9\n"
    "  pcpyud $3, $4, $6\n"
    "  or $3, $3, $4\n"
    "  beql $3, $0, 1b\n"
    "  addiu $5, $5, 16\n"
    "  beq $0, $0, 4f\n"
    "  daddu $4, $5, $0\n"
    "2:\n"
    "  ld $3, 0($5)\n"
    "  ori $4, $0, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsubu $2, $3, $2\n"
    "  nor $3, $0, $3\n"
    "  and $2, $2, $3\n"
    "  and $2, $2, $4\n"
    "  bnel $2, $0, 4f\n"
    "  daddu $4, $5, $0\n"
    "  ori $6, $0, 0x8080\n"
    "  dsll $6, $6, 16\n"
    "  ori $6, $6, 0x8080\n"
    "  dsll $6, $6, 16\n"
    "  ori $6, $6, 0x8080\n"
    "  dsll $6, $6, 9\n"
    "  ori $6, $6, 0x101\n"
    "  addiu $5, $5, 8\n"
    "3:\n"
    "  ld $2, 0($5)\n"
    "  nor $3, $0, $2\n"
    "  dsubu $2, $2, $6\n"
    "  and $2, $2, $3\n"
    "  and $2, $2, $4\n"
    "  beql $2, $0, 3b\n"
    "  addiu $5, $5, 8\n"
    "  daddu $4, $5, $0\n"
    "4:\n"
    "  lb $2, 0($4)\n"
    "  nop\n"
    "  nop\n"
    "  nop\n"
    "  nop\n"
    "  bnel $2, $0, 4b\n"
    "  addiu $4, $4, 1\n"
    "  jr $31\n"
    "  subu $2, $4, $7\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_strlen_00381438\n"
);

/* 0x00381580 (444 B) */
__asm__(
    ".section .text.av1_libc_strncat_00381580,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_libc_strncat_00381580\n"
    ".ent av1_libc_strncat_00381580\n"
    "av1_libc_strncat_00381580:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  daddu $8, $4, $0\n"
    "  andi $2, $8, 0x7\n"
    "  bnel $2, $0, 5f\n"
    "  lb $2, 0($4)\n"
    "  andi $3, $8, 0xf\n"
    "  bnel $3, $0, 2f\n"
    "  ld $2, 0($8)\n"
    "  ori $7, $0, 0x8080\n"
    "  dsll $7, $7, 16\n"
    "  ori $7, $7, 0x8080\n"
    "  dsll $7, $7, 16\n"
    "  ori $7, $7, 0x8080\n"
    "  dsll $7, $7, 9\n"
    "  ori $7, $7, 0x101\n"
    "  lq $2, 0($8)\n"
    "  pcpyld $9, $7, $7\n"
    "  ori $4, $0, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  psubb $3, $2, $9\n"
    "  pnor $2, $0, $2\n"
    "  pcpyld $10, $4, $4\n"
    "  pand $3, $3, $2\n"
    "  pand $3, $3, $10\n"
    "  pcpyud $2, $3, $4\n"
    "  or $3, $3, $2\n"
    "  bne $3, $0, 4f\n"
    "  daddu $7, $8, $0\n"
    "  addiu $7, $7, 16\n"
    "  nop\n"
    "1:\n"
    "  lq $2, 0($7)\n"
    "  pnor $3, $0, $2\n"
    "  psubb $2, $2, $9\n"
    "  pand $2, $2, $3\n"
    "  pand $2, $2, $10\n"
    "  pcpyud $3, $2, $4\n"
    "  or $2, $2, $3\n"
    "  beq $2, $0, 1b\n"
    "  addiu $7, $7, 16\n"
    "  beq $0, $0, 4f\n"
    "  addiu $7, $7, -16\n"
    "2:\n"
    "  ori $9, $0, 0x8080\n"
    "  dsll $9, $9, 16\n"
    "  ori $9, $9, 0x8080\n"
    "  dsll $9, $9, 16\n"
    "  ori $9, $9, 0x8080\n"
    "  dsll $9, $9, 9\n"
    "  ori $9, $9, 0x101\n"
    "  ori $4, $0, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsll $4, $4, 16\n"
    "  ori $4, $4, 0x8080\n"
    "  dsubu $3, $2, $9\n"
    "  nor $2, $0, $2\n"
    "  and $3, $3, $2\n"
    "  and $3, $3, $4\n"
    "  bne $3, $0, 4f\n"
    "  daddu $7, $8, $0\n"
    "  addiu $7, $7, 8\n"
    "3:\n"
    "  ld $2, 0($7)\n"
    "  nor $3, $0, $2\n"
    "  dsubu $2, $2, $9\n"
    "  and $2, $2, $3\n"
    "  and $2, $2, $4\n"
    "  beql $2, $0, 3b\n"
    "  addiu $7, $7, 8\n"
    "4:\n"
    "  daddu $4, $7, $0\n"
    "  lb $2, 0($4)\n"
    "5:\n"
    "  beq $2, $0, 7f\n"
    "  addiu $6, $6, -1\n"
    "  addiu $4, $4, 1\n"
    "6:\n"
    "  lb $2, 0($4)\n"
    "  nop\n"
    "  nop\n"
    "  nop\n"
    "  nop\n"
    "  bnel $2, $0, 6b\n"
    "  addiu $4, $4, 1\n"
    "7:\n"
    "  lui $2, 0xffff\n"
    "  ori $2, $2, 0xffff\n"
    "  beq $6, $2, 10f\n"
    "  nop\n"
    "  lbu $2, 0($5)\n"
    "  addiu $5, $5, 1\n"
    "  sb $2, 0($4)\n"
    "  sll $2, $2, 24\n"
    "  beq $2, $0, 10f\n"
    "  addiu $4, $4, 1\n"
    "  lui $3, 0xffff\n"
    "  ori $3, $3, 0xffff\n"
    "  nop\n"
    "8:\n"
    "  beql $6, $0, 9f\n"
    "  sb $0, 0($4)\n"
    "9:\n"
    "  addiu $6, $6, -1\n"
    "  beq $6, $3, 10f\n"
    "  nop\n"
    "  lbu $2, 0($5)\n"
    "  addiu $5, $5, 1\n"
    "  sb $2, 0($4)\n"
    "  sll $2, $2, 24\n"
    "  bne $2, $0, 8b\n"
    "  addiu $4, $4, 1\n"
    "10:\n"
    "  jr $31\n"
    "  daddu $2, $8, $0\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_libc_strncat_00381580\n"
);

/* 0x00381740 (456 B) */
__asm__(
    ".section .text.av1_libc_strncmp_00381740,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_libc_strncmp_00381740\n"
    ".ent av1_libc_strncmp_00381740\n"
    "av1_libc_strncmp_00381740:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  bne $6, $0, 2f\n"
    "  or $3, $4, $5\n"
    "1:\n"
    "  jr $31\n"
    "  daddu $2, $0, $0\n"
    "2:\n"
    "  andi $2, $3, 0x7\n"
    "  bne $2, $0, 8f\n"
    "  daddu $2, $6, $0\n"
    "  andi $2, $3, 0xf\n"
    "  sltiu $7, $6, 16\n"
    "  ori $9, $0, 0x8080\n"
    "  dsll $9, $9, 16\n"
    "  ori $9, $9, 0x8080\n"
    "  dsll $9, $9, 16\n"
    "  ori $9, $9, 0x8080\n"
    "  dsll $9, $9, 9\n"
    "  ori $9, $9, 0x101\n"
    "  or $2, $2, $7\n"
    "  bne $2, $0, 4f\n"
    "  daddu $7, $4, $0\n"
    "  lq $3, 0($4)\n"
    "  pcpyld $10, $9, $9\n"
    "  lq $2, 0($5)\n"
    "  ori $8, $0, 0x8080\n"
    "  dsll $8, $8, 16\n"
    "  ori $8, $8, 0x8080\n"
    "  dsll $8, $8, 16\n"
    "  ori $8, $8, 0x8080\n"
    "  dsll $8, $8, 16\n"
    "  ori $8, $8, 0x8080\n"
    "  psubw $3, $3, $2\n"
    "  pcpyld $9, $8, $8\n"
    "  pcpyud $2, $3, $4\n"
    "  daddu $8, $5, $0\n"
    "  or $3, $2, $3\n"
    "  bne $3, $0, 8f\n"
    "  daddu $2, $6, $0\n"
    "  addiu $6, $6, -16\n"
    "3:\n"
    "  beq $6, $0, 1b\n"
    "  nop\n"
    "  lq $2, 0($7)\n"
    "  pnor $3, $0, $2\n"
    "  psubb $2, $2, $10\n"
    "  pand $2, $2, $3\n"
    "  pand $3, $2, $9\n"
    "  pcpyud $2, $3, $4\n"
    "  or $2, $2, $3\n"
    "  bne $2, $0, 1b\n"
    "  addiu $7, $7, 16\n"
    "  sltiu $2, $6, 16\n"
    "  lq $3, 0($7)\n"
    "  bne $2, $0, 6f\n"
    "  addiu $8, $8, 16\n"
    "  lq $2, 0($8)\n"
    "  psubw $3, $3, $2\n"
    "  pcpyud $2, $3, $4\n"
    "  or $2, $2, $3\n"
    "  beql $2, $0, 3b\n"
    "  addiu $6, $6, -16\n"
    "  beq $0, $0, 7f\n"
    "  daddu $4, $7, $0\n"
    "4:\n"
    "  sltiu $2, $6, 8\n"
    "  bne $2, $0, 6f\n"
    "  daddu $8, $5, $0\n"
    "  ld $3, 0($4)\n"
    "  ld $2, 0($5)\n"
    "  bne $3, $2, 8f\n"
    "  daddu $2, $6, $0\n"
    "  addiu $6, $6, -8\n"
    "  ori $10, $0, 0x8080\n"
    "  dsll $10, $10, 16\n"
    "  ori $10, $10, 0x8080\n"
    "  dsll $10, $10, 16\n"
    "  ori $10, $10, 0x8080\n"
    "  dsll $10, $10, 16\n"
    "  ori $10, $10, 0x8080\n"
    "  nop\n"
    "5:\n"
    "  beq $6, $0, 1b\n"
    "  nop\n"
    "  ld $2, 0($7)\n"
    "  nor $3, $0, $2\n"
    "  dsubu $2, $2, $9\n"
    "  and $2, $2, $3\n"
    "  and $2, $2, $10\n"
    "  bne $2, $0, 1b\n"
    "  addiu $7, $7, 8\n"
    "  sltiu $2, $6, 8\n"
    "  bne $2, $0, 6f\n"
    "  addiu $8, $8, 8\n"
    "  ld $3, 0($7)\n"
    "  ld $2, 0($8)\n"
    "  beql $3, $2, 5b\n"
    "  addiu $6, $6, -8\n"
    "6:\n"
    "  daddu $4, $7, $0\n"
    "7:\n"
    "  daddu $5, $8, $0\n"
    "  daddu $2, $6, $0\n"
    "8:\n"
    "  beq $2, $0, 11f\n"
    "  addiu $6, $6, -1\n"
    "  beq $0, $0, 10f\n"
    "  lb $3, 0($4)\n"
    "  nop\n"
    "9:\n"
    "  beq $6, $0, 1b\n"
    "  nop\n"
    "  beq $7, $0, 1b\n"
    "  addiu $4, $4, 1\n"
    "  addiu $5, $5, 1\n"
    "  lb $3, 0($4)\n"
    "  addiu $6, $6, -1\n"
    "10:\n"
    "  lb $2, 0($5)\n"
    "  beq $3, $2, 9b\n"
    "  lbu $7, 0($4)\n"
    "11:\n"
    "  lbu $2, 0($5)\n"
    "  lbu $3, 0($4)\n"
    "  jr $31\n"
    "  subu $2, $3, $2\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_libc_strncmp_00381740\n"
);

/* 0x00381908 (460 B) */
__asm__(
    ".section .text.av1_libc_strncpy_00381908,\"ax\",@progbits\n"
    ".align 2\n"
    ".globl av1_libc_strncpy_00381908\n"
    ".ent av1_libc_strncpy_00381908\n"
    "av1_libc_strncpy_00381908:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  daddu $8, $4, $0\n"
    "  or $7, $5, $4\n"
    "  addiu $10, $0, 16\n"
    "  andi $2, $7, 0x7\n"
    "  addiu $9, $0, 8\n"
    "  bne $2, $0, 4f\n"
    "  andi $2, $7, 0xf\n"
    "  movz $9, $10, $2\n"
    "  bne $2, $0, 1f\n"
    "  sltu $2, $6, $9\n"
    "  bne $2, $0, 4f\n"
    "  nop\n"
    "  ori $7, $0, 0x8080\n"
    "  dsll $7, $7, 16\n"
    "  ori $7, $7, 0x8080\n"
    "  dsll $7, $7, 16\n"
    "  ori $7, $7, 0x8080\n"
    "  dsll $7, $7, 9\n"
    "  ori $7, $7, 0x101\n"
    "  lq $3, 0($5)\n"
    "  pcpyld $9, $7, $7\n"
    "  pnor $3, $0, $3\n"
    "  ori $7, $0, 0x8080\n"
    "  dsll $7, $7, 16\n"
    "  ori $7, $7, 0x8080\n"
    "  dsll $7, $7, 16\n"
    "  ori $7, $7, 0x8080\n"
    "  dsll $7, $7, 16\n"
    "  ori $7, $7, 0x8080\n"
    "  psubb $2, $3, $9\n"
    "  pcpyld $10, $7, $7\n"
    "  pand $2, $2, $3\n"
    "  pand $2, $2, $10\n"
    "  pcpyud $3, $2, $4\n"
    "  or $3, $2, $3\n"
    "  bne $3, $0, 3f\n"
    "  daddu $7, $8, $0\n"
    "  lq $3, 0($5)\n"
    "  addiu $6, $6, -16\n"
    "  addiu $5, $5, 16\n"
    "  sltiu $2, $6, 16\n"
    "  sq $3, 0($7)\n"
    "  bne $2, $0, 3f\n"
    "  addiu $7, $7, 16\n"
    "  lq $2, 0($5)\n"
    "  pnor $3, $0, $2\n"
    "  psubb $2, $2, $9\n"
    "  pand $2, $2, $3\n"
    "  pand $2, $2, $10\n"
    "  pcpyud $3, $2, $4\n"
    "  or $2, $2, $3\n"
    "  beql $2, $0, 2f\n"
    "  lq $3, 0($5)\n"
    "  beq $0, $0, 4f\n"
    "  daddu $4, $7, $0\n"
    "1:\n"
    "  bne $2, $0, 4f\n"
    "  nop\n"
    "  ld $3, 0($5)\n"
    "  ori $9, $0, 0x8080\n"
    "  dsll $9, $9, 16\n"
    "  ori $9, $9, 0x8080\n"
    "  dsll $9, $9, 16\n"
    "  ori $9, $9, 0x8080\n"
    "  dsll $9, $9, 9\n"
    "  ori $9, $9, 0x101\n"
    "  ori $10, $0, 0x8080\n"
    "  dsll $10, $10, 16\n"
    "  ori $10, $10, 0x8080\n"
    "  dsll $10, $10, 16\n"
    "  ori $10, $10, 0x8080\n"
    "  dsll $10, $10, 16\n"
    "  ori $10, $10, 0x8080\n"
    "  dsubu $2, $3, $9\n"
    "  nor $3, $0, $3\n"
    "  and $2, $2, $3\n"
    "  and $2, $2, $10\n"
    "  bne $2, $0, 3f\n"
    "  daddu $7, $8, $0\n"
    "  ld $3, 0($5)\n"
    "  nop\n"
    "2:\n"
    "  addiu $6, $6, -8\n"
    "  addiu $5, $5, 8\n"
    "  sltiu $2, $6, 8\n"
    "  sd $3, 0($7)\n"
    "  bne $2, $0, 3f\n"
    "  addiu $7, $7, 8\n"
    "  ld $2, 0($5)\n"
    "  nor $3, $0, $2\n"
    "  dsubu $2, $2, $9\n"
    "  and $2, $2, $3\n"
    "  and $2, $2, $10\n"
    "  beql $2, $0, 2b\n"
    "  ld $3, 0($5)\n"
    "3:\n"
    "  daddu $4, $7, $0\n"
    "4:\n"
    "  beq $6, $0, 6f\n"
    "  daddu $2, $6, $0\n"
    "  lbu $2, 0($5)\n"
    "  addiu $6, $6, -1\n"
    "  addiu $5, $5, 1\n"
    "  sb $2, 0($4)\n"
    "  sll $2, $2, 24\n"
    "  bne $2, $0, 4b\n"
    "  addiu $4, $4, 1\n"
    "  daddu $2, $6, $0\n"
    "  beq $2, $0, 6f\n"
    "  addiu $6, $6, -1\n"
    "5:\n"
    "  sb $0, 0($4)\n"
    "  daddu $2, $6, $0\n"
    "  addiu $4, $4, 1\n"
    "  nop\n"
    "  nop\n"
    "  bne $2, $0, 5b\n"
    "  addiu $6, $6, -1\n"
    "6:\n"
    "  jr $31\n"
    "  daddu $2, $8, $0\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_libc_strncpy_00381908\n"
);

#else

s32 av1_libc_memcmp_00380bf0(const void *s1, const void *s2, u32 n) {
    const u8 *a = (const u8 *)s1;
    const u8 *b = (const u8 *)s2;
    u32 i;
    if (a == NULL || b == NULL) {
        return 0;
    }
    for (i = 0U; i < n; ++i) {
        if (a[i] != b[i]) {
            return (s32)a[i] - (s32)b[i];
        }
    }
    return 0;
}

void *av1_libc_memcpy_00380c84(void *dst, const void *src, u32 n) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    u32 i;
    if (d == NULL || s == NULL) {
        return dst;
    }
    for (i = 0U; i < n; ++i) {
        d[i] = s[i];
    }
    return dst;
}

void *av1_libc_memmove_00380d34(void *dst, const void *src, u32 n) {
    u8 *d = (u8 *)dst;
    const u8 *s = (const u8 *)src;
    u32 i;
    if (d == NULL || s == NULL || n == 0U || d == s) {
        return dst;
    }
    if (d < s) {
        for (i = 0U; i < n; ++i) {
            d[i] = s[i];
        }
    } else {
        for (i = n; i > 0U; --i) {
            d[i - 1U] = s[i - 1U];
        }
    }
    return dst;
}

void av1_memset_00380e38(void *dst, s32 val, u32 len) {
    u8 *d = (u8 *)dst;
    u32 i;
    if (d == NULL) {
        return;
    }
    for (i = 0U; i < len; ++i) {
        d[i] = (u8)val;
    }
}

void av1_strcpy_0038131c(char *dst, const char *src) {
    if (dst == NULL || src == NULL) {
        return;
    }
    while (*src != '\0') {
        *dst++ = *src++;
    }
    *dst = '\0';
}

void av1_strcat_00380ef8(char *dst, const char *src) {
    if (dst == NULL || src == NULL) {
        return;
    }
    while (*dst != '\0') {
        ++dst;
    }
    av1_strcpy_0038131c(dst, src);
}

char *av1_strchr_0038102c(const char *s, s32 c) {
    char ch = (char)c;
    if (s == NULL) {
        return NULL;
    }
    while (*s != '\0') {
        if (*s == ch) {
            return (char *)(uintptr_t)s;
        }
        ++s;
    }
    return (ch == '\0') ? (char *)(uintptr_t)s : NULL;
}

s32 av1_libc_strcmp_003811d0(const char *s1, const char *s2) {
    if (s1 == NULL || s2 == NULL) {
        return 0;
    }
    while (*s1 != '\0' && *s1 == *s2) {
        ++s1;
        ++s2;
    }
    return (s32)(u8)*s1 - (s32)(u8)*s2;
}

s32 av1_strlen_00381438(const char *s) {
    s32 n = 0;
    if (s == NULL) {
        return 0;
    }
    while (s[n] != '\0') {
        ++n;
    }
    return n;
}

char *av1_libc_strncat_00381580(char *dst, const char *src, u32 n) {
    char *d = dst;
    u32 i = 0U;
    if (dst == NULL || src == NULL) {
        return dst;
    }
    while (*d != '\0') {
        ++d;
    }
    while (i < n && src[i] != '\0') {
        d[i] = src[i];
        ++i;
    }
    d[i] = '\0';
    return dst;
}

s32 av1_libc_strncmp_00381740(const char *a, const char *b, u32 n) {
    u32 i;
    if (a == NULL || b == NULL || n == 0U) {
        return 0;
    }
    for (i = 0U; i < n; ++i) {
        u8 c1 = (u8)a[i];
        u8 c2 = (u8)b[i];
        if (c1 != c2 || c1 == 0U) {
            return (s32)c1 - (s32)c2;
        }
    }
    return 0;
}

char *av1_libc_strncpy_00381908(char *dst, const char *src, u32 n) {
    u32 i = 0U;
    if (dst == NULL || src == NULL) {
        return dst;
    }
    while (i < n && src[i] != '\0') {
        dst[i] = src[i];
        ++i;
    }
    while (i < n) {
        dst[i] = '\0';
        ++i;
    }
    return dst;
}

#endif
