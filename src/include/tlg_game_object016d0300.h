/* src/include/tlg_game_object016d0300.h: the curves' classes, whose
 * vtables are at 0x16d0300 and after (game region; docs/TARGETS.md), moved
 * out of leaf_013a0450.cpp (their destructors' file). Every name here is
 * derived but the field and class names the types register. */
#ifndef TLG_GAME_OBJECT016D0300_H
#define TLG_GAME_OBJECT016D0300_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_readlock.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16d0300
 * (config/vtables.derived.base.txt, stored by FUN_00bfa840 FUN_00bfb1c0
 * FUN_00bfbb40 and 17 more), derived from Object016b9108: its slots 2 to 4
 * are the base's. The type FUN_00bf9780 registers as "CurveData"
 * (0x58b6fc0, 0x50 bytes; regs.txt). Its constructor, in line in the
 * creators, takes the kind the derived class passes (0 to 5 at +0x24,
 * stored before the derived vptr store) and leaves fps and maxTime unset
 * (no store to +0x40 or +0x44). */
class Object016d0300 : public Object016b9108 /* derived name */
{
  public:
    Object016d0300(const Name &name, int type_) : Object016b9108(name), type(type_), unknown48(0) {}

    virtual ~Object016d0300();

  protected:
    int type;                  /* +0x24: "type" */
    Array01343a80<u32> points; /* +0x28: "points", elements not traced */
    float fps;                 /* +0x40: "fps" */
    float maxTime;             /* +0x44: "maxTime" */
    int unknown48;             /* +0x48: zero from the constructor */
};

/* derived name: two floats, the element of the Vec2 curve: aligned to 4
 * (FUN_013a0090, the clear() the Vec2 curve shares with the float, Vec3 and
 * colour curves, reallocates its blocks with the alignment 4: `mov ecx, 4`
 * at 0x13a01a9 and 0x13a020b) */
struct Float2Data { /* derived name */
    float x;
    float y;
};

/* derived names: the class whose vtable is at 0x16d0338
 * (config/vtables.derived.base.txt), derived from Object016d0300: the
 * curve's values at +0x50 and tangents at +0x68 ("values" and "tangents" registered as floats (kind 4) by CurveDataFloat), a lock at +0x4c; its
 * constructor passes the kind 0. Its destructor (leaf_013a0450.cpp)
 * calls its clear() first. */
class Object016d0338 : public Object016d0300 /* derived name */
{
  public:
    Object016d0338(const Name &name) : Object016d0300(name, 0), readers{0} {}

    virtual ~Object016d0338();

    /* empties the curve under the writer's lock: the tangents, the
     * values and the points cleared and their blocks given back, the
     * cursor cleared, fps 60 and maxTime 0 (0x42700000 in one 8-byte
     * store at +0x40) */
    void clear(); /* derived name */

  private:
    /* +0x4c: the readers' count: clear() takes it as the writer (`mov
     * r13d, 0x10000; lock cmpxchg [r14+0x4c], r13d` at 0x13a00ba and
     * 0x139fb9a) and the samplers as readers (FUN_01331a00); zero from the
     * constructor, a store of its own (0xbfa9ad) */
    ReadLock01331c10 readers;
    Array01343a80<float> values;   /* +0x50: "values" */
    Array01343a80<float> tangents; /* +0x68: "tangents" */
};

/* derived names: the class whose vtable is at 0x16d0370
 * (config/vtables.derived.base.txt, stored by its creator only): the type
 * registered as "CurveDataFloat" (0x58b6fc8, 0x80 bytes, parent CurveData;
 * regs.txt). Nothing of its own: its destructor's slots hold
 * Object016d0338's (the same body). */
class Object016d0370 : public Object016d0338 /* derived name */
{
  public:
    Object016d0370(const Name &name) : Object016d0338(name) {}
};

/* derived name: the record of the type, left for the root's constructor
 * by the creator */
extern Type00503fb0 *D_58b6fc8;

/* derived names: the class whose vtable is at 0x16d03a8
 * (config/vtables.derived.base.txt), derived from Object016d0300: the
 * curve's values at +0x50 and tangents at +0x68 (two floats each (kind 5), registered by CurveDataVec2,
 * held as one 8-byte element), a lock at +0x4c; its
 * constructor passes the kind 1. Its destructor (leaf_013a0450.cpp)
 * calls its clear() first. */
class Object016d03a8 : public Object016d0300 /* derived name */
{
  public:
    Object016d03a8(const Name &name) : Object016d0300(name, 1), readers{0} {}

    virtual ~Object016d03a8();

