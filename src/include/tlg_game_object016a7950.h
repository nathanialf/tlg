/* src/include/tlg_game_object016a7950.h: the class of the vtable at
 * 0x16a7950 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A7950_H
#define TLG_GAME_OBJECT016A7950_H

/* derived names: a class of one pointer, its vtable, whose destructor does
 * nothing (slot 0 the complete destructor 0x228d70, slot 1 the deleting one
 * 0x228d80) and whose slot 2 is FUN_00228a80, luaCommand. One instance is static, at
 * 0x57ca6f0, built by FUN_00228600 and handed to FUN_00c521e0 by
 * FUN_002256f0. */
class Object016a7950 /* derived name */
{
  public:
    /* written out: the static instance's vtable is stored when its unit's
     * initializer runs (`lea rax, [0x16a7960]; mov [0x57ca6f0], rax`), where
     * an implicit constructor leaves it in the data */
    Object016a7950() {}

    virtual ~Object016a7950();
    /* slot 2, 0x228a80 (leaf_00228a80.cpp): a script command line run, 1
     * when it was this class's */
    virtual int luaCommand(const char *line); /* derived name */
};

#endif
