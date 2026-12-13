/* src/include/tlg_game_object016d3018.h: the classes whose vtables are at
 * 0x16d3018, 0x16d3050, 0x16d3088, 0x16d30c0 and 0x16d30f8, the emission
 * shapes of the particle emitters (game region; docs/TARGETS.md). The field
 * names are the registrations' (FUN_00cbf840 0xcc07e3 to 0xcc1e59); the
 * others are derived. */
#ifndef TLG_GAME_OBJECT016D3018_H
#define TLG_GAME_OBJECT016D3018_H

#include "tlg_game_float2.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_particleswing.h"
#include "tlg_lua_bindings.h"

/* derived names: the class whose vtable is at 0x16d3018
 * (config/vtables.derived.base.txt, stored by FUN_00e8ded0): EmissionBase
 * (0x80 bytes). Its slots 2 to 4 are the base's; its destructor is the
 * shared inline pair (tlg_game_object016b9108_inline.h). Its fields end at
 * +0x7c: the derived shapes put their own from there (the tail padding).
 * The int at +0x24 is the shape: 0 here, 1 to 4 passed by the derived classes'
 * constructors (`mov dword [rbx+0x24], 1` at 0xe8e199, ...). */
class Object016d3018 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creators FUN_00e8ded0 and on: direction (0, 1, 0),
     * coneAngles (0, 15), speed (10, 0), size (1, 0), acceleration
     * (0, -9.83, 0), colorRand's bytes zero and its intensity 1, the rest
     * zero (0xe8dfdd to 0xe8e01f) */
    Object016d3018(const Name &name, int shape = 0)
        : Object016b9108(name), shape(shape), position(0.0f, 0.0f, 0.0f),
          direction(0.0f, 1.0f, 0.0f), coneAngles(0.0f, 15.0f), speed(10.0f, 0.0f),
          rotation(0.0f, 0.0f), angularVel(0.0f, 0.0f), size(1.0f, 0.0f),
          acceleration(0.0f, -9.83f, 0.0f), colorRand(0, 0, 0, 0, 1.0f)
    {
    }

    virtual ~Object016d3018() {}

  private:
    int shape;               /* derived name; +0x24 */
    Float3 position;         /* +0x28 */
    Float3 direction;        /* +0x34 */
    Float2 coneAngles;       /* +0x40 */
    Float2 speed;            /* +0x48 */
    Float2 rotation;         /* +0x50 */
    Float2 angularVel;       /* +0x58 */
    Float2 size;             /* +0x60 */
    Float3 acceleration;     /* +0x68 */
    Color00c8abb0 colorRand; /* +0x74 */
};

/* derived names: the class whose vtable is at 0x16d3050
 * (config/vtables.derived.base.txt, stored by FUN_00e8e080): EmissionSphere
 * (0x80 bytes, parent EmissionBase) */
class Object016d3050 : public Object016d3018 /* derived name */
{
  public:
    Object016d3050(const Name &name) : Object016d3018(name, 1), radius(0.5f) {}

    virtual ~Object016d3050() {}

  private:
    float radius; /* +0x7c */
};

/* derived names: the class whose vtable is at 0x16d3088
 * (config/vtables.derived.base.txt, stored by FUN_00e8e230): EmissionPlane
 * (0x90 bytes, parent EmissionBase) */
class Object016d3088 : public Object016d3018 /* derived name */
{
  public:
    Object016d3088(const Name &name)
        : Object016d3018(name, 2), normal(0.0f, 1.0f, 0.0f), areaSize(1.0f)
    {
    }

    virtual ~Object016d3088() {}

  private:
    Float3 normal;  /* +0x7c */
    float areaSize; /* +0x88 */
};

/* derived names: the class whose vtable is at 0x16d30c0
 * (config/vtables.derived.base.txt, stored by FUN_00e8e3e0): EmissionLine
 * (0x88 bytes, parent EmissionBase) */
class Object016d30c0 : public Object016d3018 /* derived name */
{
  public:
    Object016d30c0(const Name &name) : Object016d3018(name, 3), vector(0.0f, 0.0f, 1.0f) {}

    virtual ~Object016d30c0() {}

  private:
    Float3 vector; /* +0x7c */
};

/* derived names: the class whose vtable is at 0x16d30f8
 * (config/vtables.derived.base.txt, stored by FUN_00e8e590): EmissionBox
 * (0x88 bytes, parent EmissionBase) */
class Object016d30f8 : public Object016d3018 /* derived name */
{
  public:
    Object016d30f8(const Name &name) : Object016d3018(name, 4), halfSize(0.5f, 0.5f, 0.5f) {}

    virtual ~Object016d30f8() {}

  private:
    Float3 halfSize; /* +0x7c */
};

/* derived names: the types of the five (EmissionBase, EmissionSphere,
 * EmissionPlane, EmissionLine, EmissionBox) */
extern Type00503fb0 *D_5a8d6d8;
extern Type00503fb0 *D_5a8d6e0;
extern Type00503fb0 *D_5a8d6e8;
extern Type00503fb0 *D_5a8d6f0;
extern Type00503fb0 *D_5a8d6f8;

#endif
