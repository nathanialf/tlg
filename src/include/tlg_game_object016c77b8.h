/* src/include/tlg_game_object016c77b8.h: the class whose vtable is at
 * 0x16c77b8 and the class at 0x16abea0 derived from it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016C77B8_H
#define TLG_GAME_OBJECT016C77B8_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object0135f9e0.h"
#include "tlg_game_object016b85e0.h"

/* derived name: the kind of pool the class below refers to; nothing of it
 * is traced but its base */
class Pool016c77b8 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16c77b8
 * (config/vtables.derived.base.txt, stored by its complete destructor
 * 0x6180c0 and by the constructor of the class at 0x16abea0, 0x6187d0),
 * derived from Object016b9108 (its destructor ends in that class's: the
 * vptr 0x16b9118). 0x30 bytes of data: a counted reference to a pool at
 * +0x28, which the destructor gives up (PoolRef01343090::shutdown()) before
 * the reference itself is released (leaf_006180c0.cpp). Slot 5,
 * FUN_006182f0, is its own (both vtables hold it). */
class Object016c77b8 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator of the class below, FUN_006187d0: the vptr,
     * the reference null, then a pool made for no parent (`call 0x2054d0`
     * at 0x6188fa) */
    Object016c77b8(const Name &name) : Object016b9108(name)
    {
        pool.make(0, 0);
    }

    virtual ~Object016c77b8();   /* 0x6180c0 */
    virtual void FUN_006182f0(); /* derived name; slot 5 */

  private:
    u8 unknown24[0x4];

  protected:
    PoolRef01343090<Pool016c77b8> pool; /* +0x28 */
};

/* derived names: the class whose vtable is at 0x16abea0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_006187d0
 * and its complete destructor 0x618980), GcObjVolEditor by its registration
 * (0x580ef28: 0x58 bytes, parent CameraEditor, FUN_005fb1d0 0x6065e9): the
 * registered editorName at +0x30 (slot 6, FUN_00618b00, reads its record),
 * Entity and ObjectArray references at +0x38 and +0x40, axisLength,
 * noteLength, dispFlags and dispAttr. */
class Object016abea0 : public Object016c77b8 /* derived name */
{
  public:
    /* inlined in the creator FUN_006187d0: after the base's, the vptr, the
     * name and the references empty, the lengths 2 and 1, the flags 50 and
     * the attribute 1 (one quadword, 0x61893c), then bit 1 of the pool's
     * flags cleared (0x618944) */
    Object016abea0(const Name &name)
        : Object016c77b8(name), axisLength(2.0f), noteLength(1.0f), dispFlags(50), dispAttr(1)
    {
        pool.get()->flags &= ~2u;
    }

    virtual ~Object016abea0();

    Name editorName;                           /* +0x30: registered */
    AtomicRef0045c470<Object016b85e0> entity;  /* +0x38: "Entity", the joint worked on */
    AtomicRef0045c470<Object0135f9e0> volumes; /* +0x40: "ObjectArray", the first member released */
    float axisLength;                          /* +0x48: registered */
    float noteLength;                          /* +0x4c: registered */
    u32 dispFlags;                             /* +0x50: registered */
    u32 dispAttr;                              /* +0x54: registered */
};

extern Type00503fb0 *D_580ef28;

/* derived name: the editor's volumes made anew from the ones its node holds
 * (leaf_00618ba0.cpp) */
void FUN_00618ba0(Object016abea0 *editor);

/* CameraEditorMngr by its registration (0x40 bytes, FUN_005fb1d0 0x604baf):
 * the editors, registered "CameraEditor", at +0x28 */
class CameraEditorMngr : public Object016b9108
{
  public:
    /* the first editor of a type, null for none: the type is read before
     * the walk (0x618e0e, ahead of the array's pointer at 0x618e15) */
    Object016c77b8 *editor(const Type00503fb0 *type) const /* derived name */
    {
        for (unsigned i = 0; i < editors.size(); ++i) {
            Object016c77b8 *editor = editors.at(i).get();
            if (editor->type == type)
                return editor;
        }
        return 0;
    }

    u8 unknown24[0x4];
    Array05943280<Ref00503fb0<Object016c77b8>> editors; /* +0x28 */
};

#endif
