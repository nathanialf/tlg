/* src/include/tlg_game_object01499f30.h: the render's object over
 * Object0130acb0 whose vtable is the row _ZTV14Object01499f30 (0x16c3b90,
 * config/vtables.derived.base.txt), and the class over it whose vtable is
 * _ZTV14Object016c3b40 (0x16c3b40), the one the device's creator 0x130a930
 * makes (kind 0x1a). No string names either class; every name here is
 * derived.
 *
 * Object01499f30's slots 3 to 5 (0x131f290, 0x131f2c0, 0x131f300) are read
 * by the description's kind at +0x34 and call the context's slots with the
 * block at +0x40; its slots 6 and 7 are empty (the shared body 0x1af750).
 * Object016c3b40 overrides slots 6 and 7 (0x131f240, 0x131f270) and keeps
 * the rest. Neither declares a destructor: their complete destructors are
 * the base's vptr store and a jump to 0x130acb0 (0x1499f30, 0x1499f40 in the
 * stretch of inline functions), the derived class's folded onto the base's.
 * The contexts' slots 4, 12 and 13 forward to slots 3, 4 and 5 here
 * (JsContext's Begin, End and GetData, tlg_game_jscontext.h): this is the
 * query those take. */
#ifndef TLG_GAME_OBJECT01499F30_H
#define TLG_GAME_OBJECT01499F30_H

#include "tlg_types.h"

#include "tlg_game_object0130acb0.h"
#include "tlg_game_object05adaaa8.h"

/* derived names: the description the creator copies whole into +0x34 (8
 * bytes); the kind picks the block the object writes (0x100 bytes for 1
 * and 5, 8 for 2) */
struct QueryDesc01499f30 {
    u32 Query;     /* +0x0 */
    u32 MiscFlags; /* +0x4: not read */
};

/* the context the slots call: JsContext's slots 28 to 32
 * (tlg_game_jscontext.h) */
class JsContext;

/* derived name: the class of the four bytes at +0x30 of Object01499f30,
 * which neither the creator (0x130a930, inlining the constructor) nor any
 * slot (0x131f240 to 0x131f330) writes or reads; its destructor is defined
 * in another unit (member01499f30.cpp) with an empty body. The complete
 * destructor 0x1499f30 shows the call: in the unit's own compile the
 * member's destructor body is not visible, so clang keeps the class's vptr
 * store (CGClass.cpp 3.7.1 lines 1356-1368 and 1301,
 * CanSkipVTablePointerInitialization, FieldHasTrivialDestructorBody; Decl.cpp
 * 2379-2391, hasTrivialBody false without a body), and the link inlines the
 * empty call: `lea; mov [rdi], rax; jmp 0x130acb0` (the 0xcef1f0 shape,
 * tlg_game_listslot.h). */
struct Member01499f30 { /* derived name */
    ~Member01499f30();

    u32 unknown0;
};

class Object01499f30 : public Object0130acb0 /* derived name */
{
  public:
    /* derived name: inlined by the creator (0x130a930), no block yet */
    explicit Object01499f30(u32 kind) : Object0130acb0(kind)
    {
        block = nullptr;
    }

    /* slot 3 (0x131f290): the context's slot 29 with the block for the
     * kinds 1 and 5 */
    virtual void Begin(JsContext *context); /* derived name */
    /* slot 4 (0x131f2c0): the context's slot 30 for the kinds 1 and 5, its
     * slot 28 for the kind 2, with the block */
    virtual void End(JsContext *context); /* derived name */
    /* slot 5 (0x131f300): the result read from the block by the kind, -2
     * for an unknown one; not written */
    virtual int FUN_0131f300(JsContext *context, void *data, u32 size, u32 flags);

    /* slots 6 and 7: empty here (0x1af750), Object016c3b40's */
    virtual void slot6(JsContext *context, bool flag) /* derived name */ {}

    virtual void slot7(JsContext *context) /* derived name */ {}

  protected:
    Member01499f30 unknown30; /* +0x30: not written by the creator */
    QueryDesc01499f30 desc;   /* +0x34 (derived name) */
    void *block;              /* +0x40: the device's onion memory (derived name) */
};

class Object016c3b40 : public Object01499f30 /* derived name */
{
  public:
    /* derived name: the kind 0x1a */
    Object016c3b40() : Object01499f30(0x1a) {}

    /* derived name: the description copied and the block its kind writes
     * taken from the device's onion memory (the label 6); false for the
     * kinds 6 to 15 */
    bool Initialize(const QueryDesc01499f30 &queryDesc)
    {
        desc = queryDesc;
        switch (desc.Query) {
        case 1:
        case 5:
            block = D_5adaaa8->AllocateOnionMemory(256, 8, 6);
            break;
        case 2:
            block = D_5adaaa8->AllocateOnionMemory(8, 8, 6);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            return false;
        }
        return true;
    }

    /* slot 6 (0x131f240): the context's slot 31 with the flag and the block
     * when +0x48 is 5 */
    void slot6(JsContext *context, bool flag); /* derived name */
    /* slot 7 (0x131f270): the context's slot 32 when +0x48 is 5 */
    void slot7(JsContext *context); /* derived name */

    /* derived names: the kind at +0x48 and the block, as the device
     * context's slot 14 reads them (JsDeviceContextBase::setPredication) */
    int getUnknown48() const
    {
        return unknown48;
    }

    void *getBlock() const
    {
        return block;
    }

  private:
    int unknown48; /* +0x48 */
};

#endif
