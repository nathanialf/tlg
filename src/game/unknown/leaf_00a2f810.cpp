/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b1d98 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16b1d98
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00a2f660
 * and its complete destructor FUN_00a2f810), derived from Object016b85e0:
 * a counted reference to a pool at +0x248, a mode at +0x258 and a counted
 * reference at +0x270. The destructor gives the pool up (PoolRef01343090::shutdown());
 * then the references are released, last first, and the base's destructor
 * 0xc55550 runs as a tail call. FUN_00a2fa40, slot 1, is the deleting one.
 * The destructor is the class's key function, so this file emits the
 * vtable. The other members are not traced. */
class Object016b1d98 : public Object016b85e0 /* derived name */
{
  public:
    virtual ~Object016b1d98();
    /* slot 8, FUN_00a2fa60: in place of the base's empty body */
    virtual void slot8();

  private:
    u8 unknown238[0x10];
    PoolRef01343090<Pool016b1d98> pool; /* +0x248 */
    u8 unknown250[0x8];
    int mode258; /* +0x258: 1 for a node that keeps a named component (slot 8) */
    u8 unknown25c[0x14];
    Ref00503fb0<Object016b9108> held270; /* +0x270 */
};

Object016b1d98::~Object016b1d98()
{
    pool.shutdown();
}

extern Type00503fb0 *D_581b510; /* derived name */
extern Name D_582790c;          /* derived name: the name of the component slot 8 keeps */

/* slot 8: in mode 1, unless the node has a component of D_581b510's type
 * named D_582790c, one is made under the empty name, named so and added
 * under the world's write lock */
// NONMATCHING: 112/121 in a module with func_00503fb0.cpp, func_00d8f040.cpp
// and leaf_00cbc5a0.cpp (the empty name's release folds once FUN_00cbc5a0's
// body is seen), 490 bytes as the base's (3 compiles): in the search the
// count and the found component swap eax and ecx (the base keeps the count in
// ecx and the component in rax); every instruction else is the base's.
void Object016b1d98::slot8()
{
    if (mode258 != 1)
        return;
    unsigned next = 0;
    while (Component00503fb0 *component = nextComponent(D_581b510, next)) {
        if (static_cast<GameObjectExt *>(component)->name == D_582790c)
            return;
    }
    GameObjectExt *made = static_cast<GameObjectExt *>(D_5945a38->object(Name(), D_581b510));
    made->name = D_582790c;
    D_5938c40->world->lockWrite();
    addChild(made);
    D_5938c40->world->unlockWrite();
}
