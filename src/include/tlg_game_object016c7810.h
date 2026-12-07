/* src/include/tlg_game_object016c7810.h: the two entry classes whose vtables are at
 * 0x16c7810 and 0x16c78d0 (game region; docs/TARGETS.md). Every name here is
 * derived. Their destructors are in leaf_006e1870.cpp. */
#ifndef TLG_GAME_OBJECT016C7810_H
#define TLG_GAME_OBJECT016C7810_H

#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_types.h"

/* derived names: an entry held by two lists of the owner below, each entry
 * keeping its place in each (-1 when it is in none): at +0x3c and +0x40 for
 * FUN_006e1870, at +0x38 and +0x3c for FUN_007b2350. The entries are the
 * classes whose vtables are at 0x16c7810 and 0x16c78d0
 * (config/vtables.derived.base.txt, stored by their constructors
 * FUN_0069b4c0 and FUN_004233f0 and by their destructors in leaf_006e1870.cpp), derived
 * from Object016b9108, each with a Name at +0x34 */
class Object016c7810 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016c7810();

    /* +0x24: flags; an entry whose parent has bit 0 set goes in its
     * owner's first list (FUN_006e15a0: `test byte [r15+0x24], 1`) */
    u32 flags24;
    /* +0x28: the parent entry, null from the constructor (FUN_0069b4c0:
     * `mov qword [rbx+0x28], 0`), held by a counted reference while the
     * entry is added (FUN_006e15a0) */
    Object016c7810 *parent28;

  private:
    u8 unknown30[0x4];
    Name name34; /* +0x34 */
    u8 unknown38[0x4];

  public:
    int index3c; /* +0x3c */
    int index40; /* +0x40 */
};

class Object016c78d0 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016c78d0();

    /* +0x24: flags; an entry whose parent has bit 0 set goes in its
     * owner's first list (FUN_007b2080: `test byte [r15+0x24], 1`) */
    u32 flags24;
    /* +0x28: the parent entry, null from the constructor (FUN_004233f0:
     * `mov qword [rbx+0x28], 0`), held by a counted reference while the
     * entry is added (FUN_007b2080) */
    Object016c78d0 *parent28;

  private:
    u8 unknown30[0x4];
    Name name34; /* +0x34 */

  public:
    int index38; /* +0x38 */
    int index3c; /* +0x3c */
};

#endif
