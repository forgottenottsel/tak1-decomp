#include "ps2_types.h"

/* Host runtime extern shims for Tak 1 Sprint 5 (decomp/tak1/src/main_loop_s5.c).
 * Symbols already provided by av1_decomp_externs.c, ee_syscalls.c, or
 * tak1_sn_globals.c are intentionally omitted to prevent duplicate definitions.
 */

char *av1_g_atfile_0042a900 = NULL;
u32 av1_g_u32_0042a3d8 = 0U;
s32 av1_g_poweroff_tid_0042ce40 = 0;
s32 av1_g_main_tid_0042ce44 = 0;

char av1_g_boot_prefix_003e5530[256] = "";
u8 av1_poweroff_stack_004448a0[4096] = {0};
u8 av1_gp_00427ef0[16] = {0};

const char av1_rodata_00412c00[] = "";
const char av1_rodata_00412c20[] = "";
const char av1_rodata_00412c38[] = "";
const char av1_sdata_0042a908[] = "";
const char av1_sdata_0042a910[] = "";
const char av1_sdata_0042a918[] = "";
const char av1_sdata_0042a928[] = "";
const char av1_sdata_0042a938[] = "";
const char av1_sdata_0042a940[] = "";

void av1_printf_00381fe8(const char *fmt, ...) {
    (void)fmt;
}

s32 av1_strncmp_00385390(const char *a, const char *b, s32 n) {
    (void)a;
    (void)b;
    (void)n;
    return 1;
}

void av1_poweroff_thread_002d86a0(void *arg) {
    (void)arg;
}

void av1_log_002174f0(const char *fmt, ...) {
    (void)fmt;
}

void av1_poweroff_cb_002d8728(void *arg) {
    (void)arg;
}

void av1_sub_0038ecd0(void (*cb)(void *), void *arg) {
    (void)cb;
    (void)arg;
}

void av1_sub_0036b430(s32 mode) {
    (void)mode;
}

void av1_sub_0036b710(s32 mode) {
    (void)mode;
}

s32 av1_sub_00390108(const char *img) {
    (void)img;
    return 1;
}

void av1_sub_0038efe8(void) {}
void av1_sub_0038f9b8(void) {}
void av1_sub_0038fcd8(void) {}

s32 av1_sub_003854b0(const char *a, const char *b) {
    (void)a;
    (void)b;
    return 0;
}

void *av1_sub_0021d158(s32 size) {
    (void)size;
    return NULL;
}

void *av1_sub_002da0d8(void *arg0, void *mgr) {
    (void)arg0;
    (void)mgr;
    return NULL;
}

void av1_s5_002d7e10(void *self) {
    (void)self;
}

void av1_sub_0022ad08(void *mgr, void *arg1) {
    (void)mgr;
    (void)arg1;
}

void av1_sub_0021a108(u32 val) {
    (void)val;
}

void av1_sub_0021a0d0(u32 val) {
    (void)val;
}

void av1_sub_0021a0a0(u32 val) {
    (void)val;
}
