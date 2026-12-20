#include "ps2_types.h"
#if !defined(__mips__)
#include <string.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 5 main loop & initialization unit.
 * Byte-matched under ee-gcc 2.95.3-136 (-O2 -ffreestanding -G8 -fno-common):
 *   - av1_clear_vec3_words            (0x00123158, 44 B)
 *   - av1_GameApp_Initialize_002d7690 (0x002d7690, 440 B)
 *   - av1_main_002d8000               (0x002d8000, 1228 B)
 */

typedef struct Av1GameApp {
    u8 quit;
    u8 pad1[3];
    const u8 *vptr;
    char *cmdline_08;
    u8 config_0c[0x18];
    u32 f_24;
    u32 f_28;
    u32 f_2c;
    u32 f_30;
    u32 f_34;
    u32 f_38;
    u32 f_3c;
    u32 f_40;
    u32 f_44;
    u32 f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    u32 f_58;
    u32 f_5c;
    u32 f_60;
    u32 f_64;
    u32 f_68;
    u32 f_6c;
    u8 f_70[0x264];
    void *mem_mgr_2d4;
    void *mem_hook_2d8;
} Av1GameApp;

typedef struct Av1GameLoop {
    u8 pad0[0xa8];
    const u8 *vptr;
} Av1GameLoop;

typedef struct Av1ThreadParam {
    s32 status;
    void (*entry)(void *);
    void *stack;
    s32 stack_size;
    void *gp_reg;
    s32 init_priority;
    s32 current_priority;
    u32 attr;
    u32 option;
} Av1ThreadParam;

typedef s32 (*Av1VcallRet0Fn)(void *self);
typedef s32 (*Av1VcallRet1PtrFn)(void *self, void *arg0);
typedef void (*Av1VcallVoid0Fn)(void *self);

extern Av1GameApp *av1_g_app_0042a39c;
extern Av1GameLoop *av1_g_game_00421624;
extern char *av1_g_atfile_0042a900;
extern u32 av1_g_u32_0042a3d8;
extern s32 av1_g_poweroff_tid_0042ce40;
extern s32 av1_g_main_tid_0042ce44;

extern char av1_g_boot_prefix_003e5530[];
extern u8 av1_poweroff_stack_004448a0[];
extern u8 av1_gp_00427ef0[];

extern const char av1_rodata_00412c00[];
extern const char av1_rodata_00412c20[];
extern const char av1_rodata_00412c38[];
extern const char av1_sdata_0042a908[];
extern const char av1_sdata_0042a910[];
extern const char av1_sdata_0042a918[];
extern const char av1_sdata_0042a928[];
extern const char av1_sdata_0042a938[];
extern const char av1_sdata_0042a940[];

extern void av1_ee_init_libc_00390c98(void);
extern void av1_memset_00380e38(void *dst, s32 val, u32 len);
extern void av1_printf_00381fe8(const char *fmt, ...);
extern s32 av1_strncmp_00385390(const char *a, const char *b, s32 n);
extern char *av1_strchr_0038102c(const char *s, s32 c);
extern void av1_strcpy_0038131c(char *dst, const char *src);
extern void av1_poweroff_thread_002d86a0(void *arg);
extern s32 av1_ee_CreateThread(void *param);
extern s32 av1_ee_GetThreadId(void);
extern void av1_log_002174f0(const char *fmt, ...);
extern s32 av1_ee_StartThread(s32 tid, void *arg);
extern void av1_poweroff_cb_002d8728(void *arg);
extern void av1_sub_0038ecd0(void (*cb)(void *), void *arg);
extern void av1_sif_init_rpc_0038d9b0(s32 mode);
extern void av1_sub_0036b430(s32 mode);
extern void av1_sub_0036b710(s32 mode);
extern s32 av1_sub_00390108(const char *img);
extern s32 av1_sub_003900d0(void);
extern void av1_sub_0038efe8(void);
extern void av1_sub_0038f9b8(void);
extern void av1_sub_0038fcd8(void);
extern s32 av1_strlen_00381438(const char *s);
extern s32 av1_sub_003854b0(const char *a, const char *b);
extern void *av1_mem_alloc_0021d208(s32 size);
extern void av1_strcat_00380ef8(char *dst, const char *src);
extern void av1_init_subsystems_00334120(void);
extern void av1_mem_free_0021d348(void *ptr);
extern void av1_sif_exit_rpc_0038d590(void);
extern s32 av1_ee_WakeupThread(s32 tid);
extern s32 av1_ee_SleepThread(void);

