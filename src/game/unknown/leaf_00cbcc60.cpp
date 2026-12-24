/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_array.h"
#include "tlg_game_property00e78f90.h"

int FUN_00cb7d00(const Type00503fb0 *type, unsigned key,
                 Property00e78f90 *property); /* derived name; leaf_00cb7d00.cpp */

/* derived name: the address of an object's property given by a path,
 * `name` or `name[index]` (an element of an array property, 8 bytes each,
 * null past the end; the whole array for no index), the property copied
 * to `property`: the name looked up in the object's type and then in each
 * parent's. Null for a bracket that is not closed at the end or a name
 * not found. Called by FUN_00cbc910. */
// NONMATCHING: 434 vs 416 bytes, 3 compiles: the base keeps the name in memory (its index stored
// at rbp-0x238 before the walk, 0 stored there after the release, 0xcbcd38 and 0xcbcdd1), so its
// address escaped at the unit stage into a call the link inlined: lead: the walk over the type and its
// parents calling FUN_00cb7d00 is a function taking the name by address, defined in another unit and
// inlined at the link; with it the array test (isArray before the -1 index, 0xcbcd73) and the frame
// (0x228) to be re-checked
void *FUN_00cbcc60(Object016b9108 *object, const char *path, Property00e78f90 *property)
{
    char buffer[512];
    strcpy(buffer, path);
    char *open = 0;
    char *end = buffer;
    for (; *end; ++end) {
        if (*end == '[') {
            *end = 0;
            open = end + 1;
        }
    }
    int index = -1;
    const char *name = path;
    if (open) {
        if (end[-1] != ']')
            return 0;
        end[-1] = 0;
        index = _Stoul(open, 0, 10);
        name = buffer;
    }
    Name key(Name::intern(name));
    void *result = 0;
    for (const Type00503fb0 *type = object->type; type; type = type->parent) {
        if (FUN_00cb7d00(type, key.index, property)) {
            char *field = reinterpret_cast<char *>(object) + property->offset;
            if (!property->bits.isArray || index == -1) {
                result = field;
            } else {
                Array05943280<s64> *array = reinterpret_cast<Array05943280<s64> *>(field);
                if (unsigned(index) < array->size())
                    result = array->begin() + index;
            }
            break;
        }
    }
    return result;
}
