/* src/include/tlg_game_object016abd90.h: the class of the vtable at
 * 0x16abd90 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016ABD90_H
#define TLG_GAME_OBJECT016ABD90_H

/* derived names: a class whose destructor does nothing, the vtable at
 * 0x16abd90: slot 0 the complete destructor (0x616f30), slot 1 the deleting
 * one (operator delete of the object), slot 2 FUN_00616d40. One instance is
 * static, at 0x580e6b0, built by FUN_006151c0. */
class Object016abd90 /* derived name */
{
  public:
    /* written out: the static instance's vtable is stored when its unit's
     * initializer runs (`lea rax, [0x16abda0]; mov [0x580e6b0], rax`), where
     * an implicit constructor leaves it in the data */
    Object016abd90() {}

    virtual ~Object016abd90();

    /* whether a text has more than one word, as an int (`movzx eax, al`
     * at 0x616e4f, after the two ways join) (derived name) */
    virtual int slot2(const char *text);
};

#endif
