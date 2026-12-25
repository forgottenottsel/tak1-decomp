#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern void av1_fn_00221428(void);
extern s32 av1_fn_0036aca8(void *disc_file, const char *name);
}

/* What the disc library fills in for a file. */
struct DiscFile {
    u8 bytes[0x24];
} __attribute__((aligned(16)));

/* Whether a file is on the disc ("cdrom0:" before the name is skipped). */
extern "C" bool func_0021B438(const char *name) {
    DiscFile file;
    av1_fn_00221428();
    return av1_fn_0036aca8(&file, name + 7) != 0;
}
