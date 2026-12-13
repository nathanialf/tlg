/* src/include/tlg_game_object016d3280.h: the class whose vtable is at
 * 0x16d3280 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT016D3280_H
#define TLG_GAME_OBJECT016D3280_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016d1a40.h"

/* derived names: the class whose vtable is at 0x16d3280
 * (config/vtables.derived.base.txt), derived from Object016d1a40: its
 * creator FUN_00e93a70 allocates 0x68 bytes, calls Object00ccfd00's
 * constructor with 8 (0xe93b6e), then stores the vptr, clears the reference
 * at +0x58 and stores 1e9f at +0x60 (0xe93b9b). Its two destructors are the
 * ones of 0x16d3248 in the base (slots 0 and 1, read round 1826D: the same
 * empty body).
 * Registered as "ConstraintBreakable" (regs.txt: 0x68 bytes, parent
 * "ConstraintWrapper", FUN_00e93be0 0xe94029: "breakingThreshold" +0x60). */
class Object016d3280 : public Object016d1a40 /* derived name */
{
  public:
    /* inlined in the creator: the wrapper built with 8, then the threshold */
    Object016d3280(const Name &name) : Object016d1a40(name, 8), breakingThreshold(1e9f) {}

    virtual ~Object016d3280();

  private:
    float breakingThreshold; /* +0x60: "breakingThreshold" */
};

extern Type00503fb0 *D_5a8d7b8; /* derived name: the type of Object016d3280 */

#endif
