/* src/include/tlg_game_object016ab758.h: the class whose vtable is at
 * 0x16ab758 (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_OBJECT016AB758_H
#define TLG_GAME_OBJECT016AB758_H

#include "tlg_game_object016b7938.h"

/* derived names: the classes of the references of Object016ab758's five
 * arrays whose destructors are in line in its own (cookbook 6801): each
 * one no other array holds */
struct Element0057def0a : Object016b9108 {}; /* +0xa8 */

struct Element0057def0b : Object016b9108 {}; /* +0xd8 */

struct Element0057def0c : Object016b9108 {}; /* +0xf0 */

struct Element0057def0d : Object016b9108 {}; /* +0x108 */

struct Element0057def0e : Object016b9108 {}; /* +0x120 */

/* derived names: the class whose vtable is at 0x16ab758
 * (config/vtables.derived.base.txt, stored by FUN_0057cf50 FUN_0057def0),
 * derived from Object016b7938, the type registered as CustomAnimationClip
 * (0x138 bytes; parent AnimationClip, FUN_005ccd60 at 0x5cd99a); its fields
 * are traced where its destructor tears them down and its creator builds
 * them */
class Object016ab758 : public Object016b7938 /* derived name */
{
  public:
    /* inlined in its creator FUN_0057cf50 (leaf_0057cf50.cpp): Object016b7938's
     * constructor, the vptr (0x16ab768 at 0x57d13a), the name at +0xa0, the
     * six arrays with their heaps, then 0x28 at +0x24 again (0x57d2ac) */
    Object016ab758(const Name &name) : Object016b7938(name)
    {
        unknown24 = 0x28;
    }

    virtual ~Object016ab758();         /* FUN_0057def0 */
    virtual int slot9(void *argument); /* derived name: FUN_0057de00 */

  private:
    Name namea0; /* +0xa0 */
    u8 unknowna4[0x4];
    Array01343a80<Ref00503fb0<Element0057def0a>> objectsa8;  /* +0xa8 */
    Array01343a80<Ref00503fb0<Object016b9108>> objectsc0;    /* +0xc0 */
    Array01343a80<Ref00503fb0<Element0057def0b>> objectsd8;  /* +0xd8 */
    Array01343a80<Ref00503fb0<Element0057def0c>> objectsf0;  /* +0xf0 */
    Array01343a80<Ref00503fb0<Element0057def0d>> objects108; /* +0x108 */
    Array01343a80<Ref00503fb0<Element0057def0e>> objects120; /* +0x120 */
};

#endif
