/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_object016c70f8.h"

/* derived names: the class whose vtable is at 0x16d2f28
 * (config/vtables.derived.base.txt, stored by FUN_00e87bb0):
 * "EmitterInstance" (FUN_00cbf840 0xcc4215: 0xc0 bytes, parent EntityExt,
 * Object01343880; no field registered). It holds a command of kind 13 at
 * +0x50 (its vptr 0x16c7108, kind 13 and size 0x30 stored at 0xe87cf3 to
 * 0xe87d01). Its destructors are folded with Object016c7700's (slots 0 and
 * 1: 0x1386090, 0x1386110, leaf_0036ac20.cpp); slots 5 to 8 are
 * Object01343880's. Its fields are known only from the zeros and the -1s the
 * creator stores (0xe87ce6 to 0xe87d70); none is traced. */
class Object016d2f28 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator: EntityExt's fields, the vptr, the zeros, the
     * command, the zeros and the two -1s, then the root's bit 0 */
    Object016d2f28(const Name &name)
        : Object01343880(name), unknown38(0), unknown40(0), unknown48(0), unknown80(0),
          unknown88(0), unknown90(0), unknown98(0), unknowna0(0), unknowna8(0), unknownac(-1),
          unknownb0(-1), unknownb4(0), unknownb8(0)
    {
        flags16 |= 1;
    }

    virtual ~Object016d2f28();

  private:
    u64 unknown38;          /* +0x38 */
    u64 unknown40;          /* +0x40 */
    u64 unknown48;          /* +0x48 */
    Object016c70f8 command; /* +0x50: a command of kind 13 */
    int unknown80;          /* +0x80 */
    u64 unknown88;          /* +0x88 */
    u64 unknown90;          /* +0x90 */
    u64 unknown98;          /* +0x98 */
    u64 unknowna0;          /* +0xa0 */
    int unknowna8;          /* +0xa8 */
    int unknownac;          /* +0xac */
    int unknownb0;          /* +0xb0 */
    int unknownb4;          /* +0xb4 */
    u64 unknownb8;          /* +0xb8 */
};

/* derived name: the type of Object016d2f28 (EmitterInstance) */
extern Type00503fb0 *D_5a8d598;

/* derived name: the creator of Object016d2f28 (EmitterInstance), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0xc0 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0xe87cb1)
 * and the object constructed in place: Object016b9108's constructor (0xcb6310) out of line,
 * the rest inlined */
Object016b9108 *FUN_00e87bb0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016d2f28));
    D_59458a4.lock();
    D_59458a8 = D_5a8d598;
    return new (memory) Object016d2f28(name);
}
