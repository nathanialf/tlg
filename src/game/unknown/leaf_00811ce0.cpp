/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object0082f900.h"
#include "tlg_game_vector.h"

/* derived names: the complete destructor of a class derived from the one
 * whose destructor is 0x82f900, its own body empty, so the base destructor
 * runs as a tail call; slot 0 of the vtable at 0x16ae4d0 (stored by
 * FUN_00811b30), slot 1 (0x811cf0) the deleting destructor calling 0x82f900
 * before operator delete. The class form: Object00811ce0 derives from
 * Object0082f900, whose destructor is the one at 0x82f900 (its row named for
 * it, D15), and its own destructor is defined empty out of line. The class is
 * "DistanceSwitchExt" (regs FUN_001bd010 0x1ca35a: 0x70 bytes, parent TimerExt), its
 * registered fields named as registered. */
class Object00811ce0 : public Object0082f900 /* derived name */
{
  public:
    /* inlined in the creator (0x811c3d to 0x811c9c): TimerExt's fields, the vptr, the mode,
     * the two vectors (two aligned 16-byte stores, 0x811c8e and 0x811c93: each one vector, not
     * eight floats the vectoriser joins), then TimerExt's mark taken back (`and ax, 0xfffe` on
     * +0x16) */
    Object00811ce0(const Name &name)
        : Object0082f900(name), mode(0), distances(0.0f, 25.0f, 50.0f, 100.0f),
          distMultiplier(1.0f, 1.0f, 1.0f, 1.0f)
    {
        flags16 &= ~1;
    }

    virtual ~Object00811ce0();

  private:
    int mode;               /* +0x48 */
    Vector4 distances;      /* +0x50 */
    Vector4 distMultiplier; /* +0x60 */
};

Object00811ce0::~Object00811ce0() {}

/* derived name: the type of Object00811ce0 (DistanceSwitchExt) */
extern Type00503fb0 *D_581b058;

/* derived name: the creator of Object00811ce0 (DistanceSwitchExt), of FUN_002188b0's signature
 * (the first argument is not used): the object's 0x70 bytes are allocated, the creation lock
 * taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax` at 0x811c31)
 * and the object constructed in place: Object016b9108's constructor (0xcb6310) out of line,
 * the rest inlined */
Object016b9108 *FUN_00811b30(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object00811ce0));
    D_59458a4.lock();
    D_59458a8 = D_581b058;
    return new (memory) Object00811ce0(name);
}
