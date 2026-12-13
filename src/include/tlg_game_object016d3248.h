/* src/include/tlg_game_object016d3248.h: the class whose vtable is at
 * 0x16d3248 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D3248_H
#define TLG_GAME_OBJECT016D3248_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016d1a40.h"

/* derived names: the class whose vtable is at 0x16d3248
 * (config/vtables.derived.base.txt), derived from Object016d1a40: its
 * creator FUN_00e93310 allocates 0x68 bytes, calls Object00ccfd00's
 * constructor with 7, then stores the vptr and clears the reference at +0x58
 * and the int at +0x60. Its own destructor is empty and stores no vptr (the
 * base's stores 0x16d1a40's). The class at 0x16d3280 (creator FUN_00e93a70) shares its two
 * destructors (slots 0 and 1 of both vtables).
 * Registered as "ConstraintMalleable" (regs.txt: 0x68 bytes, parent
 * "ConstraintWrapper", FUN_00e93480 0xe938c9: "strength" +0x60). */
class Object016d3248 : public Object016d1a40 /* derived name */
{
  public:
    /* inlined in the creator: the wrapper built with 7, then the strength
     * zero */
    Object016d3248(const Name &name) : Object016d1a40(name, 7), strength(0.0f) {}

    virtual ~Object016d3248();

  private:
    float strength; /* +0x60: "strength" */
};

extern Type00503fb0 *D_5a8d7b0; /* derived name: the type of Object016d3248 */

#endif
