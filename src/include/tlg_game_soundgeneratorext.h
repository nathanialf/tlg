/* src/include/tlg_game_soundgeneratorext.h: the component type
 * SoundGeneratorExt registers (FUN_00a31aa0 0xa41c0a: 0x80 bytes, parent
 * EntityExt) with the field records "file" +0x50, "request" +0x54,
 * "generatorType" +0x58, "speedType" +0x5c, "strings" +0x60 (an array of
 * names), "entity_name" +0x78 and "distanceBias" +0x7c. */
#ifndef TLG_GAME_SOUNDGENERATOREXT_H
#define TLG_GAME_SOUNDGENERATOREXT_H

#include <stddef.h>

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

class Object016b85e0;

struct SoundGeneratorExt : Component00503fb0 {
    /* derived name: makes the SoundSourceLiner of the generator half a
     * second after it starts, or passes the distance bias to the one made */
    void FUN_00b4c160(float elapsed);

    u8 unknown34[0x18];
    float timer;       /* +0x4c, derived name: the seconds counted before the liner is made */
    Name file;         /* +0x50 */
    Name request;      /* +0x54 */
    int generatorType; /* +0x58 */
    int speedType;     /* +0x5c */
    Array05943280<Name> strings; /* +0x60 */
    Name entity_name;            /* +0x78 */
    float distanceBias;          /* +0x7c */
};

static_assert(offsetof(SoundGeneratorExt, timer) == 0x4c &&
                  offsetof(SoundGeneratorExt, strings) == 0x60 &&
                  offsetof(SoundGeneratorExt, entity_name) == 0x78 &&
                  sizeof(SoundGeneratorExt) == 0x80,
              "SoundGeneratorExt");

/* derived names: the node of the tree under `node` (the node itself first,
 * then each child in turn, depth first) whose name is the generator's
 * string at the index; null when none is */
Object016b85e0 *FUN_00b4c4b0(const SoundGeneratorExt *self, int index, Object016b85e0 *node);

#endif
