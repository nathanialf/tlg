/* src/include/tlg_game_object016b54b8.h: the class whose vtable is at
 * 0x16b54b8 and the one derived from it at 0x16b0788 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B54B8_H
#define TLG_GAME_OBJECT016B54B8_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b8d40.h"

/* derived names: the record at +0xc0 of Object016b54b8, torn down by its
 * destructor FUN_01392bf0 (leaf_01392bf0.cpp, out of line: the two
 * destructors of the classes over it call it): two arrays of counted
 * references, two counted references and a name, destroyed last first (the
 * arrays through their destructor 0x134f620, the second a tail call); and
 * the record it owns through +0x108, deleted by its destructor
 * (FUN_01392d50, called on the pointer just before operator delete: its row
 * named for it, D15), its fields not traced. */
struct Object01392bf0 /* derived name */
{
    ~Object01392bf0();

    Object0134f620 references0;         /* +0x0 */
    Object0134f620 references18;        /* +0x18 */
    Ref00503fb0<Object016b9108> held30; /* +0x30 */
    Ref00503fb0<Object016b9108> held38; /* +0x38 */
    Name name40;                        /* +0x40 */
};

struct Object01392d50 /* derived name */
{
    ~Object01392d50();
};

/* derived names: the class whose vtable is at 0x16b54b8
 * (config/vtables.derived.base.txt), stored by its constructor
 * FUN_00b20380 and by FUN_008ef2f0 and FUN_008ef5c0, which build the
 * classes derived from it (0x16b0788, 0x16b0808). Its destructor is
 * FUN_00b20610 (leaf_00b20610.cpp). The other members are not traced. */
class Object016b54b8 : public Object016b8d40 /* derived name */
{
  public:
    virtual ~Object016b54b8();

  private:
    u8 unknown54[0x6c];
    Object01392bf0 unknownc0; /* +0xc0 */
    Object01392d50 *owned108; /* +0x108 */
};

/* derived name: the class whose vtable is at 0x16b0788
 * (config/vtables.derived.base.txt), stored by FUN_008ef2f0; its
 * destructor (FUN_008f2ec0, leaf_008f2ec0.cpp) is defined empty, and its
 * base's is inlined in it. */
class Object016b0788 : public Object016b54b8 /* derived name */
{
  public:
    virtual ~Object016b0788();
};

#endif
