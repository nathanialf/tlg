/* src/include/tlg_game_object016a76d0.h: the class whose vtable is at
 * 0x16a76d0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016A76D0_H
#define TLG_GAME_OBJECT016A76D0_H

/* derived names: the game command "trico", a vptr alone: its one object is at
 * 0x57c98e0, made by its file's static initializer (FUN_002030d0) and entered
 * under its name by FUN_001bd010 (0x1db07a, FUN_00c521e0's third argument, as
 * the commands of func_00cbb000.cpp). The destructor does nothing, so the
 * object registers none at exit. */
class Object016a76d0 /* derived name */
{
  public:
    Object016a76d0() {}

    virtual ~Object016a76d0(); /* leaf_00204060.cpp */
    /* FUN_00203850: the command run, given its text; not written */
    virtual int run(const char *command); /* derived name */
};

#endif
