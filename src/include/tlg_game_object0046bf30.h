/* src/include/tlg_game_object0046bf30.h: the object a script function
 * finds through a node's grandchild record and its three references
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT0046BF30_H
#define TLG_GAME_OBJECT0046BF30_H

#include <stddef.h>

#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the node at +0x70 of the found object, a part found among
 * a node's children (FUN_004b02b0): bit 0 of +0x24 tested by FUN_004b0d60;
 * slot 37 takes a value (not traced) */
class Object0046bf30_70 : public Object016b85e0 /* derived name */
{
  public:
    virtual void slot10();          /* derived name; not traced */
    virtual void slot11();          /* derived name; not traced */
    virtual void slot12();          /* derived name; not traced */
    virtual void slot13();          /* derived name; not traced */
    virtual void slot14();          /* derived name; not traced */
    virtual void slot15();          /* derived name; not traced */
    virtual void slot16();          /* derived name; not traced */
    virtual void slot17();          /* derived name; not traced */
    virtual void slot18();          /* derived name; not traced */
    virtual void slot19();          /* derived name; not traced */
    virtual void slot20();          /* derived name; not traced */
    virtual void slot21();          /* derived name; not traced */
    virtual void slot22();          /* derived name; not traced */
    virtual void slot23();          /* derived name; not traced */
    virtual void slot24();          /* derived name; not traced */
    virtual void slot25();          /* derived name; not traced */
    virtual void slot26();          /* derived name; not traced */
    virtual void slot27();          /* derived name; not traced */
    virtual void slot28();          /* derived name; not traced */
    virtual void slot29();          /* derived name; not traced */
    virtual void slot30();          /* derived name; not traced */
    virtual void slot31();          /* derived name; not traced */
    virtual void slot32();          /* derived name; not traced */
    virtual void slot33();          /* derived name; not traced */
    virtual void slot34();          /* derived name; not traced */
    virtual void slot35();          /* derived name; not traced */
    virtual void slot36();          /* derived name; not traced */
    virtual void slot37(int value); /* derived name; not traced */
};

/* derived names: an object of the type D_57d79c0 points to (or of one
 * derived from it): a node at +0x28, a mode at +0x60, and what
 * FUN_004b0d60 found under the node's grandparent (FUN_004b02b0): two
 * parts at +0x68 and +0x70 and a component at +0x78, the flag at +0x64 set
 * once they are */
class Object0046bf30 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Object016b85e0 *node28; /* +0x28 */
    u8 unknown30[0x30];
    int mode60;                                       /* +0x60 */
    bool found64;                                     /* +0x64 */
    AtomicRef0045c470<Object016b85e0> part68;         /* +0x68 */
    AtomicRef0045c470<Object0046bf30_70> part70;      /* +0x70 */
    AtomicRef0045c470<Component00503fb0> component78; /* +0x78 */
};

static_assert(offsetof(Object0046bf30, found64) == 0x64 &&
                  offsetof(Object0046bf30, component78) == 0x78,
              "Object0046bf30");

/* the parts and the component under the node (leaf_004b02b0.cpp): true and
 * the three stored when all three are found, the three cleared first */
bool FUN_004b02b0(Object016b85e0 *node, Object016b9108 **second, Object016b9108 **first,
                  Component00503fb0 **component); /* derived name */

/* the three looked up again unless they are found and usable
 * (leaf_004b0d60.cpp) */
void FUN_004b0d60(Object0046bf30 *object); /* derived name */

#endif
