/* src/include/tlg_game_object00eb2af0.h: the physics object whose destructor
 * is 0xeb2af0 and its base (moved from leaf_00eb2af0.cpp for the class at
 * 0x16c9f40, leaf_00eaffe0.cpp, which derives from it). */
#ifndef TLG_GAME_OBJECT00EB2AF0_H
#define TLG_GAME_OBJECT00EB2AF0_H

#include "tlg_lib_unknown.h"
#include "tlg_game_creation.h"
#include "tlg_game_listslot.h"
#include "tlg_game_rigidbodyext.h"

/* derived names: the physics record the object below holds at +0x28: its
 * world at +0x38 and the lock at +0x70 taken around a change to it */
struct Record00eb2af0 { /* derived name */
    u8 unknown0[0x38];
    hknpWorld *world; /* +0x38: the worlds, 0x720 bytes each (slot 6 indexes them) */
    u8 unknown40[0x30];
    Lock059458a4 lock; /* +0x70 */
};

/* derived name: what slots 6 and 8 of the class below are given: the index
 * of a world at +0xc */
struct Argument00eb2af0 { /* derived name */
    u8 unknown0[0x8];
    int unknown8;   /* +0x8: slot 8 at 0xeb3aa0 answers 1 at once when it is set */
    unsigned index; /* +0xc */
};

/* derived names: the base whose vtable is at 0x16b97f8 (leaf_00cef230.cpp,
 * its destructor defined empty there) */
class Object00cef230 /* derived name */
{
  public:
    virtual ~Object00cef230();

    /* the component's link and this object's dropped together (0x13b0616) */
    void detach() /* derived name */
    {
        if (ext20) {
            ext20->body = 0;
            ext20 = 0;
        }
    }

    ListLink<Object00cef230> slot; /* +0x8 */
    u8 unknown18[0x8];
    PhysicsExt *ext20; /* +0x20: the component whose body this is (slot 8 at 0xeb3aa0 reads it) */
    Record00eb2af0 *record28; /* +0x28 */
    u32 unknown30;
};

/* derived names: the class whose vtable is at 0x16be8f8
 * (config/vtables.derived.base.txt, stored by FUN_00eb2af0 only). Its
 * complete destructor FUN_00eb2af0: under the record's lock, with a body
 * (its id at +0x34 not 0x7fffffff, the invalid id), clears the body's user
 * data and removes it from the world (hknpWorld::FUN_0004e980 with the one
 * id and 0), then runs its base's destructor (the base's vtable stored).
 * FUN_00eb2c70, slot 1, is the deleting one. The class is named after its
 * destructor's row (D15; leaf_013cc9e0.cpp derives from it), while the
 * vtable's row names Object016be8f8: one of the two is renamed when the
 * complete destructor is claimed. */
class Object00eb2af0 : public Object00cef230 /* derived name */
{
  public:
    virtual ~Object00eb2af0();
    /* derived names: slot 2 (0xeb2f20), slot 6 (0xeb2f70) and slot 8
     * (0xeb3470), defined in leaf_00eb2f70.cpp */
    virtual int hasNoBody();
    virtual void slot3(); /* derived name; 0xeb2c90, not traced */
    virtual void slot4(); /* derived name; an empty body here, not traced */
    virtual void slot5(); /* derived name; 0xeb2de0, not traced */
    virtual int updateValid(const Argument00eb2af0 *argument);
    virtual void slot7(); /* derived name; 0xeb2fe0, not traced */
    virtual int isValid(const Argument00eb2af0 *argument) const;

  protected:
    /* +0x34, in the base's tail padding: one id for each of the two worlds
     * (leaf_00eb2f70.cpp's slots index it); the destructor removes the first */
    hknpBodyId bodyIds[2];
    bool unknown3c; /* +0x3c: the flag slot 6 stores (leaf_00eb2f70.cpp) */
};

/* derived names: the class whose vtable is at 0x16be950 (stored by
 * FUN_00ea8520 only): the body of a component with a velocity and an angular
 * velocity. Its destructor is leaf_013cc9e0.cpp's shared body; slots 4, 7
 * and 8 (0xeb34d0, 0xeb3760, 0xeb3aa0) override the base's. */
class Object016be950 : public Object00eb2af0 /* derived name */
{
  public:
    virtual void slot4(); /* derived name; 0xeb34d0, not traced */
    virtual void slot7(); /* derived name; 0xeb3760, not traced */
    virtual int isValid(const Argument00eb2af0 *argument) const; /* 0xeb3aa0 */
};

#endif
