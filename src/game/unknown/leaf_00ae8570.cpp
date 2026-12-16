/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */

#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016b78f0.h"

/* derived names: the complete destructor of a class derived from
 * Object016b78f0 (tlg_game_object016b78f0.h), its own body empty, so the
 * base destructor 0xbde1c0 runs as a tail call; slot 0 of the vtable at
 * 0x16b3e30 (stored by FUN_00ae8350), slot 1 (0xae8580) the deleting
 * destructor calling 0xbde1c0 before operator delete. Its own destructor
 * is defined empty out of line. */
class Object016b3e30 : public Object016b78f0 /* derived name */
{
  public:
    /* "CustomAnimationBlend2N" (regs FUN_005ccd60 0x5cfda5: 0x80 bytes, parent
     * AnimationBlend2N); inlined in the creator FUN_00ae8350: its vptr, then the kind
     * again (0xae852a, 0xae852d) */
    Object016b3e30(const Name &name) : Object016b78f0(name)
    {
        kind = 0x27;
    }

    virtual ~Object016b3e30();
};

Object016b3e30::~Object016b3e30() {}

/* derived name: the type of Object016b3e30 (CustomAnimationBlend2N) */
extern Type00503fb0 *D_582e8b0;

/* derived name: the creator of Object016b3e30 (CustomAnimationBlend2N), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x80 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0xae8451) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, the rest inlined (Object016b78f0's vptr kept: the heap index reads lie
 * between it and this class's) */
Object016b9108 *FUN_00ae8350(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b3e30));
    D_59458a4.lock();
    D_59458a8 = D_582e8b0;
    return new (memory) Object016b3e30(name);
}
