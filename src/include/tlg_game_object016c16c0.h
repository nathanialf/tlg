/* src/include/tlg_game_object016c16c0.h: the class whose vtable is at
 * 0x016c16c0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C16C0_H
#define TLG_GAME_OBJECT016C16C0_H

#include "tlg_game_node.h"
#include "tlg_game_object00c1b7f0.h"
#include "tlg_game_object01439e30.h"

class Base016b4560;     /* tlg_game_base016b4560.h */
struct Context016b4560; /* tlg_game_base016b4560.h */

/* derived names: the class whose vtable is at 0x016c16c0
 * (config/vtables.derived.base.txt, stored by FUN_01142c80), over
 * Object00c1b7f0 and Object013cd320: its destructor FUN_011436d0 calls
 * 0x13cd320 and ends in a jump to 0xc1b7f0. Its creator FUN_01142b20 takes the
 * first type of the pair at 0x5ad3be8. Traced only where
 * FUN_01149b30 reads it. */
class Object016c16c0 : public Object00c1b7f0, public Object013cd320 /* derived name */
{
  public:
    /* FUN_01142c80 (func_0114ccd0.cpp, the unit whose VECTOR_W it reads) */
    Object016c16c0(const Name &name);

    virtual ~Object016c16c0();

  private:
    u8 unknown194
        [0x24]; /* +0x194: in the tail padding of Object013cd320; zero from the constructor; not traced */

  public:
    AtomicRef0045c470<Object016b9108> owner; /* +0x1b8: the owner, a counted reference */

  private:
    u8 unknown1c0[0xc]; /* +0x1c0: zero from the constructor; not traced */
    float unknown1cc;   /* +0x1cc: 45 from the constructor */
    float unknown1d0;   /* +0x1d0: 90 */
    float unknown1d4;   /* +0x1d4: 1.15 */
    float unknown1d8;   /* +0x1d8: 1.35 */
    float unknown1dc;   /* +0x1dc: 0.4 */
    float unknown1e0;   /* +0x1e0: 0.5 */
    float unknown1e4;   /* +0x1e4: 0.25 */
    float unknown1e8;   /* +0x1e8: 10 */
    float unknown1ec;   /* +0x1ec: 20 */
    Name name1f0;       /* +0x1f0: released by the destructor */
    bool unknown1f4;    /* +0x1f4: false from the constructor; not traced */
    int unknown1f8;     /* +0x1f8: -1 from the constructor; not traced */
    int unknown1fc;     /* +0x1fc: -1 from the constructor; not traced */
    int active200;      /* +0x200: cleared by the destructor where it is set */
    int unknown204;     /* +0x204: zero from the constructor; not traced */

  public:
    Registry00f516f0 *registry; /* +0x208: the array this object is entered in, or null */
    Base016b4560 *maker;        /* +0x210: the object whose slot 5 made it (FUN_01149790) */
    /* +0x218: a counted reference, the group of the context it was made in */
    AtomicRef0045c470<Object016b9108> held;

  private:
    void *unknown220; /* +0x220: null from the constructor; not traced */
    void *unknown228; /* +0x228: null from the constructor; not traced */
    u8 unknown230[0x10];
    Object016d5e60 part240; /* +0x240: a member whose destructor is held inlined */
    /* +0x740: two members destroyed by FUN_01439e30, the second first (`lea
     * rbx, [r14+0x740]` before the first call) */
    Track016d5eb8 parts740[2];

  public:
    /* called by its maker's slot 5 with the context (FUN_01149790); not traced */
    void FUN_01143a30(Context016b4560 *context); /* derived name */
};

#endif
