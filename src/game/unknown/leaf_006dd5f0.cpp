/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record006dd5f0.h"

/* 0x6dd5f0: the members assigned in turn (FUN_006d62b0 calls it six times,
 * 0x6d79b7 to 0x6d8624); the six arrays copy the other's elements in one
 * memcpy each, all skipped when the record is assigned to itself */
void Record006dd5f0::operator=(const Record006dd5f0 &other)
{
    unknown0 = other.unknown0;
    elements8 = other.elements8;
    words20 = other.words20;
    words38 = other.words38;
    words50 = other.words50;
    words68 = other.words68;
    words80 = other.words80;
    unknown98 = other.unknown98;
    unknownA0 = other.unknownA0;
    unknownB0 = other.unknownB0;
    unknownC0 = other.unknownC0;
    unknownD0 = other.unknownD0;
    unknownE0 = other.unknownE0;
    unknownF0 = other.unknownF0;
    unknown100 = other.unknown100;
    unknown110 = other.unknown110;
    unknown120 = other.unknown120;
    unknown130 = other.unknown130;
    unknown140 = other.unknown140;
    unknown150 = other.unknown150;
    unknown160 = other.unknown160;
}
