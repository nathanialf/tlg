/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_record00c71690.h"
#include "tlg_game_save05938c40.h"
#include "tlg_game_textbuffer00d705f0.h"
#include "tlg_libc.h"

/* derived names: an object saved at a place in the record's image: written as
 * a binary object file, its head and its body made one, behind a word that
 * holds the kind (the top byte) and the file's size, then the whole image
 * written to the user's save memory. Nothing is saved while the game's word
 * at +0xf38 is 1, which counts as done; without an object the answer is 0,
 * else FUN_00c747e0's. Called by FUN_00a26000, FUN_00a26130, FUN_00a26540
 * and FUN_00a26680, under the record's lock. */
int FUN_00a26280(Object016b1c18 *record, Object016b9108 *data, int kind, u32 offset)
{
    if (D_5938c40->unknownf38 == 1)
        return 1;
    if (!data)
        return 0;
    Record00c71690 objects;
    TextBuffer00d705f0 head;
    TextBuffer00d705f0 body;
    const int written = FUN_00c747e0(&objects, data, &head, &body);
    head.FUN_00d70520(body.bytes(), body.size());
    *reinterpret_cast<u32 *>(static_cast<u8 *>(record->block40.get()) + offset) =
        kind << 24 | head.size();
    memcpy(static_cast<u8 *>(record->block40.get()) + offset + sizeof(u32), head.bytes(),
           head.size());
    FUN_00d45b60(D_5938c40->unknownf50, record->block40.get());
    record->syncDelay = 0.5f;
    return written;
}
