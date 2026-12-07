/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_property00e78f90.h"

/* derived name: leaf_00cbcc60.cpp */
void *FUN_00cbcc60(Object016b9108 *object, const char *path, Property00e78f90 *property);

/* derived names: the property a dotted path names ("object.member.property"):
 * the path copied, its first part the name of an object this thread may use,
 * each part after it a property of kind 12 (an object) of the object before
 * it (FUN_00cbcc60), the last part the property itself, its address
 * returned and its description copied to `property`; the object the last
 * property belongs to into `found` when it is asked for. Null for a path with
 * no dot or a part not found. */
// NONMATCHING: 91/220, 839 bytes for 844 (3 compiles; round 1411D): every call, branch and store is
// the base's; the name's object is tested as two selects, as the base does, but the thread's flag's
// select is the other way round: the base `not al; test al, 1; mov eax, 0; cmovne rbx, rax` (0xcbca94,
// 0xcbcbcf: zero when the flag is clear), here `and al, 1; cmovne rbx, r13`; a select written after
// InstCombine (not canonicalised). With usableNamed() (threadMayUse() inlined at the link) the size is
// the base's but both tests are branches (148/220). Next: what forms that select at the link stage
// (the flag read through an inline that is itself inlined at the link); and the loop's last block
// (`jne; mov r15, r13; jmp` at 0xcbcc15) laid out the other way
const void *FUN_00cbc910(const char *path, Property00e78f90 *property, Object016b9108 **found)
{
    char buffer[512];
    strcpy(buffer, path);
    char *last = 0;
    for (char *c = buffer; *c; ++c)
        if (*c == '.')
            last = c;
    if (found)
        *found = 0;
    if (!last)
        return 0;
    Object016b9108 *object = 0;
    char *part = buffer;
    char *dot;
    do {
        for (dot = part;; ++dot) {
            if (!*dot)
                return 0;
            if (*dot == '.')
                break;
        }
        *dot = 0;
        if (object) {
            const void *value = FUN_00cbcc60(object, part, property);
            if (!value || property->kind != 12)
                return 0;
            object = *static_cast<Object016b9108 *const *>(value);
        } else {
            const Name name(Name::intern(part));
            Object016b9108 *named = static_cast<Object016b9108 *>(D_17ac870[name.index].record18);
            object = named && isUsable(named) ? named : 0;
            if (!object)
                return 0;
        }
        if (found)
            *found = object;
        part = dot + 1;
    } while (dot != last || !object);
    return FUN_00cbcc60(object, part, property);
}