extern void *av1_sub_0021d158(s32 size);
extern void *av1_sub_002da0d8(void *arg0, void *mgr);
extern void av1_mem_mgr_unhook_0022a6d8(void *mgr, void *hook);
extern void av1_s5_002d7e10(void *self);
extern void av1_sub_0022ad08(void *mgr, void *arg1);
extern void av1_sub_0021a108(u32 val);
extern void av1_sub_0021a0d0(u32 val);
extern void av1_sub_0021a0a0(u32 val);
extern s32 av1_engine_init_display_00219c58(void);
extern s32 av1_GameApp_InitEngine_002d7da8(void *self);
extern s32 av1_engine_init_renderer_0028abd0(void);
extern void av1_engine_reset_timer_0021a168(void);

extern void av1_sn_0028af58(u32 val);
extern void av1_sn_0028af68(u32 val);
extern void av1_sn_0028af90(u32 val);
extern void av1_sn_0028afa0(u32 val);
extern void av1_sn_0028afb0(u32 val);
extern void av1_sn_0028afc8(u32 val);
extern void av1_sn_0028afd8(u32 val);
extern void av1_sn_0028afe8(u32 val);
extern void av1_sn_0028aff8(u32 val);
extern void av1_sn_0028b008(u32 val);
extern void av1_sn_0028b018(u32 val);
extern void av1_sn_0028b028(u32 val);
extern void av1_sn_0028b038(u32 val);
extern void av1_sn_0028b048(u32 val);
extern void av1_sn_0028b058(u32 val);
extern void av1_sn_0028b068(u32 val);

#if defined(__mips__)
#define AV1_LUI_LW(dst, sym) __asm__ __volatile__("lui %0, %%hi(" #sym ")\n\tlw %0, %%lo(" #sym ")(%0)" : "=r"(dst))
#else
#define AV1_LUI_LW(dst, sym) ((dst) = (sym))
#endif

void av1_clear_vec3_words(u32 *dst) {
    u32 i;
    for (i = 0; i < 3U; i++) {
        dst[i] = 0U;
    }
}

s32 av1_GameApp_Initialize_002d7690(Av1GameApp *self, const char *cmdline) {
#if defined(__mips__)
    register Av1GameLoop *g __asm__("$6");
#else
    Av1GameLoop *g;
#endif

    if (cmdline != NULL) {
        if (*cmdline == '\0') {
            g = av1_g_game_00421624;
            goto call_v14;
        }
        {
            s32 len = av1_strlen_00381438(cmdline);
            char *buf = (char *)av1_mem_alloc_0021d208(len + 1);
#if defined(__mips__)
            self->cmdline_08 = buf;
            av1_strcpy_0038131c(buf, cmdline);
#else
            self->cmdline_08 = buf;
            if (buf != NULL) {
                av1_strcpy_0038131c(buf, cmdline);
            }
#endif
        }
    }
    AV1_LUI_LW(g, av1_g_game_00421624);
call_v14:

    {
#if defined(__mips__)
        register u8 *cfg __asm__("$5") = self->config_0c;
        register const u8 *vt __asm__("$2");
        register Av1VcallRet1PtrFn fn __asm__("$3");
        __asm__ __volatile__("" : "+r"(g), "+r"(cfg) : : "memory");
        vt = g->vptr;
        fn = *(const Av1VcallRet1PtrFn *)(vt + 0x14);
        (void)fn((u8 *)g + *(const s16 *)(vt + 0x10), cfg);
#else
        const u8 *vt = g->vptr;
        s16 off10;
        Av1VcallRet1PtrFn fn;
        memcpy(&off10, vt + 0x10, sizeof(off10));
        memcpy(&fn, vt + 0x14, sizeof(fn));
        (void)fn((u8 *)g + off10, self->config_0c);
#endif
    }

    {
#if defined(__mips__)
        register void *mgr_chk __asm__("$2") = self->mem_mgr_2d4;
#else
        void *mgr_chk = self->mem_mgr_2d4;
#endif
        if (mgr_chk != NULL) {
            void *obj = av1_sub_0021d158(8);
            void *hook = av1_sub_002da0d8(obj, self->mem_mgr_2d4);
            self->mem_hook_2d8 = hook;
            av1_mem_mgr_unhook_0022a6d8(self->mem_mgr_2d4, hook);
            av1_s5_002d7e10(self);
            av1_sub_0022ad08(self->mem_mgr_2d4, self->f_70);
        }
    }

    av1_sub_0021a108(self->f_24);
    av1_sub_0021a0d0(self->f_28);
    av1_sub_0021a0a0(self->f_2c);

    if (av1_engine_init_display_00219c58() == 0) {
        return 0;
    }
    if (av1_GameApp_InitEngine_002d7da8(self) == 0) {
        return 0;
    }

    av1_sn_0028afa0(self->f_30);
    av1_sn_0028afb0(self->f_34);
    av1_sn_0028af90(self->f_38);
    av1_sn_0028afc8(self->f_3c);
    av1_sn_0028afd8(self->f_40);
    av1_sn_0028afe8(self->f_44);
    av1_sn_0028aff8(self->f_48);
    av1_sn_0028af68(self->f_50);
    av1_sn_0028af58(self->f_4c);
    av1_sn_0028b028(self->f_54);
    av1_sn_0028b008(self->f_58);
    av1_sn_0028b018(self->f_5c);
    av1_sn_0028b068(self->f_60);
    av1_sn_0028b038(self->f_64);
    av1_sn_0028b048(self->f_68);
    av1_sn_0028b058(self->f_6c);

    if (av1_engine_init_renderer_0028abd0() == 0) {
        return 0;
    }

    {
        Av1GameLoop *game2 = av1_g_game_00421624;
        const u8 *vt = game2->vptr;
#if defined(__mips__)
        if ((*(const Av1VcallRet0Fn *)(vt + 0x2c))((u8 *)game2 + *(const s16 *)(vt + 0x28)) == 0) {
            return 0;
        }
#else
        s16 off28;
        Av1VcallRet0Fn fn2c;
        memcpy(&off28, vt + 0x28, sizeof(off28));
        memcpy(&fn2c, vt + 0x2c, sizeof(fn2c));
        if (fn2c((u8 *)game2 + off28) == 0) {
            return 0;
        }
#endif
    }

    av1_g_u32_0042a3d8 = 0U;
    av1_engine_reset_timer_0021a168();
    return 1;
}

