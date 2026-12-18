/* src/include/tlg_game_owner006e1870.h: the owners of the two entry classes
 * (tlg_game_object016c7810.h, tlg_game_charactercontrollerext.h) and the object that holds them (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OWNER006E1870_H
#define TLG_GAME_OWNER006E1870_H

#include "tlg_game_array.h"
#include "tlg_game_charactercontrollerext.h"
#include "tlg_game_object016c7810.h"
#include "tlg_game_type.h"
#include "tlg_types.h"

/* derived names: the two lists, at +0x10 and +0x28 */
template <class T> struct Owner006e1870 { /* derived name */
    u8 unknown0[0x10];
    Array05943280<T *> first;  /* +0x10 */
    Array05943280<T *> second; /* +0x28 */
};

/* derived names: the object the pointer at 0x57c9390 holds, as the
 * entries' destructors (leaf_006e1870.cpp) read it: the owners of the two classes' lists at +0x20
 * and +0x28 */
struct Object057c9390 { /* derived name */
    u8 unknown0[0x20];
    Owner006e1870<Object016c78d0> *unknown20; /* +0x20 */
    Owner006e1870<ControllerExt> *unknown28;  /* +0x28 */
};

extern Object057c9390 *D_57c9390;

/* derived name: Object016c78d0's type (stored by 0x7b1bb7; the debug
 * command "removeSensor" looks its entry up by it, 0x203c30) */
extern Type00503fb0 *D_5819100;

/* derived names: an entry taken out of its owner's lists
 * (leaf_006e1870.cpp) */
void FUN_006e1870(Owner006e1870<ControllerExt> *owner, ControllerExt *entry);
void FUN_007b2350(Owner006e1870<Object016c78d0> *owner, Object016c78d0 *entry);

/* derived name: the owner's tick (leaf_006e1870.cpp) */
void FUN_007b23f0(Owner006e1870<Object016c78d0> *owner);

/* derived names: an entry put in its owner's lists (leaf_006e1870.cpp) */
void FUN_006e15a0(Owner006e1870<ControllerExt> *owner, ControllerExt *entry);
void FUN_007b2080(Owner006e1870<Object016c78d0> *owner, Object016c78d0 *entry);

inline ControllerExt::ControllerExt(const Name &name)
    : Object01343880(name), hasFocus(0), index3c(-1), index40(-1)
{
    FUN_006e15a0(D_57c9390->unknown28, this);
}

inline Object016c78d0::Object016c78d0(const Name &name)
    : Object01343880(name), index38(-1), index3c(-1), unknown40(0), unknown44(0), flags48(0)
{
    FUN_007b2080(D_57c9390->unknown20, this);
}

inline CharacterControllerExt::CharacterControllerExt(const Name &name)
    : ControllerExt(name), characterControllerFlags(0)
{
    proxyCommands.clear(32);
    requestControlCommands.clear(32);
    controlCommands.clear(32);
    characterControllerFlags |= 1;
}

#endif