    /* empties the curve under the writer's lock: the tangents, the
     * values and the points cleared and their blocks given back, the
     * cursor cleared, fps 60 and maxTime 0 (0x42700000 in one 8-byte
     * store at +0x40) */
    void clear(); /* derived name */

  private:
    /* +0x4c: the readers' count: clear() takes it as the writer (`mov
     * r13d, 0x10000; lock cmpxchg [r14+0x4c], r13d` at 0x13a00ba and
     * 0x139fb9a) and the samplers as readers (FUN_01331a00); zero from the
     * constructor, a store of its own (0xbfa9ad) */
    ReadLock01331c10 readers;
    Array01343a80<Float2Data> values;   /* +0x50: "values" */
    Array01343a80<Float2Data> tangents; /* +0x68: "tangents" */
};

/* derived names: the class whose vtable is at 0x16d03e0
 * (config/vtables.derived.base.txt, stored by its creator only): the type
 * registered as "CurveDataVec2" (0x58b6fd0, 0x80 bytes, parent CurveData;
 * regs.txt). Nothing of its own: its destructor's slots hold
 * Object016d03a8's (the same body). */
class Object016d03e0 : public Object016d03a8 /* derived name */
{
  public:
    Object016d03e0(const Name &name) : Object016d03a8(name) {}
};

/* derived name: the record of the type, left for the root's constructor
 * by the creator */
extern Type00503fb0 *D_58b6fd0;

/* derived names: the class whose vtable is at 0x16d0418
 * (config/vtables.derived.base.txt), derived from Object016d0300: the
 * curve's values at +0x50 and tangents at +0x68 (three floats (kind 6) registered by CurveDataVec3), a lock at +0x4c; its
 * constructor passes the kind 2. Its destructor (leaf_013a0450.cpp)
 * calls its clear() first. */
class Object016d0418 : public Object016d0300 /* derived name */
{
  public:
    Object016d0418(const Name &name) : Object016d0300(name, 2), readers{0} {}

    virtual ~Object016d0418();

    /* empties the curve under the writer's lock: the tangents, the
     * values and the points cleared and their blocks given back, the
     * cursor cleared, fps 60 and maxTime 0 (0x42700000 in one 8-byte
     * store at +0x40) */
    void clear(); /* derived name */

  private:
    /* +0x4c: the readers' count: clear() takes it as the writer (`mov
     * r13d, 0x10000; lock cmpxchg [r14+0x4c], r13d` at 0x13a00ba and
     * 0x139fb9a) and the samplers as readers (FUN_01331a00); zero from the
     * constructor, a store of its own (0xbfa9ad) */
    ReadLock01331c10 readers;
    Array01343a80<Float3Data> values;   /* +0x50: "values" */
    Array01343a80<Float3Data> tangents; /* +0x68: "tangents" */
};

/* derived names: the class whose vtable is at 0x16d0450
 * (config/vtables.derived.base.txt, stored by its creator only): the type
 * registered as "CurveDataVec3" (0x58b6fd8, 0x80 bytes, parent CurveData;
 * regs.txt). Nothing of its own: its destructor's slots hold
 * Object016d0418's (the same body). */
class Object016d0450 : public Object016d0418 /* derived name */
{
  public:
    Object016d0450(const Name &name) : Object016d0418(name) {}
};

/* derived name: the record of the type, left for the root's constructor
 * by the creator */
extern Type00503fb0 *D_58b6fd8;

/* derived names: the class whose vtable is at 0x16d0488
 * (config/vtables.derived.base.txt), derived from Object016d0300: the
 * curve's values at +0x50 and tangents at +0x68 (four floats (kind 7) registered by CurveDataVec4), a lock at +0x4c; its
 * constructor passes the kind 3. Its destructor (leaf_013a0450.cpp)
 * calls its clear() first. */
class Object016d0488 : public Object016d0300 /* derived name */
{
  public:
    Object016d0488(const Name &name) : Object016d0300(name, 3), readers{0} {}

    virtual ~Object016d0488();

    /* empties the curve under the writer's lock: the tangents, the
     * values and the points cleared and their blocks given back, the
     * cursor cleared, fps 60 and maxTime 0 (0x42700000 in one 8-byte
     * store at +0x40) */
    void clear(); /* derived name */

  private:
    /* +0x4c: the readers' count: clear() takes it as the writer (`mov
     * r13d, 0x10000; lock cmpxchg [r14+0x4c], r13d` at 0x13a00ba and
     * 0x139fb9a) and the samplers as readers (FUN_01331a00); zero from the
     * constructor, a store of its own (0xbfa9ad) */
    ReadLock01331c10 readers;
    Array01343a80<Float4A> values;   /* +0x50: "values" */
    Array01343a80<Float4A> tangents; /* +0x68: "tangents" */
};

