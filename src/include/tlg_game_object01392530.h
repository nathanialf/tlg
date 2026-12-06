/* src/include/tlg_game_object01392530.h: the class whose destructor is
 * 0x1392530 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01392530_H
#define TLG_GAME_OBJECT01392530_H

#include "tlg_game_object016b4d00.h"
#include "tlg_game_object0134f620.h"

/* derived names: the destructor 0x1392530 clears the fields from +0x50,
 * walks the array at +0x80 when the flag at +0x53 is set, then tears down
 * the three arrays of counted references (+0x98, +0x80, +0x68) and runs
 * Object016b4d00's (a tail call to 0x1392440): it derives from it. 0xc8
 * bytes: the class at 0x16ced88 holds one at +0x248 with its name at +0x310
 * (FUN_01392660). The fields from +0x50 and after +0xb0 are not traced. */
class Object01392530 : public Object016b4d00 /* derived name */
{
  public:
    virtual ~Object01392530();

  private:
    u8 unknown50[0x18];
    Object0134f620 list68; /* +0x68 */
    Object0134f620 list80; /* +0x80 */
    Object0134f620 list98; /* +0x98 */
    u8 unknownb0[0x18];
};

#endif
