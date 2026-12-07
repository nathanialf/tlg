/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_registry00cb8240.h"
#include "tlg_game_type.h"

void FUN_00cbc0d0(Object05945a38 *self, Object016b9108 *object); /* derived name */

/* derived names: gives an object a name: 1 when it already has it, 0 for
 * a name with a space in it, for a name that names an object this thread
 * may use and when the type's listener refuses it (slot 3). Under the
 * registry's lock the object's entry is taken out (FUN_00cbc0d0) and
 * entered again under the new name (FUN_00cbb990), the listener asked for
 * a name when the one given is empty (slot 4) and told the name it had
 * before (slot 5) */
// NONMATCHING: 761 bytes against 717 in a mini with func_00cbb000.cpp (2 compiles): the base keeps the
// given name's index in a register across FUN_00cbb990 (`xor r15d, r15d` after slot 4, the release
// tested on r15d), so the assignment from slot 4 skips the old name's compare and release; this build
// reloads it from the stack (the name's address passed to FUN_00cbb990 may be written). Next: FUN_00cbb990's
// body in the module (its name parameter inferred readonly), then the usable test's form
// (`movzx r14d, word [rax+0x16]` before the thread-local, `xor al, 1; test al, 1`)
int FUN_00cbc2d0(Object05945a38 *owner, Object016b9108 *object, const Name &name) /* derived name */
{
    if (!object)
        return 0;
    if (object->name == name)
        return 1;
    if (strchr(name.string(), ' '))
        return 0;
    ScopedLock05945a38 lock(&owner->lock201028);
    if (usableNamed(name))
        return 0;
    Name previous(object->name);
    Type00503fb0 *type = const_cast<Type00503fb0 *>(object->type);
    TypeListener00cbc5a0 *listener = type->listener;
    if (listener && !listener->mayName(object, name))
        return 0;
    Name given(name);
    if (listener && !given.index)
        given = listener->defaultName(object);
    FUN_00cbc0d0(owner, object);
    FUN_00cbb990(owner, type, object, &given);
    if (listener)
        listener->named(object, previous);
    return 1;
}
