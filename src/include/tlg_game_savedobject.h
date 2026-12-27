/* src/include/tlg_game_savedobject.h: an object read back from the save
 * record's image (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_SAVEDOBJECT_H
#define TLG_GAME_SAVEDOBJECT_H

#include "tlg_game_object016b1c18.h"
#include "tlg_game_record00c71690.h"

/* derived names: the object FUN_00a26280 saved at a place in the record's
 * image: a word that holds the kind (the top byte) and the file's size, then
 * the file; null where the word names another kind or the file is not read.
 * In line in FUN_00a26970 (0xa26a71 to 0xa26acd, kind 3 at 0x12000) and in
 * FUN_00a267c0 (kind 1 at 0x42000). */
inline Object016b9108 *readSavedObject(Object016b1c18 *record, u32 kind,
                                       u32 offset) /* derived name */
{
    const u32 header =
        *reinterpret_cast<const u32 *>(static_cast<const u8 *>(record->block40.get()) + offset);
    if (header >> 24 != kind)
        return nullptr;
    const u32 size = header & 0xffffff;
    Record00c71690 reader;
    Object016b9108 *object;
    if (!FUN_00c74fd0(&reader,
                      static_cast<const u8 *>(record->block40.get()) + offset + sizeof(u32), size,
                      &object))
        return nullptr;
    return object;
}

#endif