/* derived names: the class whose vtable is at 0x16d04c0
 * (config/vtables.derived.base.txt, stored by its creator only): the type
 * registered as "CurveDataVec4" (0x58b6fe0, 0x80 bytes, parent CurveData;
 * regs.txt). Nothing of its own: its destructor's slots hold
 * Object016d0488's (the same body). */
class Object016d04c0 : public Object016d0488 /* derived name */
{
  public:
    Object016d04c0(const Name &name) : Object016d0488(name) {}
};

/* derived name: the record of the type, left for the root's constructor
 * by the creator */
extern Type00503fb0 *D_58b6fe0;

/* derived names: the class whose vtable is at 0x16d04f8
 * (config/vtables.derived.base.txt), derived from Object016d0300: the
 * curve's values at +0x50 and tangents at +0x68 (four floats (kind 7, a rotation) registered by CurveDataQuat), a lock at +0x4c; its
 * constructor passes the kind 4. Its destructor (leaf_013a0450.cpp)
 * calls its clear() first. */
class Object016d04f8 : public Object016d0300 /* derived name */
{
  public:
    Object016d04f8(const Name &name) : Object016d0300(name, 4), readers{0} {}

    virtual ~Object016d04f8();

    /* empties the curve under the writer's lock: the tangents, the
     * values and the points cleared and their blocks given back, the
     * cursor cleared, fps 60 and maxTime 0 (0x42700000 in one 8-byte
     * store at +0x40) */
    void clear(); /* derived name */

  private:
    /* +0x4c: the readers' count: clear() takes it as the writer (`mov
     * r13d, 0x10000; lock cmpxchg [r14+0x4c], r13d` at 0x13a00ba and
     * 0x139fb9a) and the samplers as readers (FUN_01331a00); zero from the
     * constructor, a store of its own (0xbfa9ad) */
    ReadLock01331c10 readers;
    Array01343a80<Float4A> values;   /* +0x50: "values" */
    Array01343a80<Float4A> tangents; /* +0x68: "tangents" */
};

/* derived names: the class whose vtable is at 0x16d0530
 * (config/vtables.derived.base.txt, stored by its creator only): the type
 * registered as "CurveDataQuat" (0x58b6fe8, 0x80 bytes, parent CurveData;
 * regs.txt). Nothing of its own: its destructor's slots hold
 * Object016d04f8's (the same body). */
class Object016d0530 : public Object016d04f8 /* derived name */
{
  public:
    Object016d0530(const Name &name) : Object016d04f8(name) {}
};

/* derived name: the record of the type, left for the root's constructor
 * by the creator */
extern Type00503fb0 *D_58b6fe8;

/* derived names: the class whose vtable is at 0x16d0568
 * (config/vtables.derived.base.txt), derived from Object016d0300: the
 * curve's values at +0x50 and tangents at +0x68 (colours (kind 9) registered by CurveDataColor), a lock at +0x4c; its
 * constructor passes the kind 5. Its destructor (leaf_013a0450.cpp)
 * calls its clear() first. */
class Object016d0568 : public Object016d0300 /* derived name */
{
  public:
    Object016d0568(const Name &name) : Object016d0300(name, 5), readers{0} {}

    virtual ~Object016d0568();

    /* empties the curve under the writer's lock: the tangents, the
     * values and the points cleared and their blocks given back, the
     * cursor cleared, fps 60 and maxTime 0 (0x42700000 in one 8-byte
     * store at +0x40) */
    void clear(); /* derived name */

  private:
    /* +0x4c: the readers' count: clear() takes it as the writer (`mov
     * r13d, 0x10000; lock cmpxchg [r14+0x4c], r13d` at 0x13a00ba and
     * 0x139fb9a) and the samplers as readers (FUN_01331a00); zero from the
     * constructor, a store of its own (0xbfa9ad) */
    ReadLock01331c10 readers;
    Array01343a80<Color00c8abb0> values;   /* +0x50: "values" */
    Array01343a80<Color00c8abb0> tangents; /* +0x68: "tangents" */
};

/* derived names: the class whose vtable is at 0x16d05a0
 * (config/vtables.derived.base.txt, stored by its creator only): the type
 * registered as "CurveDataColor" (0x58b6ff0, 0x80 bytes, parent CurveData;
 * regs.txt). Nothing of its own: its destructor's slots hold
 * Object016d0568's (the same body). */
class Object016d05a0 : public Object016d0568 /* derived name */
{
  public:
    Object016d05a0(const Name &name) : Object016d0568(name) {}
};

/* derived name: the record of the type, left for the root's constructor
 * by the creator */
extern Type00503fb0 *D_58b6ff0;

#endif
