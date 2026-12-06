/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016ab1d8.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"

extern Type00503fb0 *D_57dad78; /* derived name: the path's type (Object016ab1d8's) */

/* derived name: the path as this function reads it, the word at +0x2ac */
class Path0109dce0 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0x74];
    int unknown2ac; /* +0x2ac */
};

void FUN_00c55dd0(Object016b85e0 *node, Object016b85e0 *parent, int flags); /* derived name */

/* derived name: a path made under a name (mode 1); the type is read after the
 * name is made (`mov rsi, [rip]` at 0x109dd40, behind the interning) */
static inline Path0109dce0 *makePath(Object05945a38 *objects, const Name &name)
{
    return static_cast<Path0109dce0 *>(FUN_00cbc5a0(objects, D_57dad78, name, 1));
}

/* derived names: makes a path (the type D_57dad78 points to) under a C
 * string's name (the empty name for a null or empty string), hands it to
 * FUN_00c55dd0 with the owner given, or with the world (+0x108 of the object
 * at 0x5938c40) for none, and clears its word at +0x2ac. The made path, or
 * null. The name's index stays in r12d across FUN_00cbc5a0, which only reads
 * its name (cookbook 17740): equal in a module that holds leaf_00cbc5a0.cpp. */
Path0109dce0 *FUN_0109dce0(const char *name, Object016b85e0 *owner)
{
    Path0109dce0 *path = makePath(D_5945a38, Name(Name::intern(name)));
    if (path) {
        FUN_00c55dd0(path, owner ? owner : reinterpret_cast<Object016b85e0 *>(D_5938c40->world), 0);
        path->unknown2ac = 0;
    }
    return path;
}
