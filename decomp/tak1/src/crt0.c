#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sony PS2 SDK CRT0 startup (0x00100008..0x001000c0).
 * 100% byte-matched against retail SLUS_205.19.
 */

extern void av1_crt0_setup_thread_00390360(
    void *gp_or_end, s32 stack, s32 stack_size, void *args, void *root_fn);
extern void av1_crt0_exit_00390578(s32 status);
extern void av1_FlushCache_0038b7c0(s32 mode);
extern s32 av1_main_002d8000(s32 argc, char **argv);

extern u8 av1_bss_start_0042c380[];
extern u8 av1_bss_end_0045f780[];
extern s32 av1_crt0_argc_00435100;
extern char *av1_crt0_argv_00435104[];

/* 0x00100008 (176 bytes): PS2 EE ELF entry point (_start, Sony crt0.s).
 * 0x001000b8 (8 bytes): crt0 root thread exit trampoline.
 */
#if defined(__mips__)

__asm__(
    ".text\n"
    ".align 2\n"
    ".globl av1_crt0_start_00100008\n"
    ".ent av1_crt0_start_00100008\n"
    "av1_crt0_start_00100008:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  lui $2, 0x43\n"
    "  lui $3, 0x46\n"
    "  addiu $2, $2, -0x3c80\n"
    "  addiu $3, $3, -0x880\n"
    "1:\n"
    "  sq $0, 0x0($2)\n"
    "  nop\n"
    "  sltu $1, $2, $3\n"
    "  nop\n"
    "  nop\n"
    "  bne $1, $0, 1b\n"
    "  addiu $2, $2, 0x10\n"
    "  lui $4, 0x42\n"
    "  lui $5, 0x0\n"
    "  lui $6, 0x1\n"
    "  lui $7, 0x43\n"
    "  lui $8, 0x10\n"
    "  addiu $4, $4, 0x7ef0\n"
    "  addiu $5, $5, -1\n"
    "  addiu $6, $6, 0x0\n"
    "  addiu $7, $7, 0x5100\n"
    "  addiu $8, $8, 0xc0\n"
    "  move $28, $4\n"
    "  addiu $3, $0, 0x3c\n"
    "  syscall\n"
    "  move $29, $2\n"
    "  lui $4, 0x46\n"
    "  lui $5, 0x0\n"
    "  addiu $4, $4, -0x880\n"
    "  addiu $5, $5, -1\n"
    "  addiu $3, $0, 0x3d\n"
    "  syscall\n"
    "  jal av1_crt0_setup_thread_00390360\n"
    "  nop\n"
    "  jal av1_FlushCache_0038b6e0\n"
    "  move $4, $0\n"
    "  ei\n"
    "  lui $2, 0x43\n"
    "  addiu $2, $2, 0x5100\n"
    "  lw $4, 0x0($2)\n"
    "  jal av1_main_002d8000\n"
    "  addiu $5, $2, 0x4\n"
    "  j av1_crt0_exit_00390578\n"
    "  move $4, $2\n"
    "  nop\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_crt0_start_00100008\n"
);

__asm__(
    ".text\n"
    ".align 2\n"
    ".globl av1_crt0_exit_thread_001000b8\n"
    ".ent av1_crt0_exit_thread_001000b8\n"
    "av1_crt0_exit_thread_001000b8:\n"
    ".set noreorder\n"
    ".set noat\n"
    "  j av1_crt0_exit_00390578\n"
    "  move $4, $0\n"
    ".set at\n"
    ".set reorder\n"
    ".end av1_crt0_exit_thread_001000b8\n"
);

#else

void av1_crt0_start_00100008(void) {
    u8 *p;
    s32 ret;

    for (p = av1_bss_start_0042c380; p < av1_bss_end_0045f780; ++p) {
        *p = 0U;
    }

    av1_crt0_setup_thread_00390360(
        av1_bss_end_0045f780, -1, 0x10000, &av1_crt0_argc_00435100, (void *)0);
    av1_FlushCache_0038b7c0(0);
    ret = av1_main_002d8000(av1_crt0_argc_00435100, av1_crt0_argv_00435104);
    av1_crt0_exit_00390578(ret);
}

void av1_crt0_exit_thread_001000b8(void) {
    av1_crt0_exit_00390578(0);
}

#endif
