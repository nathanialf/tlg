/* src/include/tlg_game_object00bedb00.h: the task of the jobs FUN_013a4b10
 * makes and the objects it runs on (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT00BEDB00_H
#define TLG_GAME_OBJECT00BEDB00_H

#include "tlg_game_job00d680b0.h"
#include "tlg_types.h"

/* derived names: the object a task runs on: slot 10 called with the task's
 * float when the int at +0x30 is set and bit 2 of the flags at +0x4c is
 * clear (FUN_00bedad0) */
class Base00bedad0 /* derived name */
{
  public:
    virtual void slot0();             /* derived name; not traced */
    virtual void slot1();             /* derived name; not traced */
    virtual void slot2();             /* derived name; not traced */
    virtual void slot3();             /* derived name; not traced */
    virtual void slot4();             /* derived name; not traced */
    virtual void slot5();             /* derived name; not traced */
    virtual void slot6();             /* derived name; not traced */
    virtual void slot7();             /* derived name; not traced */
    virtual void slot8();             /* derived name; not traced */
    virtual void slot9();             /* derived name; not traced */
    virtual void slot10(float value); /* derived name */
};

struct Target00bedad0 : Base00bedad0 { /* derived name */
    u8 unknown8[0x28];
    int unknown30;
    u8 unknown34[0x18];
    u32 unknown4c;
};

/* derived names: the task as the job's function FUN_00bedad0 reads it: the
 * object at +0x10, the float at +0x18 */
struct Record00bedad0 { /* derived name */
    u8 unknown0[0x10];
    Target00bedad0 *unknown10;
    float unknown18;
};

void FUN_00bedad0(Record00bedad0 *record); /* derived name */

/* derived names: the task (vtable 0x16b7c78, stored by FUN_013a4b10: its
 * own destructors, the complete one empty, FUN_00bedb00, and the deleting
 * one FUN_00bedb10): the object at +0x10 and the float at +0x18 */
class Object00bedb00 : public JobTask00d680b0 /* derived name */
{
  public:
    Object00bedb00(Target00bedad0 *target, float value) : target(target), value(value) {}

    virtual ~Object00bedb00();

    Target00bedad0 *target; /* +0x10 */
    float value;            /* +0x18 */
};

#endif
