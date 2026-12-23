/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_filevalues00c74fd0.h"
#include "tlg_game_array.h"
#include "tlg_game_color0134a530.h"
#include "tlg_game_fieldvector.h"
#include "tlg_game_float2.h"
#include "tlg_game_matrix01343890.h"
#include "tlg_game_particleswing.h"
#include "tlg_math.h"

/* The readers of an array's values, all inlined by the link in FUN_00c74fd0
 * (0xc76440 to 0xc772cd and on to 0xc77766); none has an address.
 *
 * A file of their own is inferred, not attested. IndVarSimplify moves one
 * instruction of a loop's end behind the loop each time the loop goes through
 * it (SinkUnusedInvariants): in all eleven arms the size's shift still stands
 * in front (0xc77314, 0xc77379, 0xc773de, 0xc77444, 0xc774aa, 0xc77514,
 * 0xc77584, 0xc7760a, 0xc77690, 0xc7772c, 0xc77208), so each loop went through it twice,
 * in its own function and in the link. Seen by readArray()'s file, the small
 * ones are inlined there and go through it three times */

template <class T, class From> const char *readValues(u32 count, const char *data, void *value)
{
    Array01343a80<T> &values = *static_cast<Array01343a80<T> *>(value);
    values.resizeOwned(count);
    data += sizeof(count);
    for (u32 i = 0; i < count; ++i) {
        /* a value of its own: both words of a colour are read ahead of the
         * array's block (0xc77730, 0xc77735, 0xc7773a) */
        const T read = *reinterpret_cast<const From *>(data);
        values.at(i) = read;
        data += sizeof(From);
    }
    return data;
}

template <class T> const char *readAlignedValues(u32 count, const char *data, void *value)
{
    Array01343a80<T> &values = *static_cast<Array01343a80<T> *>(value);
    values.resizeOwned(count);
    data += sizeof(count);
    for (u32 i = 0; i < count; ++i) {
        T read;
        memcpy(&read, data, sizeof(read));
        data += sizeof(read);
        values.at(i) = read;
    }
    return data;
}

const char *readNameValues(const Record00c71690 *record, u32 count, const char *data, void *value)
{
    Array01343a80<Name> &names = *static_cast<Array01343a80<Name> *>(value);
    names.setSize(count);
    data += sizeof(count);
    for (u32 i = 0; i < count; ++i) {
        names.at(i) = record->names0.array.at(*reinterpret_cast<const int *>(data));
        data += sizeof(int);
    }
    return data;
}

template const char *readValues<int, int>(u32, const char *, void *);
template const char *readValues<u32, u32>(u32, const char *, void *);
template const char *readValues<s64, s64>(u32, const char *, void *);
template const char *readValues<u64, u64>(u32, const char *, void *);
template const char *readValues<float, float>(u32, const char *, void *);
template const char *readValues<Float2, Float2Data>(u32, const char *, void *);
template const char *readValues<Float3, Float3Data>(u32, const char *, void *);
template const char *readValues<Value0134a530Data, Value0134a530Data>(u32, const char *, void *);
template const char *readAlignedValues<FieldVector>(u32, const char *, void *);
template const char *readAlignedValues<FieldMatrix>(u32, const char *, void *);
