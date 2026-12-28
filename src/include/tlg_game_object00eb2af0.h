/* src/include/tlg_game_object00eb2af0.h: the physics object whose destructor
 * is 0xeb2af0 (moved from leaf_00eb2af0.cpp for the class at 0x16c9f40,
 * leaf_00eaffe0.cpp, which derives from it); its base, the body, is in
 * tlg_game_object00cef230.h. */
#ifndef TLG_GAME_OBJECT00EB2AF0_H
#define TLG_GAME_OBJECT00EB2AF0_H

#include "tlg_lib_unknown.h"
#include "tlg_game_object00cef230.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_rigidbodyext.h"

/* derived name: what slots 6, 7 and 8 of the class below are given: a time
 * step and the index of a world at +0xc */
struct Argument00eb2af0 { /* derived name */
    float deltaTime;      /* derived name; +0x0: the last argument of FUN_0005e420 (0xeb3a4b) */
    u8 unknown4[0x4];
    int unknown8;   /* +0x8: slot 8 at 0xeb3aa0 answers 1 at once when it is set */
    unsigned index; /* +0xc */
};

/* derived names: a node's position and rotation as Havok takes them: w 0, and
 * unit length; given by value (each is bound to its call from a slot of its
 * own, -0x80 and -0x90 in FUN_00eb34d0; the rotation at -0xa0 in
 * FUN_00eb2fe0) */
inline Vec4 havokPosition(const Object016b85e0 *node) /* derived name */
{
    return loadXYZ_0(&node->unknown120.x);
}

inline hkQuaternion havokRotation(const Object016b85e0 *node) /* derived name */
{
    hkQuaternion rotation;
    rotation.vec = loadUnaligned4(&node->unknown140.xyzw.x);
    rotation.normalize();
    return rotation;
}

/* derived name: a place as the physics takes it, from a position and a rotation: the position stored,
 * then the rotation's columns made; by value (FUN_00eabf40 keeps its two at -0x100 and -0xc0, below
 * every other local: 0xeac0fc and 0xeac104, 0xeac14a and 0xeac155; the second half of
 * nodeTransform() in slot 8 at 0xeb3aa0) */
inline hkTransform transformAt(const Vec4 &position, const hkQuaternion &orientation)
{
    hkTransform transform;
    transform.translation = position;
    transform.rotation.FUN_0000bd30(orientation);
    return transform;
}

/* derived name: a node's place as the physics takes it: its position
 * (+0x120) with w 0 and its rotation (+0x140) made a unit; by value (slot 8
 * at 0xeb3aa0 and at 0xeb0f20 keep it below every other local) */
inline hkTransform nodeTransform(const Object016b85e0 *node)
{
    const Vec4 position = loadXYZ_0(&node->unknown120.x);
    hkQuaternion orientation;
    orientation.vec = loadUnaligned4(&node->unknown140.xyzw.x);
    orientation.normalize();
    return transformAt(position, orientation);
}

/* derived names: the class whose vtable is at 0x16be8f8
 * (config/vtables.derived.base.txt, stored by FUN_00eb2af0 only). Its
 * complete destructor FUN_00eb2af0: under the record's lock, with a body
 * (its id at +0x34 not 0x7fffffff, the invalid id), clears the body's user
 * data and removes it from the world (hknpWorld::FUN_0004e980 with the one
 * id and 0), then runs its base's destructor (the base's vtable stored).
 * FUN_00eb2c70, slot 1, is the deleting one. The class is named after its
 * destructor's row (D15; leaf_013cc9e0.cpp derives from it). */
class Object00eb2af0 : public Object00cef230 /* derived name */
{
  public:
    virtual ~Object00eb2af0();
    /* derived names: slot 2 (0xeb2f20), slot 6 (0xeb2f70) and slot 8
     * (0xeb3470), defined in leaf_00eb2f70.cpp */
    virtual int hasNoBody();
    virtual void slot3(); /* derived name; 0xeb2c90 (leaf_00eb2c90.cpp) */
    virtual void slot4(); /* derived name; an empty body here, not traced */
    virtual void slot5(); /* derived name; 0xeb2de0, not traced */
    virtual int updateValid(const Argument00eb2af0 *argument);
    /* derived name; 0xeb2fe0 (leaf_00eb2f70.cpp): the index's body put in its
     * world or taken out of it; 0xeb3760 hands it its own argument and tests
     * the int it gives */
    virtual int slot7(const Argument00eb2af0 *argument);
    virtual int isValid(const Argument00eb2af0 *argument) const;

    /* +0x34: the first world's body, the next ones following: the slots
     * index the ids by the argument's world (0xeb2f70, 0xeae860) */
    hknpBodyId bodyIds[1];

  protected:
    /* +0x38: the second world's id, reached through the base's ids indexed
     * by world (leaf_00eb2f70.cpp's slots; the maker's 0xea9035); 0 from
     * the maker (0xea85b6). The destructor removes the first id only */
    u32 unknown38;
    bool unknown3c; /* +0x3c: the flag slot 6 stores (leaf_00eb2f70.cpp) */

  private:
    /* slot 7's work for one world, in line there (leaf_00eb2f70.cpp) */
    inline int updateAdded(Record00eb2af0 *record, unsigned index); /* derived name */
};

/* derived names: the class whose vtable is at 0x16be950 (stored by
 * FUN_00ea8520 only): the body of a component with a velocity and an angular
 * velocity. Its destructor is leaf_013cc9e0.cpp's shared body; slots 4, 7
 * and 8 (0xeb34d0, 0xeb3760, 0xeb3aa0) override the base's. */
class Object016be950 : public Object00eb2af0 /* derived name */
{
  public:
    virtual ~Object016be950();
    /* slot 4 (0xeb34d0, leaf_00eb3aa0.cpp): the body put where the node is */
    virtual void slot4();                                        /* derived name */
    virtual int slot7(const Argument00eb2af0 *argument);         /* derived name; 0xeb3760 */
    virtual int isValid(const Argument00eb2af0 *argument) const; /* 0xeb3aa0 */
};

/* derived names: the class whose vtable is at 0x16be710 (stored by
 * FUN_00ea8520 only, its case of physics type 1, 0xea87a7: 0x40 bytes,
 * +0x18 set to 1): the body of an overlap sensor (OverlapSensorExt,
 * tlg_game_rigidbodyext.h). Its destructor is leaf_013cc9e0.cpp's shared
 * body; slots 4 and 7 (0xeabda0, 0xeabf40) override the base's. */
class Object016be710 : public Object00eb2af0 /* derived name */
{
  public:
    virtual ~Object016be710();
    virtual void slot4(); /* derived name; 0xeabda0 (leaf_00eabda0.cpp) */
    virtual int slot7(const Argument00eb2af0 *argument); /* derived name; 0xeabf40 */
};

#endif
