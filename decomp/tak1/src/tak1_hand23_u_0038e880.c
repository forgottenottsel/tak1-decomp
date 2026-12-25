/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* What the file server sends back. */
typedef struct {
    s32 sema;            /* 0x00: of who waits; negative when nobody does */
    s32 command;         /* 0x04 */
    s32 result;          /* 0x08: address for the result, and its size */
    s32 result_size;     /* 0x0c */
    u8 value[4];         /* 0x10 */
    u8 data[0x410];      /* 0x14: depends on the command */
} Answer;

/* The bytes of a read that do not fill a cache line, at both ends. */
typedef struct {
    s32 first_size;      /* 0x00 */
    s32 last_size;       /* 0x04 */
    s32 first_to;        /* 0x08: address */
    s32 last_to;         /* 0x0c: address */
    u8 first[64];        /* 0x10 */
    u8 last[64];         /* 0x50 */
} LooseBytes;

extern u8 av1_g_0045ce80[]; /* the answer */
extern volatile s32 av1_g_003eb4c0[]; /* semaphores of requests nobody waits for, -1 for none; also changed by the interrupt */
extern void *av1_fn_00380c84(void *to, const void *from, u32 size); /* memcpy */
extern s32 av1_fn_0038b490(s32 sema); /* wakes who waits, from an interrupt */

#define ANSWER ((Answer *)(void *)av1_g_0045ce80)
#define UNCACHED(at) PS2_PTR(PS2_ADDR(at) | 0x20000000)
enum { READ = 2, READ_DIRECTORY = 11, GET_STATUS = 12, CONTROL = 23, CONTROL_DEVICE = 25, READ_LINK = 26 };
enum { ENTRY_SIZE = 0x144, STATUS_SIZE = 0x40, MOST_DATA = 0x400, MOST_UNWAITED = 32 };

/* Called when the file server has finished a request: copies what it sent to its place and wakes who waits for it. */
void func_0038E880(void *packet, void *argument) {
    s32 sema, command, result, result_size, to, size, i;
    LooseBytes *loose;
    (void)packet;
    (void)argument;

    __builtin_memcpy(&sema, UNCACHED(&ANSWER->sema), 4);
    __builtin_memcpy(&command, UNCACHED(&ANSWER->command), 4);
    __builtin_memcpy(&result, UNCACHED(&ANSWER->result), 4);
    __builtin_memcpy(&result_size, UNCACHED(&ANSWER->result_size), 4);
    if (sema >= 0) av1_fn_00380c84(PS2_PTR(result), UNCACHED(ANSWER->value), (u32)result_size);

    switch (command) {
    case READ:
        loose = (LooseBytes *)UNCACHED(ANSWER->data);
        if (loose->first_size > 0) {
            u8 *bytes = (u8 *)PS2_PTR(loose->first_to);
            for (i = 0; i < loose->first_size; i++) bytes[i] = loose->first[i];
        }
        if (loose->last_size > 0) {
            u8 *bytes = (u8 *)PS2_PTR(loose->last_to);
            for (i = 0; i < loose->last_size; i++) bytes[i] = loose->last[i];
        }
        break;
    case READ_DIRECTORY:
        __builtin_memcpy(&to, UNCACHED(ANSWER->data), 4);
        __builtin_memcpy(PS2_PTR(to), UNCACHED(ANSWER->data + 4), ENTRY_SIZE);
        break;
    case GET_STATUS:
        __builtin_memcpy(&to, UNCACHED(ANSWER->data), 4);
        __builtin_memcpy(PS2_PTR(to), UNCACHED(ANSWER->data + 4), STATUS_SIZE);
        break;
    case CONTROL:
    case CONTROL_DEVICE:
    case READ_LINK:
        __builtin_memcpy(&to, UNCACHED(ANSWER->data), 4);
        __builtin_memcpy(&size, UNCACHED(ANSWER->data + 4), 4);
        if ((u32)size > MOST_DATA) size = MOST_DATA;
        av1_fn_00380c84(PS2_PTR(to), UNCACHED(ANSWER->data + 8), (u32)size);
        break;
    }

    if (sema < 0) {
        sema = -sema;
        for (i = 0; i < MOST_UNWAITED; i++) {
            if (av1_g_003eb4c0[i] == sema) {
                av1_g_003eb4c0[i] = -1;
                break;
            }
        }
    } else {
        av1_fn_0038b490(sema);
    }
}
