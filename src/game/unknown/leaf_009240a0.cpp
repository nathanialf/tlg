/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cc6c0.h"

/* derived names: the class whose vtable is at 0x16cc898
 * (config/vtables.derived.base.txt, stored by FUN_009240a0 alone), over
 * Object016cc938 with no fields of its own: its slots 0 and 1 are that
 * class's destructors (0x137c190, 0x137c250: an empty destructor, the base
 * one emitted as the base class's), slot 3 the empty body 0x1af750, slots 4
 * to 8 0x137c090, 0x1af750, 0x137c110 (whose thunk 0x137bf90 is slot 0 of
 * the base at +0x10), 0x137c160 and 0x137c170: the overriders of the bases'
 * pure slots, not traced. The object at +0x38 is set after the vptrs (the
 * creator's `lock cmpxchg` follows the three stores). */
class Object016cc898 : public Object016cc938 /* derived name */
{
  public:
    Object016cc898(Object016b9108 *owner, const Request016cc6c0 &request)
        : Object016cc938(owner, request)
    {
        unknown38.set(request.target);
    }

    void slot3();
    void slot0();
    void slot1();
    int FUN_0137ba60();
    void FUN_0137ba50();
    void FUN_0137ba70(int bits);
};

/* derived names: slot 9 of the vtable at 0x16b0cf0 (stored by
 * FUN_00923ef0), its object passed on as the new object's owner: a new
 * Object016cc898 (0x40 bytes) made for it and the request. Class and method
 * unknown. */
Object016cc898 *FUN_009240a0(Object016b9108 *self,
                             const Request016cc6c0 &request) /* derived name */
{
    return new Object016cc898(self, request);
}
