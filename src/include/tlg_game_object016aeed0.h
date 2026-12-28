/* src/include/tlg_game_object016aeed0.h: the class whose vtable is at 0x16aeed0
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AEED0_H
#define TLG_GAME_OBJECT016AEED0_H

#include "tlg_game_array.h"
#include "tlg_game_list0138c3b0.h"
#include "tlg_game_name.h"
#include "tlg_game_object016c81c0.h"

/* derived names: the class whose vtable is at 0x16aeed0
 * (config/vtables.derived.base.txt, stored by FUN_00844410 FUN_00844590), 0x120 bytes
 * (`mov edi, 0x120` before operator new in its creator FUN_00840e30),
 * derived from Object016c81c0 (its constructor 0x844410 first calls 0xd68470, that
 * class's constructor, with the colour 0xff707070, group 11 and id 54).
 * The field names are the type registration's (the records before the
 * creator's registration call). Its constructor and its destructor
 * FUN_00844590, the key function, are in leaf_00844590.cpp. */
class Object016aeed0 : public Object016c81c0 /* derived name */
{
  public:
    Object016aeed0(const Name &name); /* 0x844410, its row named after it (D15) */
    virtual ~Object016aeed0();

  private:
    ObjectList00ce2900<LinkedEntity0138c3b0> list98; /* +0x98: emptied first by the destructor */
    /* +0xd0: emptied to no block by the destructor; its elements not
     * traced; the lock word at +0xe4 made free after the owner's index */
    Array01343a80<void *> arrayd0;
    int ViewerMode;       /* +0xe8: "ViewerMode" */
    int DepthTest;        /* +0xec: "DepthTest" */
    Name Display_Tag;     /* +0xf0: "Display_Tag" */
    Name Display_OnEnter; /* +0xf4: "Display_OnEnter" */
    Name Display_OnLeave; /* +0xf8: "Display_OnLeave" */
    Name Display_Filter;  /* +0xfc: "Display_Filter" */
    Name tag100;          /* +0x100: "_tag_" from the constructor; not traced */
    Name tag104;          /* +0x104: "_tag_" from the constructor; not traced */
    Name tag108;          /* +0x108: "_tag_" from the constructor; not traced */
    Name tag10c;          /* +0x10c: "_tag_" from the constructor; not traced */
    int unknown110;       /* +0x110: 0 from the constructor; not traced */
    Name name114;         /* +0x114: not traced */
    int unknown118;       /* +0x118: 0 from the constructor; not traced */
    int unknown11c;       /* +0x11c: 0 from the constructor; not traced */
};

#endif
