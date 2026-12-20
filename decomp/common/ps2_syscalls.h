#ifndef OPENTAK_PS2_SYSCALLS_H
#define OPENTAK_PS2_SYSCALLS_H

/* Clean-room PlayStation 2 EE kernel syscall IDs and C prototypes. */

#include "ps2_types.h"

#define EE_SYS_RESET_EE             0x01
#define EE_SYS_SET_GS_CRT           0x02
#define EE_SYS_EXIT                 0x04
#define EE_SYS_LOAD_EXEC_PS2        0x06
#define EE_SYS_EXEC_PS2             0x07
#define EE_SYS_ADD_INTC_HANDLER     0x10
#define EE_SYS_REMOVE_INTC_HANDLER  0x11
#define EE_SYS_ADD_DMAC_HANDLER     0x12
#define EE_SYS_REMOVE_DMAC_HANDLER  0x13
#define EE_SYS_ENABLE_INTC          0x14
#define EE_SYS_DISABLE_INTC         0x15
#define EE_SYS_ENABLE_DMAC          0x16
#define EE_SYS_DISABLE_DMAC         0x17
#define EE_SYS_CREATE_THREAD        0x20
#define EE_SYS_DELETE_THREAD        0x21
#define EE_SYS_START_THREAD         0x22
#define EE_SYS_EXIT_THREAD          0x23
#define EE_SYS_GET_THREAD_ID        0x2F
#define EE_SYS_CREATE_SEMA          0x40
#define EE_SYS_DELETE_SEMA          0x41
#define EE_SYS_SIGNAL_SEMA          0x42
#define EE_SYS_WAIT_SEMA            0x44
#define EE_SYS_SETUP_THREAD         0x3C
#define EE_SYS_SETUP_HEAP           0x3D
#define EE_SYS_END_OF_HEAP          0x3E
#define EE_SYS_FLUSH_CACHE          0x64
#define EE_SYS_GS_GET_IMR           0x70
#define EE_SYS_GS_PUT_IMR           0x71
#define EE_SYS_SET_VSYNC_FLAG       0x73
#define EE_SYS_SIF_DMA_STAT         0x76
#define EE_SYS_SIF_SET_DMA          0x77
#define EE_SYS_SIF_SET_DCHAIN       0x78
#define EE_SYS_SIF_SET_REG          0x79
#define EE_SYS_SIF_GET_REG          0x7A

void ee_reset(s32 mode);
void ee_set_gs_crt(s16 interlace, s16 mode, s16 field);
void ee_exit(s32 status);
void ee_flush_cache(s32 mode);
s32  ee_get_thread_id(void);

#endif /* OPENTAK_PS2_SYSCALLS_H */
