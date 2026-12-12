/* The records FUN_00ff2bf0 and its twin FUN_0125f2c0 gather and sort: a
 * vector and the index of the item it was taken from, 32 bytes on a 16-byte
 * boundary (the callers' arrays are allocated with that alignment and step
 * by 0x20; 0xff385c stores the five words). A record is copied lane by lane
 * and then the index (five 4-byte moves, the reads with a float's
 * alignment) and assigned as the vector (one aligned 16-byte move), then
 * the index: std::pair of the walk's vector and an int. Each caller sorts
 * its array twice with std::sort: by the vector's first lane (FUN_01003940,
 * FUN_0126ee60), then, when the first lanes span little, by its third
 * (FUN_01004380, FUN_0126f8a0). The orders are empty function objects (the
 * sorts take the range and the budget alone), one pair for each caller. */
#ifndef TLG_GAME_SORTENTRY00FF2BF0_H
#define TLG_GAME_SORTENTRY00FF2BF0_H

#include <utility>

#include "tlg_game_vector00fdab40.h"

typedef std::pair<Vector4Loop, int> SortEntry00ff2bf0; /* derived name */

struct LessX00ff2bf0 { /* derived name */

    bool operator()(const SortEntry00ff2bf0 &a, const SortEntry00ff2bf0 &b) const
    {
        return a.first.v[0] < b.first.v[0];
    }
};

struct LessZ00ff2bf0 { /* derived name */

    bool operator()(const SortEntry00ff2bf0 &a, const SortEntry00ff2bf0 &b) const
    {
        return a.first.v[2] < b.first.v[2];
    }
};

struct LessX0125f2c0 { /* derived name */

    bool operator()(const SortEntry00ff2bf0 &a, const SortEntry00ff2bf0 &b) const
    {
        return a.first.v[0] < b.first.v[0];
    }
};

struct LessZ0125f2c0 { /* derived name */

    bool operator()(const SortEntry00ff2bf0 &a, const SortEntry00ff2bf0 &b) const
    {
        return a.first.v[2] < b.first.v[2];
    }
};

#endif
