/* src/include/tlg_game_filedata00d44b30.h: a file's bytes as loaded, the
 * registered "data" of SkeletonDataBind, PhysicsRawData and
 * MultipleAnimationDataBind (+0x28, kind 11) (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_FILEDATA00D44B30_H
#define TLG_GAME_FILEDATA00D44B30_H

#include "tlg_types.h"
#include "tlg_game_buffer00d650e0.h"
#include "tlg_game_jsunknown.h"

static const u32 kDataMagic = 0x54414443; /* derived name: "CDAT" */

/* derived names: the header of a buffer's file: its magic "CDAT", the
 * buffer's flags (the usage in bits 0 and 1, the bind flags from bit 2,
 * the CPU's access from bit 10, the misc flags from bit 12), the stride of
 * an element and the bytes that follow */
struct DataHeader00d44b30 { /* derived name */

    DataHeader00d44b30() : magic(kDataMagic), flags(0), stride(0), size(0) {}

    u32 magic;  /* +0x0 */
    u32 flags;  /* +0x4 */
    u32 stride; /* +0x8 */
    u32 size;   /* +0xc */
};

/* derived names: a file's bytes as loaded (FUN_00d44b30): a block (the
 * buffer it is derived from, its header in the base's tail padding), the
 * header read from the file, and the buffer made from it; empty when
 * constructed (FUN_00d48ef0: the header 0xd49017, the buffer 0xd49021, then
 * the block's fields 0xd49029 / 0xd4902f, after the members) */
struct FileData00d44b30 : Buffer00d650e0 { /* derived name */

    FileData00d44b30() : buffer(0)
    {
        block = 0;
        count = 0;
        flags = 0;
        unknown10 = 0;
    }

    DataHeader00d44b30 header; /* +0x14 */
    u8 unknown24[0x4];         /* +0x24 */
    JsUnknown *buffer;         /* +0x28 */
};

#endif
