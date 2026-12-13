/* src/include/tlg_game_object00875120.h: the class whose vtable is at
 * 0x16af238 (game region; docs/TARGETS.md). Every name here is derived but
 * the registered ones. */
#ifndef TLG_GAME_OBJECT00875120_H
#define TLG_GAME_OBJECT00875120_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b4ce0.h"
#include "tlg_game_object016c81c0.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the class whose vtable is at 0x16af238
 * (config/vtables.derived.base.txt, stored by its creator FUN_00872a80 and
 * its destructors), over Object016c81c0 (the destructor tail-calls
 * 0xd687e0), holding an Object016b4ce0 at +0x98, the object the pointer at
 * 0x581e3a8 names while it lives (the script functions of 0x8753d0 and on
 * read it)
 * Registered as "GuideSystemTask" (regs.txt: 0x1b8 bytes, parent
 * "Task", FUN_00872c10 0x873019: "IsSkipJumpCheck" +0x1b0); its creator
 * FUN_00872a80 inlines the constructor after the base's 0xd68470. */
extern Object016b4ce0 *D_581e3a8;

/* derived name: registers the guide's script functions (leaf_00874ec0.cpp) */
void FUN_00874ec0();

class Object00875120 : public Object016c81c0 /* derived name */
{
  public:
    /* inlined in the creator: the base built (0xffffffff, 0, 0), the member
     * at +0x98 by its constructor (0xb12590, out of line), +0x1b0 zero, the
     * script functions registered, then the member named by D_581e3a8 */
    Object00875120(const Name &name) : Object016c81c0(name, 0xffffffff, 0, 0), isSkipJumpCheck(0)
    {
        FUN_00874ec0();
        D_581e3a8 = &unknown98;
    }

    virtual ~Object00875120();

  private:
    Object016b4ce0 unknown98; /* +0x98 */
    int isSkipJumpCheck;      /* +0x1b0: "IsSkipJumpCheck" */
};

extern Type00503fb0 *D_581e3a0; /* derived name: the type of Object00875120 */

#endif
