/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object00c19c80.h"

/* derived names: the complete destructor of a class derived from the one
 * whose destructor is 0xc19c80, its own body empty, so the base destructor
 * runs as a tail call; slot 0 of the vtable at 0x16b27d0 (stored by
 * FUN_00a84bb0), slot 1 (0xa84d40) the deleting destructor calling 0xc19c80
 * before operator delete: "Ai2BhvPostUpdateScript" (regs FUN_002370b0 0x23ac15:
 * 0x48 bytes, parent BhvLuaScript), nothing of its own. The class form: Object016b27d0 derives from
 * Object00c19c80, whose destructor is the one at 0xc19c80 (its row named for
 * it, D15), and its own destructor is defined empty out of line. */
class Object016b27d0 : public Object00c19c80 /* derived name */
{
  public:
    /* inlined in the creator (0xa84cbd to 0xa84d15) */
    Object016b27d0(const Name &name) : Object00c19c80(name) {}

    virtual ~Object016b27d0();
};

Object016b27d0::~Object016b27d0() {}

/* derived name: the type of Object016b27d0 (Ai2BhvPostUpdateScript) */
extern Type00503fb0 *D_5828fc0;

/* derived name: the creator of Object016b27d0 (Ai2BhvPostUpdateScript), of FUN_002188b0's
 * signature (the first argument is not used): the object's 0x48 bytes are allocated, the
 * creation lock taken, the type left for Object016b9108's constructor (`mov [0x59458a8], rax`
 * at 0xa84cb1) and the object constructed in place: Object016b9108's constructor (0xcb6310)
 * out of line, BhvLuaScript's inlined at the link (leaf_00c19b00.cpp), the rest inlined */
Object016b9108 *FUN_00a84bb0(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016b27d0));
    D_59458a4.lock();
    D_59458a8 = D_5828fc0;
    return new (memory) Object016b27d0(name);
}
