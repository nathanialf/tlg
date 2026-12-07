/* src/include/tlg_game_object01392530.h: the class whose destructor is
 * 0x1392530 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT01392530_H
#define TLG_GAME_OBJECT01392530_H

#include "tlg_game_object016b4d00.h"
#include "tlg_game_object0134f620.h"

/* derived names: what an entry of the list at +0x80 links to: its pointer
 * at +0x0 is cleared and its ints at +0x1c and +0x20 copied back when the
 * holder is reset (FUN_00b1a520). Not traced further. */
struct Link01392530 /* derived name */
{
    void *unknown0; /* +0x0 */
    u8 unknown8[0x14];
    int unknown1c; /* +0x1c */
    int unknown20; /* +0x20 */
};

/* derived names: an entry of the list at +0x80, a counted object held by
 * the list as the root class (the list's destructor is 0x134f620, the
 * array of references to Object016b9108; an array of its own type would
 * have its own destructor, inlined here): its ints at +0x10 and +0x14 and
 * its link at +0x30. */
class Entry01392530 : public Counted00c14bc0 /* derived name */
{
  public:
    u8 paddingc[4];
    int unknown10; /* +0x10 */
    int unknown14; /* +0x14 */
    u8 unknown18[0x18];
    Link01392530 *link; /* +0x30 */
};

/* derived names: the class of the vtable at 0x16b4d58
 * (config/vtables.derived.base.txt; stored by FUN_00b14040 and by its
 * destructor 0x1392530). Slot 0 is 0x1392520, `jmp 0x1392530` (D15's jump
 * target); slot 3 is its reset (FUN_00b1a520; Object016b4d00's own is the
 * empty 0xb1a330), which the destructor runs inline after storing the vptr:
 * the two arrays at +0x98 and +0x68 released (0x1392310), the fields from
 * +0x50 cleared and the entries of the list at +0x80 given their link's
 * values back when the byte at +0x53 is set. Then the three arrays are
 * destroyed (+0x98, +0x80, +0x68) and Object016b4d00's destructor runs (a
 * tail call to 0x1392440): it derives from it. 0xc8 bytes: the class at
 * 0x16ced88 holds one at +0x248 with its name at +0x310 (FUN_01392660).
 * The fields after +0xb0 are not traced. */
class Object016b4d58 : public Object016b4d00 /* derived name */
{
  public:
    virtual ~Object016b4d58();
    virtual void slot2() const; /* derived name: 0x69a0; not traced */
    virtual void reset();       /* derived name: slot 3, FUN_00b1a520 */

  private:
    bool unknown50; /* +0x50 */
    bool unknown51; /* +0x51 */
    u8 unknown52;
    bool unknown53;  /* +0x53 */
    int unknown54;   /* +0x54 */
    void *unknown58; /* +0x58 */
    float unknown60; /* +0x60 */
    u8 padding64[4];
    Object0134f620 list68; /* +0x68 */
    Object0134f620 list80; /* +0x80 */
    Object0134f620 list98; /* +0x98 */
    u8 unknownb0[0x18];
};

#endif
