/* src/include/tlg_game_object016bd480.h: the class whose vtable is at
 * 0x16bd480 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016BD480_H
#define TLG_GAME_OBJECT016BD480_H

#include "tlg_types.h"
#include "tlg_game_object016b7670.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_shared.h"

/* derived names: a record of Object016bd480, 0xb0 bytes: 0xa0 bytes zeroed by
 * the creator, then the shared object it holds (+0xa0); the rest is not
 * traced */
struct Record016bd480 /* derived name */
{
    Record016bd480() : unknown0() {}

    u8 unknown0[0xa0];
    SharedRef00901550<JsUnknown> shared; /* +0xa0 */
    u8 unknowna8[0x8];
};

/* derived name: the layer of a material definition (its +0x40, registered as
 * "MaterialDefinitionLayer"), whose +0x58 being set asks for the second row
 * of buffers (not traced) */
struct Layer00df9d80 : Object016b9108 {
    u8 unknown24[0x34]; /* from the root class's end, +0x24 */
    void *unknown58;    /* +0x58 */
};

/* derived names: the class whose vtable is at 0x16bd480
 * (config/vtables.derived.base.txt), over Object016b7670. 0x500 bytes (`mov
 * edi, 0x500` before operator new in FUN_00d418a0, where its constructor is
 * inlined after the base's FUN_00bc3620: the records zeroed, +0x440 and
 * +0x444 zero, +0x448 one, the buffers and their ints zero). The destructor
 * is the class's key function (leaf_00df9a60.cpp), so that unit emits the
 * vtable and the destructors. */
class Object016bd480 : public Object016b7670 /* derived name */
{
  public:
    /* in line in FUN_00d418a0 (0xd41bd4 to 0xd41d57) and FUN_00d41de0 */
    Object016bd480()
        : unknown440(0), unknown444(0), unknown448(1), buffer4e0(0), unknown4e8(0), buffer4f0(0),
          unknown4f8(0)
    {
    }

    virtual ~Object016bd480();

    /* derived name: a definition's object made, its records' buffers with it,
     * and kept by the definition. In line in FUN_00d418a0 (0xd41bc7 to
     * 0xd41d6b), FUN_00d41de0 (0xd41f37 to 0xd420fe) and FUN_00d2d0e0
     * (0xd2db10 to 0xd2dcc0) */
    static Object016bd480 *make(Object016b8b70 *definition)
    {
        Object016bd480 *object = new Object016bd480;
        object->FUN_00df9d80(definition);
        definition->setObject(object);
        return object;
    }

    /* derived name: the buffers are to be written again (0xd41d77) */
    void setChanged()
    {
        unknown448 = 1;
    }

    /* derived name: whether they are (0xd2daf1) */
    bool isChanged() const
    {
        return unknown448 != 0;
    }

    /* derived name: the buffers written from the definition (not written) */
    void FUN_00df9f50(Object016b8b70 *definition);

    /* derived name: the records' constant buffers made (leaf_00df9d80.cpp) */
    void FUN_00df9d80(Object016b8b70 *definition);

  private:
    /* +0x20: two rows of three records; the second row's shared objects
     * are dropped by the destructor's body only while +0x444 is set */
    Record016bd480 records20[2][3];
    int unknown440; /* +0x440: zero from the creator; not traced */
    int unknown444; /* +0x444: zero from the creator; not traced */
    int unknown448; /* +0x448: one from the creator; not traced */
    u8 unknown44c[0x4];
    u8 unknown450[0x90]; /* +0x450: zeroed by FUN_00df9d80; not traced */
    u8 *buffer4e0;       /* +0x4e0: deleted (operator delete[]) by the destructor */
    int unknown4e8;      /* +0x4e8: zero from the creator; not traced */
    u8 *buffer4f0;       /* +0x4f0: deleted (operator delete[]) by the destructor */
    int unknown4f8;      /* +0x4f8: zero from the creator; not traced */
};

#endif
