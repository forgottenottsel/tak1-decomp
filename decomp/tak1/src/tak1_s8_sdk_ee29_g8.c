#include "ps2_types.h"

#if !defined(__mips__)
#include <stdarg.h>
#endif

/* Tak 1 (SLUS-20519) Sprint 8 Sony SDK Unit (ee-gcc -O2 -G8):
 * ee-gcc -O2 -G8 -fno-common -mips3 -mcpu=r5900 -mabi=eabi -ffunction-sections
 */

extern void av1_s8as_0038cc58(const char *fmt, void *ap);

/* 0x00375048 (40 B): set state = 2 and flag = 1 */
void av1_s8as_00375048(u8 *s)
{
#if defined(__mips__)
    if (*(u32 *)(s + 8) != 2U) {
        u32 v = *(u32 *)(s + 0x118);
        *(u32 *)(s + 8) = 2U;
        *(u32 *)(s + 0xac) = v;
    }
    *(u32 *)(s + 0x820) = 1U;
#else
    (void)s;
#endif
}

/* 0x0038d220 (56 B): printf wrapper calling 0x0038cc58 */
void av1_s8as_0038d220(const char *fmt, ...)
{
#if defined(__mips__)
    void *ap = (void *)((u8 *)__builtin_next_arg(fmt) - 56);
    av1_s8as_0038cc58(fmt, ap);
#else
    va_list ap;
    va_start(ap, fmt);
    av1_s8as_0038cc58(fmt, &ap);
    va_end(ap);
#endif
}
