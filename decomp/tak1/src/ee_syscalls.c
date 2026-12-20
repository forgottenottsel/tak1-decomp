#include "ps2_types.h"

/* Byte-matched PS2 EE kernel syscall stubs for Tak 1 (SLUS-20519, 0x0038b050..0x0038b870).
 * All functions use the av1_ee_ prefix to avoid Win32/POSIX symbol collisions.
 */

#if defined(__mips__)
#define AV1_SYSCALL_VOID_1(fn, sysno, t0, p0) \
    void fn(t0 p0) { \
        (void)(p0); \
        __asm__ __volatile__("addiu $3, $0, " #sysno "\n\tsyscall" : : : "$3"); \
    }

#define AV1_SYSCALL_VOID_0(fn, sysno) \
    void fn(void) { \
        __asm__ __volatile__("addiu $3, $0, " #sysno "\n\tsyscall" : : : "$3"); \
    }

#define AV1_SYSCALL_VOID_3(fn, sysno, t0, p0, t1, p1, t2, p2) \
    void fn(t0 p0, t1 p1, t2 p2) { \
        (void)(p0); (void)(p1); (void)(p2); \
        __asm__ __volatile__("addiu $3, $0, " #sysno "\n\tsyscall" : : : "$3"); \
    }

#define AV1_SYSCALL_VOID_4(fn, sysno, t0, p0, t1, p1, t2, p2, t3, p3) \
    void fn(t0 p0, t1 p1, t2 p2, t3 p3) { \
        (void)(p0); (void)(p1); (void)(p2); (void)(p3); \
        __asm__ __volatile__("addiu $3, $0, " #sysno "\n\tsyscall" : : : "$3"); \
    }

#define AV1_SYSCALL_RET_0(ret_t, fn, sysno) \
    ret_t fn(void) { \
        register ret_t r __asm__("$2"); \
        __asm__ __volatile__("addiu $3, $0, " #sysno "\n\tsyscall" : "=r"(r) : : "$3"); \
        return r; \
    }

#define AV1_SYSCALL_RET_1(ret_t, fn, sysno, t0, p0) \
    ret_t fn(t0 p0) { \
        register ret_t r __asm__("$2"); \
        (void)(p0); \
        __asm__ __volatile__("addiu $3, $0, " #sysno "\n\tsyscall" : "=r"(r) : : "$3"); \
        return r; \
    }

#define AV1_SYSCALL_RET_2(ret_t, fn, sysno, t0, p0, t1, p1) \
    ret_t fn(t0 p0, t1 p1) { \
        register ret_t r __asm__("$2"); \
        (void)(p0); (void)(p1); \
        __asm__ __volatile__("addiu $3, $0, " #sysno "\n\tsyscall" : "=r"(r) : : "$3"); \
        return r; \
    }

#define AV1_SYSCALL_RET_4(ret_t, fn, sysno, t0, p0, t1, p1, t2, p2, t3, p3) \
    ret_t fn(t0 p0, t1 p1, t2 p2, t3 p3) { \
        register ret_t r __asm__("$2"); \
        (void)(p0); (void)(p1); (void)(p2); (void)(p3); \
        __asm__ __volatile__("addiu $3, $0, " #sysno "\n\tsyscall" : "=r"(r) : : "$3"); \
        return r; \
    }

#define AV1_SYSCALL_RET_5(ret_t, fn, sysno, t0, p0, t1, p1, t2, p2, t3, p3, t4, p4) \
    ret_t fn(t0 p0, t1 p1, t2 p2, t3 p3, t4 p4) { \
        register ret_t r __asm__("$2"); \
        (void)(p0); (void)(p1); (void)(p2); (void)(p3); (void)(p4); \
        __asm__ __volatile__("addiu $3, $0, " #sysno "\n\tsyscall" : "=r"(r) : : "$3"); \
        return r; \
    }
#else
#define AV1_SYSCALL_VOID_0(fn, sysno) \
    void fn(void) {}

#define AV1_SYSCALL_VOID_1(fn, sysno, t0, p0) \
    void fn(t0 p0) { (void)(p0); }

#define AV1_SYSCALL_VOID_3(fn, sysno, t0, p0, t1, p1, t2, p2) \
    void fn(t0 p0, t1 p1, t2 p2) { (void)(p0); (void)(p1); (void)(p2); }

#define AV1_SYSCALL_VOID_4(fn, sysno, t0, p0, t1, p1, t2, p2, t3, p3) \
    void fn(t0 p0, t1 p1, t2 p2, t3 p3) { (void)(p0); (void)(p1); (void)(p2); (void)(p3); }

#define AV1_SYSCALL_RET_0(ret_t, fn, sysno) \
    ret_t fn(void) { return (ret_t)0; }

#define AV1_SYSCALL_RET_1(ret_t, fn, sysno, t0, p0) \
    ret_t fn(t0 p0) { (void)(p0); return (ret_t)0; }

#define AV1_SYSCALL_RET_2(ret_t, fn, sysno, t0, p0, t1, p1) \
    ret_t fn(t0 p0, t1 p1) { (void)(p0); (void)(p1); return (ret_t)0; }

#define AV1_SYSCALL_RET_4(ret_t, fn, sysno, t0, p0, t1, p1, t2, p2, t3, p3) \
    ret_t fn(t0 p0, t1 p1, t2 p2, t3 p3) { (void)(p0); (void)(p1); (void)(p2); (void)(p3); return (ret_t)0; }

#define AV1_SYSCALL_RET_5(ret_t, fn, sysno, t0, p0, t1, p1, t2, p2, t3, p3, t4, p4) \
    ret_t fn(t0 p0, t1 p1, t2 p2, t3 p3, t4 p4) { (void)(p0); (void)(p1); (void)(p2); (void)(p3); (void)(p4); return (ret_t)0; }
#endif

AV1_SYSCALL_VOID_1(av1_ee_ResetEE, 1, u32, init_bitfield)
AV1_SYSCALL_VOID_3(av1_ee_SetGsCrt, 2, s16, interlace, s16, mode, s16, field)
AV1_SYSCALL_VOID_1(av1_ee_Exit, 4, s32, exit_code)
AV1_SYSCALL_VOID_3(av1_ee_LoadExecPS2, 6, const char *, filename, s32, argc, char **, argv)
AV1_SYSCALL_VOID_4(av1_ee_ExecPS2, 7, void *, entry, void *, gp, s32, argc, char **, argv)

AV1_SYSCALL_RET_4(s32, av1_ee_AddIntcHandler, 16, s32, cause, void *, handler, s32, next, void *, arg)
AV1_SYSCALL_RET_4(s32, av1_ee_AddIntcHandler2, 16, s32, cause, void *, handler, s32, next, void *, arg)
AV1_SYSCALL_RET_2(s32, av1_ee_RemoveIntcHandler, 17, s32, cause, s32, handler_id)
AV1_SYSCALL_RET_4(s32, av1_ee_AddDmacHandler, 18, s32, channel, void *, handler, s32, next, void *, arg)
AV1_SYSCALL_RET_4(s32, av1_ee_AddDmacHandler2, 18, s32, channel, void *, handler, s32, next, void *, arg)
AV1_SYSCALL_RET_2(s32, av1_ee_RemoveDmacHandler, 19, s32, channel, s32, handler_id)
AV1_SYSCALL_RET_1(s32, av1_ee_EnableIntc, 20, s32, cause)
AV1_SYSCALL_RET_1(s32, av1_ee_DisableIntc, 21, s32, cause)
AV1_SYSCALL_RET_1(s32, av1_ee_EnableDmac, 22, s32, channel)
AV1_SYSCALL_RET_1(s32, av1_ee_DisableDmac, 23, s32, channel)

AV1_SYSCALL_RET_1(s32, av1_ee_CreateThread, 32, void *, param)
AV1_SYSCALL_RET_1(s32, av1_ee_DeleteThread, 33, s32, thread_id)
AV1_SYSCALL_RET_2(s32, av1_ee_StartThread, 34, s32, thread_id, void *, arg)
AV1_SYSCALL_VOID_0(av1_ee_ExitThread, 35)
AV1_SYSCALL_VOID_0(av1_ee_ExitDeleteThread, 36)
AV1_SYSCALL_RET_1(s32, av1_ee_TerminateThread, 37, s32, thread_id)
AV1_SYSCALL_RET_2(s32, av1_ee_ChangeThreadPriority, 41, s32, thread_id, s32, priority)
AV1_SYSCALL_RET_1(s32, av1_ee_RotateThreadReadyQueue, 43, s32, priority)
AV1_SYSCALL_RET_0(s32, av1_ee_GetThreadId, 47)
AV1_SYSCALL_RET_2(s32, av1_ee_ReferThreadStatus, 48, s32, thread_id, void *, status)
AV1_SYSCALL_RET_0(s32, av1_ee_SleepThread, 50)
AV1_SYSCALL_RET_1(s32, av1_ee_WakeupThread, 51, s32, thread_id)
AV1_SYSCALL_RET_1(s32, av1_ee_CancelWakeupThread, 53, s32, thread_id)

AV1_SYSCALL_RET_5(void *, av1_ee_InitMainThread, 60, u32, gp, void *, stack, s32, stack_size, const char *, args, s32, root)
AV1_SYSCALL_RET_2(void *, av1_ee_InitHeap, 61, void *, heap, s32, heap_size)
AV1_SYSCALL_RET_0(void *, av1_ee_EndOfHeap, 62)

AV1_SYSCALL_RET_1(s32, av1_ee_CreateSema, 64, void *, param)
AV1_SYSCALL_RET_1(s32, av1_ee_DeleteSema, 65, s32, sema_id)
AV1_SYSCALL_RET_1(s32, av1_ee_SignalSema, 66, s32, sema_id)
AV1_SYSCALL_RET_1(s32, av1_ee_WaitSema, 68, s32, sema_id)
AV1_SYSCALL_RET_1(s32, av1_ee_PollSema, 69, s32, sema_id)
AV1_SYSCALL_RET_2(s32, av1_ee_ReferSemaStatus, 71, s32, sema_id, void *, status)

AV1_SYSCALL_VOID_1(av1_ee_FlushCache, 100, s32, mode)
AV1_SYSCALL_RET_0(u64, av1_ee_GsGetIMR, 112)
AV1_SYSCALL_RET_1(u64, av1_ee_GsPutIMR, 113, u64, imr)
AV1_SYSCALL_RET_2(u32, av1_ee_SifSetDma, 119, void *, sdd, s32, len)
AV1_SYSCALL_VOID_0(av1_ee_SifSetDChain, 120)
AV1_SYSCALL_RET_2(s32, av1_ee_SifSetReg, 121, u32, reg_num, s32, val)
AV1_SYSCALL_RET_1(s32, av1_ee_SifGetReg, 122, u32, reg_num)

/* Remaining 104 PS2 EE kernel & interrupt-context syscall stubs (0x0038b040..0x0038b990). */
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b040, 0, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b070, 3, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b090, 5, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b0c0, 8, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b0d0, 9, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b0e0, 10, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b0f0, 11, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b100, 12, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b110, 13, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b120, 14, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b130, 15, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b1e0, 252, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b1f0, 253, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b200, -26, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b210, -27, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b220, -28, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b230, -29, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b240, -254, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b250, -255, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b2c0, -38, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b2d0, 39, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b2e0, 40, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b300, -42, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b320, -44, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b330, 45, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b340, -46, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b370, -49, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b3a0, -52, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b3c0, -54, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b3d0, 55, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b3e0, -56, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b3f0, 57, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b400, -58, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b410, 59, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b450, 63, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b490, -67, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b4c0, -70, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b4e0, -72, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b4f0, 73, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b500, 74, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b510, 75, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b520, 76, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b530, 77, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b540, 78, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b550, 79, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b560, 80, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b570, 81, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b580, 82, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b590, -83, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b5a0, 84, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b5b0, -85, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b5c0, 86, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b5d0, 87, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b5e0, -88, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b5f0, 89, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b600, -90, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b610, 91, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b620, 92, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b630, -92, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b640, 93, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b650, -93, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b660, 94, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b670, -94, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b680, 95, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b690, -95, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b6a0, 96, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b6b0, 97, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b6c0, 98, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b6d0, 99, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b6f0, 102, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b700, -103, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b710, -104, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b720, -106, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b730, 107, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b740, 108, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b750, 109, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b760, 110, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b770, 111, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b790, -112, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b7b0, -113, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b7c0, 114, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b7d0, 115, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b7e0, 116, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b7f0, 117, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b800, 118, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b810, -118, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b830, -119, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b850, -120, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b880, 123, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b890, 124, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b8a0, 125, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b8b0, 126, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b8c0, 127, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038b8d0, 130, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038bff8, 116, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038c008, 90, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_0038c050, 91, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_003902f8, 131, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_00390348, 116, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_003903a0, 116, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_003903b0, 90, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_003903f8, 91, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_003906f8, 90, s32, a0, s32, a1, s32, a2, s32, a3)
AV1_SYSCALL_RET_4(s32, av1_ee_sys_00390740, 91, s32, a0, s32, a1, s32, a2, s32, a3)
