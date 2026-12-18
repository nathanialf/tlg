/* src/include/tlg_game_object016cea00.h: the four tables of named values of
 * the "PAPackage" enumerations (game region; docs/TARGETS.md), each a
 * guarded static of FUN_00af1a70. Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CEA00_H
#define TLG_GAME_OBJECT016CEA00_H

#include "tlg_game_namelist.h"

/* derived names: the class whose vtable is at 0x16cea00
 * (config/vtables.derived.base.txt, stored by FUN_00af1a70 at 0xaf1c25 into
 * its static 0x582fee8): a list of 41 named values from +0x14, its count at
 * +0x10, held in a NamedValueList013883d0. Its slot 2 is FUN_013883d0's
 * append; its destructor is defined in leaf_0138eac0.cpp. */
class Object016cea00 /* derived name */
{
  public:
    /* empty: the two ints, the count and the first name one 16-byte store
     * ({0, 4, 0, 0} from 0x153fdc0 at 0xaf1c2c), then the other 40 names
     * cleared (0xaf1c34 to 0xaf1dba) */
    Object016cea00() : unknown8(0), unknownC(4) {}

    /* the key function (leaf_0138eac0.cpp) */
    virtual ~Object016cea00();

    /* slot 2: appends a name and its int (the body FUN_013883d0's; the
     * linker folded the classes' copies) */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled (0xaf1dd5) */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    int unknown8;                    /* +0x8 */
    int unknownC;                    /* +0xc */
    NamedValueList013883d0<41> list; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16cea48
 * (config/vtables.derived.base.txt, stored by FUN_00af1a70 at 0xaf33d7 into
 * its static 0x5830050): a list of 71 named values, Object016cea00's form;
 * its destructor is defined in leaf_0138eb40.cpp. */
class Object016cea48 /* derived name */
{
  public:
    /* empty: {0, 4, 0, 0} from 0x153fdc0 (0xaf33c8), the other names cleared */
    Object016cea48() : unknown8(0), unknownC(4) {}

    /* the key function (leaf_0138eb40.cpp) */
    virtual ~Object016cea48();

    /* slot 2: FUN_013883d0's append */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    int unknown8;                    /* +0x8 */
    int unknownC;                    /* +0xc */
    NamedValueList013883d0<71> list; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16cea90
 * (config/vtables.derived.base.txt, stored by FUN_00af1a70 at 0xaf5cba into
 * its static 0x58302a8): a list of 13 named values, Object016cea00's form;
 * its destructor is defined in leaf_0138ebc0.cpp. */
class Object016cea90 /* derived name */
{
  public:
    /* empty: {0, 4, 0, 0} from 0x153fdc0 (0xaf5cab), the other names cleared */
    Object016cea90() : unknown8(0), unknownC(4) {}

    /* the key function (leaf_0138ebc0.cpp) */
    virtual ~Object016cea90();

    /* slot 2: FUN_013883d0's append */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    int unknown8;                    /* +0x8 */
    int unknownC;                    /* +0xc */
    NamedValueList013883d0<13> list; /* +0x10 */
};

/* derived names: the class whose vtable is at 0x16cead8
 * (config/vtables.derived.base.txt, named by its complete destructor
 * 0x138ec40; FUN_00af1a70 stores it at 0xaf68f9 into its static 0x5830388,
 * 0x20 bytes to the next guard): a list of one named value, Object016cea00's
 * form, the constructor one 16-byte store ({0, 4, 0, 0} from 0x153fdc0 at
 * 0xaf6900); its destructor is defined in leaf_0138ec40.cpp. */
class Object0138ec40 /* derived name */
{
  public:
    Object0138ec40() : unknown8(0), unknownC(4) {}

    /* the key function (leaf_0138ec40.cpp) */
    virtual ~Object0138ec40();

    /* slot 2: FUN_013883d0's append */
    virtual void add(const Name &name, unsigned value); /* derived name */

    /* the count, read before the list is filled */
    unsigned size() const
    {
        return list.count;
    } /* derived name */

  private:
    int unknown8;                   /* +0x8 */
    int unknownC;                   /* +0xc */
    NamedValueList013883d0<1> list; /* +0x10 */
};

#endif
