/* src/include/tlg_game_filevalues00c74fd0.h: the values of an array read from
 * a binary object file (leaf_00c74fd0_values.cpp; game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FILEVALUES00C74FD0_H
#define TLG_GAME_FILEVALUES00C74FD0_H

#include "tlg_game_fieldvector.h"
#include "tlg_game_record00c71690.h"
#include "tlg_types.h"

/* derived name: a value of the kind 8, four rows copied whole (0xc77694) */
struct FieldMatrix { /* derived name */
    FieldVector rows[4];
};

/* derived names: `count` elements read into the array at `value`; `data` is
 * what follows the member in the file, the count first, and the end of the
 * elements is handed back. A pair is made from the file's plain two floats
 * (`From`) first: both are read before one is stored (0xc77518, 0xc77730) */
template <class T, class From> const char *readValues(u32 count, const char *data, void *value);

/* derived name: the same for elements aligned to 16, which the file's are
 * not: each through a value of its own (0xc7761f to 0xc77629, 0xc776ae to
 * 0xc776c7) */
template <class T> const char *readAlignedValues(u32 count, const char *data, void *value);

/* derived name: the same for names, each the place of one in the record's
 * first list (0xc771b6 to 0xc772cd) */
const char *readNameValues(const Record00c71690 *record, u32 count, const char *data, void *value);

#endif
