/* src/include/tlg_game_object016cabc8.h: the counted table of objects under
 * strings, the class whose vtable is at 0x16cabc8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CABC8_H
#define TLG_GAME_OBJECT016CABC8_H

#include "tlg_game_object016b9108.h"
#include "tlg_game_table0134fb80.h"
#include "tlg_types.h"

/* derived names: the class whose vtable is at 0x16cabc8
 * (config/vtables.derived.base.txt; made by FUN_002212a0): a table at
 * +0x10, its member emptied by FUN_0134fb80 and its chain of blocks at
 * +0x420. FUN_00404620 asks the one the game's record holds. */
class Object016cabc8 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object016cabc8();

    /* the object kept under a name handed out by its pointer alone, whether
     * there is one: in line in FUN_00404620 (its reference lies in the frame
     * before that function's own name, [rbp-0x98] and [rbp-0xa0]: the slots
     * of what is put in line come first; dropped at 0x4049b2, before the
     * flag is read at 0x404a30) */
    bool find(const char *name, Counted00c14bc0 **object) /* derived name */
    {
        AtomicRef0045c470<Counted00c14bc0> found;
        if (!table10.find(name, &found))
            return false;
        *object = found.get();
        return true;
    }

  private:
    u8 unknownc[0x4];
    Table0134fb80 table10; /* +0x10 */
};

#endif
