/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the list a record's path names read in (leaf_008d8ed0.cpp) */
void FUN_008d8ed0(char *path, Object016b02e0::List *list);

/* derived name: an object the rigid-body record lists, as this function
 * reaches it: the row at +0x130 leaf_008bec90.cpp's function sets */
struct Body008be950 : public Object016b9108 { /* derived name */
    u8 padding24[0x10c];
    Float4A row130; /* +0x130 */
};

/* derived name: the longest row at +0x130 (its first three lanes) among the
 * objects the record "F:<name> | EXT_REC:RigidBodyExt" of the object's name
 * lists, zero where it lists none; the object is passed by value, as to
 * FUN_008bec90 */
// NONMATCHING: 599 bytes for 823, 124 of 189 instructions aligned in a mini (round 2848S)
void FUN_008be950(Ref00503fb0<Object016b9108> object, Float4A &result)
{
    Object016b02e0::List list;
    result = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    char path[0x200];
    sprintf(path, "F:%s | EXT_REC:RigidBodyExt", object.get()->name.string());
    FUN_008d8ed0(path, &list);
    float longest = -1.0f;
    for (int i = 0; i < static_cast<int>(list.size()); ++i) {
        Ref00503fb0<Object016b9108> entry = list.at(i);
        const Float4A row = static_cast<Body008be950 *>(entry.get())->row130;
        const float length = sqrtf(row.x * row.x + row.y * row.y + row.z * row.z);
        if (length > longest) {
            result = row;
            longest = length;
        }
    }
}
