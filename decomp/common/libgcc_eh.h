#ifndef OPENTAK_LIBGCC_EH_H
#define OPENTAK_LIBGCC_EH_H

/* Clean-room DWARF LEB128 exception-table decoder declarations. */

#include "ps2_types.h"

const u8 *opentak_decode_uleb128(const u8 *p, u32 *out_val);
const u8 *opentak_decode_sleb128(const u8 *p, s32 *out_val);

#endif /* OPENTAK_LIBGCC_EH_H */
