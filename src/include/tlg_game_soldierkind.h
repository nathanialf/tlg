#ifndef TLG_GAME_SOLDIERKIND_H
#define TLG_GAME_SOLDIERKIND_H

#include "tlg_game_valued004a0450.h"

/* derived name: the value of each kind of soldier (func_004a0450.cpp) */
extern Valued004a0450 D_57d6b00[];

/* derived name: the table's value for a kind, -1 for a kind it lacks (the
 * first kind read at +0x4, the next at +0xc: 0x4aff2b) */
static inline int valueOfKind(unsigned kind)
{
    for (const Valued004a0450 *entry = D_57d6b00; entry->name.index != 0; ++entry)
        if (entry->name.index == kind)
            return entry->value;
    return -1;
}

#endif
