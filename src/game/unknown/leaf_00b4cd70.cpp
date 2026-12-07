/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016b6788 : public Object016a76f8 /* derived name */
{
};

extern Type00503fb0 *D_5939080;       /* derived name: the scene node's type */
extern const Type00503fb0 *D_5946a58; /* derived name */

/* derived names: the component of the type the pointer at 0x5946a58 holds,
 * read for its vector at +0x130 (as leaf_007a88e0.cpp's) */
struct Mover00b4cfc0 : Component00503fb0 { /* derived name */
    u8 unknown8c[0xa4];
    Float4A unknown130; /* +0x130 */
};

/* derived names: the class whose vtable is at 0x16b1d98
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00b4cc10
 * and its complete destructor FUN_00b4cd70), derived from Object016b85e0:
 * a counted reference to a pool at +0x238 and two Names at +0x240 and
 * +0x244. The destructor gives the pool up (PoolRef01343090::shutdown());
 * then the Names and the reference are released, last first, and the base's destructor
 * 0xc55550 runs as a tail call. FUN_00b4cfa0, slot 1, is the deleting one.
 * Slot 10 (FUN_00b4cfc0) is the class's own, the last of the vtable. The
 * destructor is the class's key function, so this file emits the vtable.
 * The other members are not traced. */
class Object016b6788 : public Object016b85e0 /* derived name */
{
  public:
    virtual ~Object016b6788();
    virtual void FUN_00b4cfc0(); /* slot 10 */

  private:
    PoolRef01343090<Pool016b6788> pool; /* +0x238 */
    Name name240;                       /* +0x240: the node followed */
    Name name244;                       /* +0x244 */
    u8 unknown248[0x8];
    Float4A unknown250; /* +0x250: the followed node's component's +0x130 */
};

Object016b6788::~Object016b6788()
{
    pool.shutdown();
}

/* while bit 0 of +0x24 is set: the node the name at +0x240 names, held by a
 * counted reference, when its own bit 0 of +0x24 is set, moves this object
 * to its +0x120 (FUN_00c57c10) and gives its component of D_5946a58's type's
 * vector at +0x130 to +0x250. The search is the node's own under its reader
 * count, the drop through the count's address (`lea r15, [r14+0x30]`) */
void Object016b6788::FUN_00b4cfc0()
{
    if (!(unknown24 & 1) || name240.index == 0)
        return;
    Object016b85e0 *node = findNamed<Object016b85e0>(name240, D_5939080);
    if (!node)
        return;
    Ref00503fb0<Object016b85e0> held(node);
    if (node->unknown24 & 1) {
        FUN_00c57c10(this, &node->unknown120);
        Mover00b4cfc0 *mover = static_cast<Mover00b4cfc0 *>(node->findComponent(D_5946a58));
        if (mover)
            unknown250 = mover->unknown130;
    }
}