s32 av1_main_002d8000(s32 argc, char **argv) {
#if defined(__mips__)
    register Av1GameApp *app __asm__("$21");
#else
    Av1GameApp *app;
#endif
    char *cmdline;

    av1_ee_init_libc_00390c98();
#if defined(__mips__)
    av1_memset_00380e38((void *)0x70000000, 0, 0x4000U);
#endif
    app = av1_g_app_0042a39c;

    if (argc > 0) {
        av1_printf_00381fe8(av1_sdata_0042a908, argv[0]);
        if (av1_strncmp_00385390(argv[0], av1_sdata_0042a910, 7) == 0 &&
            av1_strchr_0038102c(argv[0], 0x2c) != NULL) {
#if defined(__mips__)
            register s32 comma __asm__("$3") = 0x2c;
            register char *p __asm__("$4") = argv[0];
#else
            s32 comma = 0x2c;
            char *p = argv[0];
#endif
            Av1ThreadParam param;
            while (*p++ != comma) {
            }
            *p = '\0';
            {
                const char *bp_src = av1_sdata_0042a918;
                av1_strcpy_0038131c(av1_g_boot_prefix_003e5530, bp_src);
            }
            p = argv[0];
            while (*p++ != ':') {
            }
            av1_g_atfile_0042a900 = p;
            do {
            } while ((u32)(u8)(*p++ - '0') < 10U);
            do {
            } while ((u32)(u8)(*p++ - '0') < 10U);
            do {
            } while ((u32)(u8)(*p++ - '0') < 10U);
#if defined(__mips__)
            __asm__ __volatile__(
                ".p2align 3\n"
                "1:\n\t"
                "lbu $2, 0(%0)\n\t"
                "addiu $2, $2, -0x30\n\t"
                "sltiu $2, $2, 10\n\t"
                "nop\n\tnop\n\t"
                ".set noreorder\n\t"
                "bnel $2, $0, 1b\n\t"
                "addiu %0, %0, 1\n\t"
                ".set reorder"
                : "+r"(p)
                :
                : "$2"
            );
            {
                register void (*fn)(void *) __asm__("$2") = av1_poweroff_thread_002d86a0;
                *p = '\0';
                param.entry = fn;
            }
            {
                register u8 *stk __asm__("$3") = av1_poweroff_stack_004448a0;
                register s32 sz __asm__("$5") = 0x1000;
                register u8 *gpv __asm__("$2");
                register void *arg0 __asm__("$4");
                __asm__ __volatile__("" : "+r"(stk), "+r"(sz));
                gpv = av1_gp_00427ef0;
                __asm__ __volatile__("" : "+r"(gpv));
                arg0 = &param;
                __asm__ __volatile__("" : "+r"(arg0));
                param.stack_size = sz;
                param.stack = stk;
                param.gp_reg = gpv;
                param.init_priority = 0;
                param.option = 0U;
                {
                    s32 tid1 = av1_ee_CreateThread(arg0);
                    s32 tid2;
                    av1_g_poweroff_tid_0042ce40 = tid1;
                    tid2 = av1_ee_GetThreadId();
                    {
                        s32 t1;
                        const char *fmt;
                        AV1_LUI_LW(t1, av1_g_poweroff_tid_0042ce40);
                        fmt = av1_rodata_00412c00;
                        __asm__ __volatile__("" : "+r"(fmt), "+r"(t1));
                        av1_g_main_tid_0042ce44 = tid2;
                        av1_log_002174f0(fmt, t1);
                    }
                }
            }
#else
            while ((u32)(u8)(*p - '0') < 10U) {
                p++;
            }
            *p = '\0';
            param.status = 0;
            param.entry = av1_poweroff_thread_002d86a0;
            param.stack = av1_poweroff_stack_004448a0;
            param.stack_size = 0x1000;
            param.gp_reg = av1_gp_00427ef0;
            param.init_priority = 0;
            param.current_priority = 0;
            param.attr = 0U;
            param.option = 0U;
            av1_g_poweroff_tid_0042ce40 = av1_ee_CreateThread(&param);
            av1_g_main_tid_0042ce44 = av1_ee_GetThreadId();
            av1_log_002174f0(av1_rodata_00412c00, av1_g_poweroff_tid_0042ce40);
#endif
            {
                s32 t2;
                AV1_LUI_LW(t2, av1_g_poweroff_tid_0042ce40);
                av1_ee_StartThread(t2, NULL);
            }
            av1_sub_0038ecd0(av1_poweroff_cb_002d8728, NULL);
            goto post_atfile;
        }
    }
    av1_g_atfile_0042a900 = NULL;
    {
        const char *bp_src = av1_sdata_0042a918;
        av1_strcpy_0038131c(av1_g_boot_prefix_003e5530, bp_src);
    }

post_atfile:
    av1_sif_init_rpc_0038d9b0(0);
    if (av1_g_atfile_0042a900 == NULL) {
        s32 res;

        av1_sub_0036b430(0);
        {
#if defined(__mips__)
            register Av1GameLoop *g __asm__("$5");
            register const u8 *vt __asm__("$3");
#else
            Av1GameLoop *g;
            const u8 *vt;
#endif
            s32 ok;
            AV1_LUI_LW(g, av1_g_game_00421624);
            vt = g->vptr;
#if defined(__mips__)
            ok = (*(const Av1VcallRet0Fn *)(vt + 0x1c))((u8 *)g + *(const s16 *)(vt + 0x18));
#else
            {
                s16 off18;
                Av1VcallRet0Fn fn1c;
                memcpy(&off18, vt + 0x18, sizeof(off18));
                memcpy(&fn1c, vt + 0x1c, sizeof(fn1c));
                ok = fn1c((u8 *)g + off18);
            }
#endif
            if (ok != 0) {
                av1_sub_0036b710(2);
            } else {
                av1_sub_0036b710(1);
            }
        }

        do {
            res = av1_sub_00390108(av1_rodata_00412c20);
#if defined(__mips__)
            __asm__ __volatile__("nop\n\tnop\n\tnop\n\tnop");
#endif
        } while (res == 0);
#if defined(__mips__)
        __asm__ __volatile__(".p2align 3");
#endif
        do {
            res = av1_sub_003900d0();
#if defined(__mips__)
            __asm__ __volatile__("nop\n\tnop\n\tnop\n\tnop");
#endif
        } while (res == 0);

        av1_sif_init_rpc_0038d9b0(0);
        av1_sub_0036b430(0);
        {
#if defined(__mips__)
            register Av1GameLoop *g __asm__("$5");
            register const u8 *vt __asm__("$3");
#else
            Av1GameLoop *g;
            const u8 *vt;
#endif
            s32 ok;
            AV1_LUI_LW(g, av1_g_game_00421624);
            vt = g->vptr;
#if defined(__mips__)
            ok = (*(const Av1VcallRet0Fn *)(vt + 0x1c))((u8 *)g + *(const s16 *)(vt + 0x18));
#else
            {
                s16 off18;
                Av1VcallRet0Fn fn1c;
                memcpy(&off18, vt + 0x18, sizeof(off18));
                memcpy(&fn1c, vt + 0x1c, sizeof(fn1c));
                ok = fn1c((u8 *)g + off18);
            }
#endif
            if (ok != 0) {
                av1_sub_0036b710(2);
            } else {
                av1_sub_0036b710(1);
            }
        }

        av1_sub_0038efe8();
        av1_sif_init_rpc_0038d9b0(0);
        av1_sub_0038f9b8();
        av1_sub_0038fcd8();
    }

    {
#if defined(__mips__)
        register s32 total_len __asm__("$16") = 0;
#else
        s32 total_len = 0;
#endif
        s32 i;
        s32 alloc_len;
        for (i = 1; i < argc; i++) {
            total_len += 1;
            total_len += av1_strlen_00381438(argv[i]);
        }
        alloc_len = total_len + 1;

        for (i = 0; i < argc; i++) {
            av1_log_002174f0(av1_sdata_0042a928, i, argv[i]);
        }

        if (argc == 2) {
            if (av1_sub_003854b0(argv[1], av1_sdata_0042a938) != 0) {
                argc = 1;
            }
        }

        cmdline = (char *)av1_mem_alloc_0021d208(alloc_len);
#if defined(__mips__)
        *cmdline = '\0';
        for (i = 1; i < argc; i++) {
            av1_strcat_00380ef8(cmdline, argv[i]);
            if (i != argc - 1) {
                av1_strcat_00380ef8(cmdline, av1_sdata_0042a940);
            }
        }
#else
        if (cmdline != NULL) {
            *cmdline = '\0';
            for (i = 1; i < argc; i++) {
                av1_strcat_00380ef8(cmdline, argv[i]);
                if (i != argc - 1) {
                    av1_strcat_00380ef8(cmdline, av1_sdata_0042a940);
                }
            }
        }
#endif
    }

    av1_init_subsystems_00334120();
    av1_log_002174f0(av1_rodata_00412c38, cmdline);

    {
        const u8 *vptr = app->vptr;
#if defined(__mips__)
        (void)(*(const Av1VcallRet1PtrFn *)(vptr + 0x14))((u8 *)app + *(const s16 *)(vptr + 0x10), cmdline);
#else
        s16 off10;
        Av1VcallRet1PtrFn fn14;
        memcpy(&off10, vptr + 0x10, sizeof(off10));
        memcpy(&fn14, vptr + 0x14, sizeof(fn14));
        (void)fn14((u8 *)app + off10, cmdline);
#endif
    }

    if (cmdline != NULL) {
        av1_mem_free_0021d348(cmdline);
    }

    goto chk_quit;
run_loop:
    {
        const u8 *vptr = app->vptr;
#if defined(__mips__)
        (*(const Av1VcallVoid0Fn *)(vptr + 0x24))((u8 *)app + *(const s16 *)(vptr + 0x20));
#else
        s16 off20;
        Av1VcallVoid0Fn fn24;
        memcpy(&off20, vptr + 0x20, sizeof(off20));
        memcpy(&fn24, vptr + 0x24, sizeof(fn24));
        fn24((u8 *)app + off20);
#endif
    }
chk_quit:
    {
        u32 q = app->quit;
        if ((q ^ 1U) != 0U) {
            goto run_loop;
        }
    }

    {
        const u8 *vptr = app->vptr;
#if defined(__mips__)
        (*(const Av1VcallVoid0Fn *)(vptr + 0x1c))((u8 *)app + *(const s16 *)(vptr + 0x18));
#else
        s16 off18;
        Av1VcallVoid0Fn fn1c;
        memcpy(&off18, vptr + 0x18, sizeof(off18));
        memcpy(&fn1c, vptr + 0x1c, sizeof(fn1c));
        fn1c((u8 *)app + off18);
#endif
    }

    av1_sif_exit_rpc_0038d590();

    if (av1_g_atfile_0042a900 != NULL) {
        av1_ee_WakeupThread(av1_g_poweroff_tid_0042ce40);
        av1_ee_SleepThread();
    }

    return 0;
}
