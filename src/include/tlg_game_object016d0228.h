/* src/include/tlg_game_object016d0228.h: the object the renderer is given
 * as its owner (0x5835fc0, stored at +0x3a0 of the renderer at 0xb8a6fb;
 * game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016D0228_H
#define TLG_GAME_OBJECT016D0228_H

/* derived names: a class of virtual functions over the game's object at
 * 0x5938c40, each handing its argument on to the member at +0x28; no field
 * (its one instance, 0x5835fc0, is followed by the affinity mask at
 * 0x5835fd0). The vtable is at 0x16d0228, stored by FUN_00b98590; the
 * destructor does nothing (slot 0, the shared empty body 0x1af750), and no
 * destructor is registered for the static instance, whose vptr the
 * initializer stores at run time (0xb9877b): the constructor is written. */
class Object016d0228 /* derived name */
{
  public:
    Object016d0228() {}

    virtual ~Object016d0228() {}

    virtual void FUN_0139dfb0(void *argument);
    virtual void FUN_0139dfd0(void *argument);
    virtual void FUN_0139dff0(void *argument);
    virtual long FUN_0139e010();
    virtual void FUN_0139e030(void *argument);
};

#endif
