#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042d230[2]; /* the table of address ranges and the references into them */
extern s32 av1_fn_0037c2d0(void *table, s32 low, s32 high); /* adds a range */
extern s32 av1_fn_0037c3d8(void *table, u32 address); /* adds a reference to an entry of a range */

/* The programs, one after the other. Each has labels of its own for its start, the place where drawing enters it, and its end;
 * the entry of the last but one is also its start. */
extern const u8 program_003c3fc0[];
extern const u8 program_end_003c4700[];
extern const u8 program_003c4700[];
extern const u8 entry_003c5690[];
extern const u8 program_end_003c5950[];
extern const u8 program_003c5950[];
extern const u8 entry_003c68d8[];
extern const u8 program_end_003c6df0[];
extern const u8 program_003c6df0[];
extern const u8 entry_003c7da0[];
extern const u8 program_end_003c80c0[];
extern const u8 program_003c80c0[];
extern const u8 entry_003c9070[];
extern const u8 program_end_003c95f0[];
extern const u8 program_003c95f0[];
extern const u8 entry_003ca580[];
extern const u8 program_end_003ca880[];
extern const u8 program_003ca880[];
extern const u8 entry_003cb830[];
extern const u8 program_end_003cbb20[];
extern const u8 program_003cbb20[];
extern const u8 entry_003ccab0[];
extern const u8 program_end_003cce20[];
extern const u8 program_003cce20[];
extern const u8 entry_003cdda8[];
extern const u8 program_end_003ce370[];
extern const u8 program_003ce370[];
extern const u8 entry_003cf320[];
extern const u8 program_end_003cf6e0[];
extern const u8 program_003cf6e0[];
extern const u8 entry_003d0690[];
extern const u8 program_end_003d0cb0[];
extern const u8 program_003d0cb0[];
extern const u8 entry_003d1c40[];
extern const u8 program_end_003d1fe0[];
extern const u8 program_003d1fe0[];
extern const u8 entry_003d2f90[];
extern const u8 program_end_003d3330[];
extern const u8 program_003d3330[];
extern const u8 entry_003d3330[];
extern const u8 program_end_003d4770[];
extern const u8 program_003d4770[];
extern const u8 entry_003d5738[];
extern const u8 program_end_003d59c0[];

extern s32 av1_gp_0042d1bc;
extern s32 av1_gp_0042d1c0;
extern s32 av1_gp_0042d1c4;
extern s32 av1_gp_0042d1c8;
extern s32 av1_gp_0042d1cc;
extern s32 av1_gp_0042d1d0;
extern s32 av1_gp_0042d1d4;
extern s32 av1_gp_0042d1d8;
extern s32 av1_gp_0042d1dc;
extern s32 av1_gp_0042d1e0;
extern s32 av1_gp_0042d1e4;
extern s32 av1_gp_0042d1e8;
extern s32 av1_gp_0042d1ec;
extern s32 av1_gp_0042d1f0;
extern s32 av1_gp_0042d1f4;
extern s32 av1_gp_0042d1f8;
extern s32 av1_gp_0042d1fc;
extern s32 av1_gp_0042d200;
extern s32 av1_gp_0042d204;
extern s32 av1_gp_0042d208;
extern s32 av1_gp_0042d20c;
extern s32 av1_gp_0042d210;
extern s32 av1_gp_0042d214;
extern s32 av1_gp_0042d218;
extern s32 av1_gp_0042d21c;
extern s32 av1_gp_0042d220;
extern s32 av1_gp_0042d224;
extern s32 av1_gp_0042d228;
extern s32 av1_gp_0042d22c;

/* Register the memory of a program, and a place in it to start at. */
static __inline__ s32 add_range(const u8 *low, const u8 *high) { return av1_fn_0037c2d0(av1_g_0042d230, PS2_ADDR(low), PS2_ADDR(high)); }
static __inline__ s32 entry_at(const u8 *address) { return av1_fn_0037c3d8(av1_g_0042d230, (u32)PS2_ADDR(address)); }

/* Start-up of a file's global objects: the programs of the second vector unit and their entry points. gcc wrote the
 * original itself, from the initialisers of the globals in a C++ file. */
void func_0037AEE8(s32 initialize, s32 priority) {
    if (priority == 0xffff && initialize) {
        av1_gp_0042d1bc = add_range(program_003c3fc0, program_end_003c4700);
        av1_gp_0042d1c0 = add_range(program_003c4700, program_end_003c5950);
        av1_gp_0042d1c4 = add_range(program_003c5950, program_end_003c6df0);
        av1_gp_0042d1c8 = add_range(program_003c80c0, program_end_003c95f0);
        av1_gp_0042d1cc = add_range(program_003cf6e0, program_end_003d0cb0);
        av1_gp_0042d1d0 = add_range(program_003c95f0, program_end_003ca880);
        av1_gp_0042d1d4 = add_range(program_003ca880, program_end_003cbb20);
        av1_gp_0042d1d8 = add_range(program_003c6df0, program_end_003c80c0);
        av1_gp_0042d1dc = add_range(program_003d4770, program_end_003d59c0);
        av1_gp_0042d1e0 = add_range(program_003cbb20, program_end_003cce20);
        av1_gp_0042d1e4 = add_range(program_003cce20, program_end_003ce370);
        av1_gp_0042d1e8 = add_range(program_003d0cb0, program_end_003d1fe0);
        av1_gp_0042d1ec = add_range(program_003d1fe0, program_end_003d3330);
        av1_gp_0042d1f0 = add_range(program_003ce370, program_end_003cf6e0);
        av1_gp_0042d1f4 = add_range(program_003d3330, program_end_003d4770);
        av1_gp_0042d1f8 = entry_at(entry_003c5690);
        av1_gp_0042d1fc = entry_at(entry_003c68d8);
        av1_gp_0042d200 = entry_at(entry_003cdda8);
        av1_gp_0042d204 = entry_at(entry_003c9070);
        av1_gp_0042d208 = entry_at(entry_003d0690);
        av1_gp_0042d20c = entry_at(entry_003cb830);
        av1_gp_0042d210 = entry_at(entry_003ca580);
        av1_gp_0042d214 = entry_at(entry_003c7da0);
        av1_gp_0042d218 = entry_at(entry_003d5738);
        av1_gp_0042d21c = entry_at(entry_003ccab0);
        av1_gp_0042d220 = entry_at(entry_003d1c40);
        av1_gp_0042d224 = entry_at(entry_003d2f90);
        av1_gp_0042d228 = entry_at(entry_003cf320);
        av1_gp_0042d22c = entry_at(entry_003d3330);
    }
}
