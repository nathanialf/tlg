/* Game-region classes with several polymorphic bases, known so far through
 * their vtables and the this-adjusting thunks the compiler emits beside a
 * method's definition (all names derived). */
#ifndef TLG_GAME_MULTIBASE_H
#define TLG_GAME_MULTIBASE_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016ba190.h"
#include "tlg_game_object016d18b0.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object0137bcf0.h"

/* derived names: two pointers cleared together when the second is set
 * (FUN_00b3d280, FUN_01375860: one 16-byte store at +0x68 behind the test
 * of +0x70) */
struct Pair00b3d280 {
    void *unknown0; /* +0x0 */
    void *unknown8; /* +0x8 */
};

/* The bases at +0x28 to +0x40 of Object016c7d80 (tlg_game_object016c7d80.h)
 * and of the classes built on it, whose vtables are at 0x16cc5b8 and
 * 0x16cc478 (tlg_game_object013752a0.h): secondary vtables at offsets 0x28,
 * 0x30, 0x38 and 0x40 (their offsets to top). The base at +0x30 has five
 * slots, all overridden in 0x16cc478: FUN_01376650 (thunk 0x1374770), the
 * getters FUN_0137b9e0 and FUN_0137b9f0 (thunks 0x1374780, 0x1374790),
 * FUN_01376350 and FUN_01376380 (thunks 0x13747a0, 0x13747d0). Each
 * overrider also has a slot of its own in the primary vtable (11 and 12 for
 * the getters). */
struct Context01376390; /* derived name: FUN_01376390's argument */

/* At +0x28: one slot; its thunk 0x1374750 calls FUN_01376390 on the object
 * and returns 1. */
class Class16cc478Base28 /* derived name */
{
  public:
    virtual int FUN_01376390(Context01376390 *context) = 0; /* derived name */
};

/* At +0x30: five slots, all overridden (the thunks 0x1374770 to 0x13747d0). */
class Class16cc478Base30 /* derived name */
{
  public:
    virtual void FUN_01376650() = 0;      /* derived name; parameters not traced */
    virtual int FUN_0137b9e0() const = 0; /* derived name */
    virtual int FUN_0137b9f0() const = 0; /* derived name */
    virtual int FUN_01376350() const = 0; /* derived name; parameters not traced */
    virtual int FUN_01376380() const = 0; /* derived name */
};

/* derived names: the argument of the slot below, kept by FUN_01375860 at
 * +0x360 of its object (`mov [r13+0x360], rsi`), three of its words set
 * there (+0xfc and +0xf8 to 1, +0x1c from the object's +0x260) */
struct Context01375860 { /* derived name */
    u8 unknown0[0x1c];
    int unknown1c; /* +0x1c */
    u8 unknown20[0xf8 - 0x20];
    int unknownf8; /* +0xf8 */
    int unknownfc; /* +0xfc */
};

/* At +0x38: two slots, a thunk and 0xb3d2d0, the thunk of FUN_00b3d280
 * (slot 4 of both primary vtables), its body inlined. */
class Class16cc478Base38 /* derived name */
{
  public:
    /* Slot 0: the thunks 0x13747f0 and 0x13747e0 in the two classes (the
     * first holds its overrider's body, which returns 1 in eax; the second
     * FUN_01375860's, which keeps the argument). */
    virtual int slot0(Context01375860 *context) = 0; /* derived name */
    virtual void FUN_00b3d280() = 0;                 /* derived name */
};

/* At +0x40: one slot, the thunk 0xb3d480 of Object016c7d80::reset
 * (FUN_00b3d320, slot 5 of the primary vtable), its body inlined. */
class Class16cc478Base40 /* derived name */
{
  public:
    virtual void reset() = 0; /* derived name */
};

/* The base shared by the classes whose vtables hold the thunks 0x13746b0,
 * 0x13746d0 and 0x13746e0 (32 vtables, the first at 0x16b0c50, stored by
 * FUN_0091b770; 0x16b0cf0 by FUN_00923ef0) and 0x13746f0 (19 vtables):
 * secondary vtables at offsets 0x28 and 0x30. Its methods FUN_0137ba50,
 * FUN_0137ba60 and FUN_0137ba70 are slots 5, 7 and 8 of those primary vtables
 * and override the three slots of the base at +0x30; slot 6, the one slot of
 * the base at +0x28, returns the int at +0x20 in 0x16b0cf0 (its body folded
 * into the library's FUN_00004340, its thunk 0x13746f0). The primary base
 * is Object016b9108 (tlg_game_object016b9108.h). No destructor is declared:
 * the implicit one is inlined whole into each class's complete destructor,
 * the base at +0x30's (Object016cc450) then the root class's, with no vptr
 * store of the classes' own (FUN_01397860, the one body of twenty vtables'
 * slot 0, 0x16b10c8 among them). */
class Class137ba70Base28 /* derived name */
{
  public:
    virtual int FUN_00004340(int mask) const = 0; /* derived name; FUN_0137ba60 passes -1 */
};

/* derived name: the base at +0x30, whose vtable is at 0x16cc450
 * (config/vtables.derived.base.txt): its three slots are pure (no destructor
 * among them) and a counted reference at +0x8 is its member; its destructor
 * stores its vptr and releases the reference (FUN_01397860: `lea rax,
 * [0x16cc460]; mov [r15+0x30], rax; mov r14, [r15+0x38]`, before the root
 * class's names), so it is not trivial and is inlined into the classes'. */
class Object016cc450 /* derived name */
{
  public:
    virtual int FUN_0137ba60() = 0;          /* derived name */
    virtual void FUN_0137ba50() = 0;         /* derived name */
    virtual void FUN_0137ba70(int bits) = 0; /* derived name */

  protected:
    Object016cc450() {}

    /* the creator FUN_009240a0 hands its own object (`mov [r14+0x18], rbx`
     * and the count raised behind the null test) */
    explicit Object016cc450(Object016b9108 *owner) : unknown8(owner) {}

  public:
    /* +0x8: also set after the object is made (FUN_009611a0 gives the
     * render object its information object, 0x961490) */
    Ref00503fb0<Object016b9108> unknown8;
};

class Class137ba70 /* derived name */
    : public Object016b9108,
      public Class137ba70Base28,
      public Object016cc450
{
  public:
    /* inlined in the creators (0x953b3d, 0x96aa1d): the root's constructor
     * a call, then the vptrs at +0x0, +0x28 and +0x30 and the reference at
     * +0x38 cleared; the vptr stores of this class itself are dead under
     * those of the class built on it */
    Class137ba70(const Name &name) : Object016b9108(name) {}

    /* In their primary-vtable order, slots 5 to 8. */
    void FUN_0137ba50();
    int FUN_00004340(int mask) const;
    int FUN_0137ba60();
    void FUN_0137ba70(int bits);
};

/* The class whose vtable is at 0x16cef10 (config/vtables.derived.base.txt;
 * stored by FUN_00b37fd0 and FUN_00b38190 after the root's constructor): the
 * slots of Class137ba70 and a pure slot 9 (0x16cef68); its members follow
 * its vptr stores in both creators: the linked object at +0x40 cleared, then
 * the lock at +0x48, which slot 9 of the class at 0x16b57c0 takes
 * (FUN_00b383d0: `lock cmpxchg [rdi+0x48]` at 0xb38405) and whose volatile
 * store keeps this class's vptr stores in both creators (0xb3810b,
 * 0xb382c4). */
class Object016cef10 : public Class137ba70 /* derived name */
{
  public:
    Object016cef10(const Name &name) : Class137ba70(name), linked(0) {}

    /* slot 9, derived name: FUN_00b383d0 in the class at 0x16b57c0 takes the
     * lock at +0x48; 0x42d0's `return 0` in the class at 0x16b5720; the
     * parameter not traced */
    virtual void *slot9(void *context) = 0;

    Class137ba70 *linked; /* +0x40, derived name: its slot 6 asked with the bit cleared */
    Lock059458a4 lock48;  /* +0x48 */
    /* +0x4c: not stored by the constructor; the class's 0x50 bytes (the
     * registered parent's size) keep the fields built on it from +0x50 */
    u8 unknown4c[0x4];
};

/* derived name: the fields "TricoCollisionNormal" registers from +0x50 to
 * +0x68 (regs.txt: FUN_0092ddb0 0x9313e8; kinds from the descriptors: 0, an
 * int, at +0x50, +0x64 and +0x68 (0x153a2a0), 4, a float, from +0x54 to
 * +0x60 (0x153a270)), set by a constructor of their own: FUN_00b38190 stores
 * them after Object016cef10's members and BEFORE the vptrs of the class at
 * 0x16b57c0 (0xb38301..0xb38320, then 0xb38327), which a member initialiser
 * of that class cannot do; this class's own vptr stores are dead under
 * those. */
class Collision016b57c0 : public Object016cef10 /* derived name */
{
  public:
    Collision016b57c0(const Name &name)
        : Object016cef10(name), collisionY(0), reflectionCoff(1.0f), frictionCoff(1.0f),
          rotateCoff(1.0f), rotateCoff60(1.0f), impactOp(0), decalOnFire(0)
    {
    }

    /* read by the particle objects slot 9 makes (Object016cefb0,
     * tlg_game_object016cefb0.h: FUN_00b383d0 at 0xb3860b) */
    int collisionY;       /* +0x50: "collisionY" */
    float reflectionCoff; /* +0x54: "reflectionCoff" */
    float frictionCoff;   /* +0x58: "frictionCoff" */
    float rotateCoff;     /* +0x5c: "rotateCoff" */
    float rotateCoff60;   /* +0x60: registered "rotateCoff" a second time; derived name */
    int impactOp;         /* +0x64: "impactOp" */
    int decalOnFire;      /* +0x68: "decalOnFire" */
};

/* The class whose vtable is at 0x16b57c0 (stored by FUN_00b38190 and
 * FUN_01395730): slots 2, 7 and 8 and the thunks' offsets as Class137ba70's,
 * slots 5 and 6 its own (FUN_00b386b0, the same body as FUN_0137ba50, its
 * thunk FUN_00b386c0 in the base at +0x30; FUN_00b38650), slot 9 FUN_00b383d0
 * (it takes the lock at +0x48); two counted references at +0x70 and +0x78
 * (released by its destructor). Registered as "TricoCollisionNormal"
 * (regs.txt: 0x80 bytes, parent "ParticleCollisionObjectInformation" of 0x50
 * bytes, the size of Object016cef10), "DecalFx" (kind 0xc, an object,
 * 0x153a2b0) at +0x70. Its creator FUN_00b38190 inlines the constructor
 * after the root's 0xcb6310. */
class Object016b57c0 : public Collision016b57c0 /* derived name */
{
  public:
    Object016b57c0(const Name &name) : Collision016b57c0(name) {}

    void FUN_0137ba50();
    int FUN_00004340(int mask) const;
    /* slots 0 and 1: FUN_01395700 (a jump to the D2 FUN_01395730) and
     * FUN_01395710 (leaf_01395700.cpp) */
    virtual ~Object016b57c0();
    /* FUN_00b383d0 (leaf_00b383d0.cpp): the context is a Request016cefb0
     * (tlg_game_object016cefb0.h); returns the particle object it makes */
    void *slot9(void *context);

    u8 unknown6c[0x4];
    Ref00503fb0<Object016b9108> DecalFx; /* +0x70: "DecalFx", released by the destructor */
    Ref00503fb0<Object016b9108> held78;  /* +0x78: released by the destructor */
};

/* derived names: what slot 9 of the class at 0x16b1168 (FUN_009611a0) makes
 * its render object from, every field read from the argument there: the
 * object at +0x8 held by the render object (+0x170, 0x961365), two objects
 * kept when they are of the two types (+0x10 at 0x96128d, +0x18 at
 * 0x9612d9), the name given to it (+0x20, 0x961417: the pointer's first
 * word an index of the name table) and an int (+0x28, 0x961537). */
struct RenderSource009611a0 {
    u8 unknown0[0x8];
    Object016b9108 *held8;
    Object016b9108 *object10;
    Object016b9108 *object18;
    const Name *name;
    int unknown28;
};

/* The class whose vtable is at 0x16ccce8 (config/vtables.derived.base.txt;
 * stored by FUN_00953850 and FUN_00953a30 after the root's constructor):
 * the slots of Class137ba70 and a pure slot 9 (0x16ccd40: a dynamic
 * relocation naming __cxa_pure_virtual, NID zr094EQ39Ww; its secondary
 * vtables' address points, 0x16ccd58 and 0x16ccd70, follow it); its
 * members follow its vptr
 * stores in both creators: two pointers at +0x40 cleared in one 16-byte
 * store, then the lock and six words, 2 the third (`mov dword [rbx+0x5c], 2`); 0x78
 * bytes with what is built on it (FUN_00953850: `mov edi, 0x78`). */
class Object016ccce8 : public Class137ba70 /* derived name */
{
  public:
    Object016ccce8(const Name &name)
        : Class137ba70(name), linked(0), unknown48(0), unknown54(0), particleType(0), blendMode(2),
          alphaThreshold(0), highres(0), drawOrder(0)
    {
    }

    /* slot 9, derived name: FUN_009611a0 in the class at 0x16b1168 takes the
     * lock at +0x50, makes the render object and returns it (the pointer at
     * +0x70); 0x42d0's `return 0` in the class at 0x16b10c8 */
    virtual Object016b9108 *slot9(const RenderSource009611a0 *source) = 0;

    Class137ba70
        *linked; /* +0x40, derived name: slot 6 of the class below asks it with the bit cleared */
    /* +0x48, derived name: set once by slot 9 of the class at 0x16b1168 to
     * the source's object at +0x18 when it is of the type at 0x58331e8 */
    Object016b9108 *unknown48;
    /* +0x50, derived name: taken by slot 9 of the class at 0x16b1168
     * (FUN_009611a0: `lock cmpxchg [r12+0x50]` at 0x9611d1 and 0x961272,
     * the creation lock's wait between); made free by its own volatile
     * store, which keeps this class's vptr stores in both creators
     * (0x953984, 0x953b64) */
    Lock059458a4 lock50;
    int unknown54; /* +0x54 */
    /* +0x58 to +0x68: the fields the type "ParticleRenderObjectInformation"
     * (0x78 bytes, parent TricoRenderObjectFactory) registers (FUN_0092ddb0,
     * 0x937e4e..0x93873a), with their kinds from the descriptors: 0, an int,
     * and alphaThreshold 4, a float (0x153a340) */
    int particleType;     /* +0x58: "particleType" */
    int blendMode;        /* +0x5c: "blendMode", 2 from the constructor */
    float alphaThreshold; /* +0x60: "alphaThreshold" */
    int highres;          /* +0x64: "highres" */
    int drawOrder;        /* +0x68: "drawOrder" */
    u8 unknown6c[0x4];
    /* +0x70, derived name: the object slot 9 makes (FUN_009611a0: stored at
     * 0x961359, read again for the return at 0x961553) */
    Object016b9108 *renderObject;
};

/* The class whose vtable is at 0x16b10c8 (stored by FUN_00953850; the vtable
 * at 0x16b1168, stored by FUN_00953a30, holds the same slot 6): the slots of
 * Object016ccce8 but slot 6, its own (FUN_00961140, its thunk in the base at
 * +0x28), and slot 9, 0x42d0's `return 0` (0x16b1120; declared). No
 * members of its own. */
class Object016b10c8 : public Object016ccce8 /* derived name */
{
  public:
    Object016b10c8(const Name &name) : Object016ccce8(name) {}

    int FUN_00004340(int mask) const;
    Object016b9108 *slot9(const RenderSource009611a0 *source); /* 0x42d0, not traced */
};

/* The class whose vtable is at 0x16b5720 (config/vtables.derived.base.txt;
 * stored by FUN_00b37fd0): the slots of Object016cef10 but slot 6, its own
 * (FUN_00b38370, its thunk in the base at +0x28), and slot 9, 0x42d0's
 * `return 0` (0x16b5778; declared). No members of its own: 0x50 bytes
 * (FUN_00b37fd0: `mov edi, 0x50`). */
class Object016b5720 : public Object016cef10 /* derived name */
{
  public:
    Object016b5720(const Name &name) : Object016cef10(name) {}

    int FUN_00004340(int mask) const;
    void *slot9(void *context); /* 0x42d0, not traced */
};

/* The class whose vtable is at 0x16cf1c0 (config/vtables.derived.base.txt;
 * stored by FUN_00b3da40 and FUN_00b3dc00 after the root's constructor): the
 * slots of Class137ba70 and a pure slot 9 (0x16cf218); its members follow
 * its vptr stores in both creators: two pointers at +0x40 cleared in one
 * 16-byte store, then the lock at +0x50, which slot 9 of the class at
 * 0x16b59a0 takes (FUN_00b3de50: `lock cmpxchg [rdi+0x50]` at 0xb3de85) and
 * whose volatile store keeps this class's vptr stores in both creators
 * (0xb3db74, 0xb3dd42). */
class Object016cf1c0 : public Class137ba70 /* derived name */
{
  public:
    Object016cf1c0(const Name &name) : Class137ba70(name), linked(0), unknown48(0) {}

    /* slot 9, derived name: FUN_00b3de50 in the class at 0x16b59a0 takes the
     * lock at +0x50; the parameter not traced */
    virtual void *slot9(void *context) = 0;

    Class137ba70 *linked; /* +0x40, derived name: its slot 6 asked with the bit cleared */
    void *unknown48;      /* +0x48: null from the constructor; not traced */
    Lock059458a4 lock50;  /* +0x50 */
};

/* The class whose vtable is at 0x16b5900 (config/vtables.derived.base.txt;
 * stored by FUN_00b3da40): the slots of Object016cf1c0 but slot 6, its own
 * (FUN_00b3ddf0, its thunk in the base at +0x28), and slot 9, 0x42d0's
 * `return 0` (0x16b5958; declared). No members of its own: 0x58 bytes
 * (FUN_00b3da40: `mov edi, 0x58`). */
class Object016b5900 : public Object016cf1c0 /* derived name */
{
  public:
    Object016b5900(const Name &name) : Object016cf1c0(name) {}

    int FUN_00004340(int mask) const;
    void *slot9(void *context); /* 0x42d0, not traced */
};

/* The class whose vtable is at 0x16cd110 (config/vtables.derived.base.txt;
 * stored by FUN_0096a720 and FUN_0096a910 after the root's constructor),
 * the same slots as 0x16ccce8, slot 9 pure (0x16cd168: __cxa_pure_virtual's
 * relocation): its members follow its vptr stores, three
 * pointers at +0x40 cleared (a 16-byte store and a quad), then the lock and six words,
 * 2 the third (`mov dword [rbx+0x64], 2`); 0x78 bytes with the class
 * below (FUN_0096a720: `mov edi, 0x78`). */
class Object016cd110 : public Class137ba70 /* derived name */
{
  public:
    Object016cd110(const Name &name)
        : Class137ba70(name), child40(0), child48(0), child50(0), unknown5c(0), unknown60(0),
          blendMode(2), unknown68(0), unknown6c(0), unknown70(0)
    {
    }

    /* slot 9, derived name: FUN_0096e710 in the class at 0x16b1640 takes the
     * lock at +0x58 and returns a pointer; 0x42d0's `return 0` in the class
     * at 0x16b15a0; the parameter not traced */
    virtual void *slot9(void *context) = 0;

    Class137ba70 *child40; /* +0x40, derived name: asked with the whole mask */
    Class137ba70 *child48; /* +0x48, derived name: asked when bit 1 is set */
    Class137ba70 *child50; /* +0x50, derived name: asked when bit 2 is set */
    /* +0x58, derived name: taken by slot 9 of the class at 0x16b1640
     * (FUN_0096e710: `lock cmpxchg [rdi+0x58]` at 0x96e745, then through
     * r12 at 0x96e7f1 and 0x96e904); made free by its own volatile store,
     * as Object016ccce8's lock50 */
    Lock059458a4 lock58;
    /* +0x5c to +0x70: the run of Object016ccce8's from +0x54 (0, 0, 2, 0,
     * 0, 0): the type "ParticleUpdateObjectInformation" registers only
     * blendMode (FUN_0092ddb0, 0x93766d, kind 0); +0x68 a float as
     * alphaThreshold there, one field after blendMode (both creators store
     * the six as six dwords, 0x96a89e..0x96a8c1 and 0x96aa99..0x96aabc: a
     * float among them leaves no four ints in a row) */
    int unknown5c;   /* +0x5c */
    int unknown60;   /* +0x60 */
    int blendMode;   /* +0x64: "blendMode", 2 from the constructor */
    float unknown68; /* +0x68 */
    int unknown6c;   /* +0x6c */
    int unknown70;   /* +0x70 */
    u8 unknown74[0x4];
};

/* The classes whose vtables are at 0x16b15a0 (stored by FUN_0096a720 and
 * FUN_0096a910; the class at 0x16b1640, built by FUN_0096a910, keeps this
 * slot 6) and 0x16b5860 (stored by FUN_00b386f0; the class at 0x16b0c50,
 * built by FUN_0091b770, keeps it): the slots of Class137ba70 but slot 6,
 * their own (FUN_0096e630 and FUN_00b3d5e0, one shape: bits 1 and 2 of the
 * mask in the first, bits 0 and 2 in the second; their thunks in the base
 * at +0x28 FUN_0096e6a0 and FUN_00b3d650), and slot 9, 0x42d0's
 * `return 0` (0x16b15f8; declared in the first). */
class Object016b15a0 : public Object016cd110 /* derived name */
{
  public:
    Object016b15a0(const Name &name) : Object016cd110(name) {}

    int FUN_00004340(int mask) const;
    void *slot9(void *context); /* 0x42d0, not traced */
};

/* The class whose vtable is at 0x16cc758 (config/vtables.derived.base.txt;
 * stored by FUN_00b386f0 and FUN_0091b770 after the root's constructor): the
 * slots of Class137ba70 and a pure slot 9 (0x16cc7b0); its members follow
 * its vptr stores: the three children from +0x40 cleared, then the lock at
 * +0x58, which slot 9 of the class at 0x16b0c50 takes (FUN_009232e0:
 * `lock cmpxchg [rdi+0x58]` at 0x923315, released at 0x9234d4 after it sets
 * +0x50) and whose volatile store keeps this class's vptr stores in the
 * creators (0xb38824, 0xb38848). Its destructor stores no vptr of its own
 * (its members' are trivial), so the class at 0x16b5860's (0x137bac0, slot
 * 0, shared with the class at 0x16b0c50) has none either. */
class Object016cc758 : public Class137ba70 /* derived name */
{
  public:
    Object016cc758(const Name &name) : Class137ba70(name), child40(0), child48(0), child50(0) {}

    /* slot 9, derived name: FUN_009232e0 in the class at 0x16b0c50 takes
     * the lock at +0x58; 0x42d0's `return 0` in the class at 0x16b5860; the
     * parameter not traced */
    virtual void *slot9(void *context) = 0;

    Class137ba70 *child40; /* +0x40, derived name: asked with the whole mask */
    Class137ba70 *child48; /* +0x48, derived name: asked when bit 0 is set */
    Class137ba70 *child50; /* +0x50, derived name: asked when bit 2 is set */
    Lock059458a4 lock58;   /* +0x58 */
};

/* "ParticleGenerateObjectInformation" (regs.txt: 0x118 bytes, registered at
 * 0x5832ff8): Object016cc758 and the generator's record at +0x60 as a second
 * base, whose fields the class registers (+0x70 to +0x110); the record's
 * constructor runs before this class's vptr stores (0xb3897d, after the
 * record's last field at 0xb38973). Its destructor (0x137bac0) destroys the
 * record (0x137bcf0), then the base at +0x30's vptr and reference and the
 * root class's. Slot 9 is 0x42d0's `return 0` (0x16b58b8). */
class Object016b5860 : public Object016cc758, public Object0137bcf0 /* derived name */
{
  public:
    Object016b5860(const Name &name) : Object016cc758(name) {}

    int FUN_00004340(int mask) const;
    void *slot9(void *context); /* 0x42d0, not traced */
};

/* derived name: what the first function of RefHolder013974c0
 * (tlg_game_object016cc6c0.h) is handed; Object016cf260 keeps it at +0x60
 * (FUN_01395de0). Not traced. */
struct Target01395de0; /* derived name */

/* The object Object016cc450 holds (its reference at +0x8) as the overriders
 * of its first function ask it: its slot 7 (FUN_01396750 in the class at
 * 0x16cf260, FUN_0137ba00, FUN_0137e1e0); an Object016b9108 (FUN_01395df0
 * tests its type). */
class Member01395de0_18 : public Object016b9108 /* derived name */
{
  public:
    virtual void slot5(); /* derived name; not traced */
    virtual void slot6(); /* derived name; not traced */
    virtual int slot7();  /* derived name */
};

/* The class whose vtable is at 0x16c7b78 (config/vtables.derived.base.txt;
 * stored by FUN_00958460 and by its destructor FUN_0137e6e0): secondary
 * vtables whose pointers are at 0x16c7c10 (offset to top -0x120: one slot,
 * 0x95a1b0), 0x16c7c28 (-0x128; slot 0 the thunk 0x95b980 of FUN_0095b960),
 * 0x16c7c40 (-0x130: two slots, both pure) and 0x16c7c60 (-0x140:
 * Object016cc450's three, slot 0 pure, then the thunks FUN_0137bfe0 and
 * FUN_0137e0f0 of slots 11 and 12). The bases' sizes between their vptrs
 * are those offsets. Slots 2 to 4 of the primary vtable are Object016b9108's
 * (FUN_00cb66f0 and the two empty ones), 13 and 14 pure.
 *
 * The primary base is ParticleRenderExt, Object016d18b0
 * (tlg_game_object016d18b0.h; this class registers as
 * "TricoParticleRenderableObject", 0x210 bytes, parent ParticleRenderExt,
 * at 0x9398e5): the constructor FUN_00958460 calls Object016ba190's
 * constructor 0xd23490 and sets ParticleRenderExt's words (0x958695 to
 * 0x9586c4) before it stores the vptr at 0x16c7b88, and the destructor
 * FUN_0137e6e0 ends in a jump to Object016ba190's destructor 0xd237d0,
 * ParticleRenderExt's own being empty. */
class Base016c7b78_120 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; 0x95a1b0, not traced */
};

class Base016c7b78_128 /* derived name */
{
  public:
    virtual void FUN_0095b960() = 0; /* derived name */
};

class Base016c7b78_130 /* derived name */
{
  public:
    /* overridden by the class at 0x16b0fb0 (slots 15 and 16 of its primary
     * vtable, their thunks 0x95d140 and 0x95ffc0); not traced */
    virtual void FUN_0095c380() = 0;
    virtual void FUN_0095d150() = 0;

    u8 unknown8[8];
};

/* derived names: an element of the two arrays below, with nothing to
 * release (their blocks are given back whole); not traced */
struct Element016c7b78 {
    u8 unknown0[0x4];
};

/* The base at +0x140 is Object016cc450 (its vptr and its reference at +0x148
 * are what the destructor leaves last: `lea rax, [0x16cc460]; mov
 * [r15+0x140], rax; mov r14, [r15+0x148]` at 0x137e8f0); the object it
 * holds is asked its slot 5 by slot 11 here (FUN_0137e150) and its slot 7
 * by the overrider of Object016cc450's slot 0 in the class at 0x16b0fb0.
 * The destructor's body is empty: it stores the five vptrs, gives back the
 * two arrays' blocks (+0x198, then +0x180), releases the references at
 * +0x178 and +0x170 and the name at +0x168, then the base at +0x140's
 * reference, and jumps to the primary base's. */
class Object016c7b78 /* derived name */
    : public Object016d18b0,
      public Base016c7b78_120,
      public Base016c7b78_128,
      public Base016c7b78_130,
      public Object016cc450
{
  public:
    virtual ~Object016c7b78();
    /* Slots 7 to 9: FUN_00958920, FUN_00958c20, FUN_00959ad0; the first
     * two override Object01343880's slots 7 and 8. */
    void FUN_001af750();
    void slot8();
    virtual void slot9(); /* derived name; not traced */
    /* Slot 10 of the primary vtable (its pointer at 0x16c7bd8). */
    void FUN_0095b960();
    /* Slots 11 and 12: FUN_0137e150 and FUN_0137e170, the overriders of
     * Object016cc450's slots 1 and 2 (their thunks FUN_0137bfe0 and
     * FUN_0137e0f0); 13 and 14 pure (in the class at 0x16b0fb0 FUN_0137e180
     * and FUN_0137e190). */
    void FUN_0137ba50();
    void FUN_0137ba70(int bits);
    virtual void slot13() = 0;       /* derived name; not traced */
    virtual void slot14() const = 0; /* derived name; not traced */
    /* derived name: the render object set up from its information object
     * (slot 9 of the class at 0x16b1168, FUN_009611a0, calls it last; it
     * reads the information's particleType at +0x58); not traced */
    void FUN_0095b9a0(Object016ccce8 *information);

  protected:
    /* defined beside the creator (func_00961580.cpp), whose unit's vector
     * constants the transform is copied from */
    Object016c7b78(const Name &name);

  private:
    int unknown150; /* +0x150 (0x958f29) */
    int unknown154; /* +0x154 */
    int unknown158; /* +0x158 (0x95a2c2) */
    int unknown15c; /* +0x15c */
    int unknown160; /* +0x160 */
    int unknown164; /* +0x164 */

  public:
    /* +0x168 and +0x170: given by FUN_009611a0 from its source */
    Name name168;
    u8 unknown16c[0x4];
    Ref00503fb0<Object016b9108> held170;

  private:
    Ref00503fb0<Object016b9108> held178;     /* +0x178 */
    Array01343a80<Element016c7b78> array180; /* +0x180 */
    Array01343a80<Element016c7b78> array198; /* +0x198 */
    Float4 transform1b0[4];                  /* +0x1b0 */

  public:
    int unknown1f0;

  protected:
    int unknown1f4; /* +0x1f4: bits (4 to 0x80 set by FUN_0095b9a0) */
    int unknown1f8; /* +0x1f8: set by FUN_0095b9a0 (0x95b9c4), not by the constructor */
    int unknown1fc; /* +0x1fc */
    int unknown200; /* +0x200: 0 or 1 (0x95c351) */
};

/* derived name: the fields of the class at 0x16b0fb0 from +0x204 to
 * +0x2a4, a base with no virtual function declared first: FUN_00958460 sets
 * them before it builds the base at 0x16c7b78. ParticleRenderable's
 * registration (0x93a2d5) records no fields: each type is its readers'
 * (slot 9 FUN_0095be70, slot 16 FUN_0095d150); a field they only copy
 * keeps the type of its constant. */
struct Params016b0fb0 /* derived name */
{
    Params016b0fb0()
        : unknown204(0), unknown208(0.0f), unknown20c(2), unknown210(0.0f), unknown214(0),
          unknown218(0), unknown220{0.0f, 0.0f, 0.0f, 0.0f}, unknown230(0.0f), unknown234(2.0f),
          unknown238(0), unknown23c(0), unknown240(0), unknown244(0), unknown248(0),
          unknown24c{1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f}, unknown26c(0),
          unknown270(1.0f), unknown274(0), unknown278(0.01f), unknown27c(0.0f), unknown280(0.0f),
          unknown284(-1), unknown288{0.0f, 0.0f}, unknown290(1.0f), unknown294(0), unknown298(0),
          unknown29c{0.0f, 1.0f}, unknown2a4(0.2f)
    {
    }

    int unknown204;
    float unknown208;
    int unknown20c; /* 0, 1 or 2 (0x95bf0d) */
    float unknown210;
    int unknown214;
    int unknown218;
    u8 unknown21c[0x4];
    float unknown220[4];
    float unknown230; /* 0x95c181 */
    float unknown234;
    int unknown238; /* 0 or 2 (0x95bff4, 0x95c016) */
    int unknown23c;
    int unknown240; /* 0x95c005 */
    int unknown244;
    int unknown248;
    float unknown24c[8];
    int unknown26c; /* converted to float (0x95c138) */
    float unknown270;
    int unknown274;
    float unknown278;
    float unknown27c; /* 0x95d2c0 */
    float unknown280;
    int unknown284;      /* bits (0x95c051) */
    float unknown288[2]; /* read whole (0x95c254) */
    float unknown290;
    int unknown294;
    int unknown298;      /* copied to the record's ints (0x95c27f, +0x78) */
    float unknown29c[2]; /* copied whole (0x95c28e) */
    float unknown2a4;
};

/* derived name: the counted reference at +0x2a8 of the class at 0x16b0fb0,
 * a second base built after the fields above and before the base at
 * 0x16c7b78 (0x958673) and released after that base's destructor (0x137e26f).
 * It cannot share the fields' base: their first word is at +0x204 and a
 * base holding a pointer starts on an 8-byte boundary. Slot 9 hands it on
 * (0x95c2ff, FUN_00cca970); not traced. */
struct Held016b0fb0 /* derived name */
{
    Ref00503fb0<Object016b9108> held2a8; /* +0x2a8 */
};

/* The class whose vtable is at 0x16b0fb0 (stored by FUN_00958460 after the
 * vtable of its base at 0x16c7b78): slots 15 and 16 its own (FUN_0095c380,
 * FUN_0095d150), slot 17 FUN_0137e1e0, the overrider of Object016cc450's
 * slot 0 (the base at +0x140; its thunk 0x137e100). */
class Object016b0fb0 /* derived name */
    : public Params016b0fb0,
      public Held016b0fb0,
      public Object016c7b78
{
  public:
    Object016b0fb0(const Name &name) : Object016c7b78(name) {}

    /* slot 0 (FUN_0137e260; slot 1 FUN_0137e300 the deleting one), defined
     * empty in leaf_0137e260.cpp: no vptr stored, the base at 0x16c7b78's
     * destructor called (0x137e6e0), then the reference at +0x2a8 released */
    virtual ~Object016b0fb0();

    void slot13();       /* FUN_0137e180 */
    void slot14() const; /* FUN_0137e190 */
    void FUN_0095c380(); /* slot 15 */
    void FUN_0095d150(); /* slot 16 */
    int FUN_0137ba60();  /* slot 17 */
};

/* The classes whose vtables are at 0x16b13b8 (stored by FUN_00961a00),
 * 0x16b1468 (FUN_00969cd0) and 0x16b59a0 (FUN_00b3dc00)
 * (config/vtables.derived.base.txt), each over Class137ba70 with an array of
 * counted references of its own (+0x48 in the first, +0x58 in the others),
 * its secondary vtables at offsets 0x28 and 0x30 (their offsets to top):
 * slot 5 their own (FUN_009666d0, FUN_0096a290, FUN_00b3e270, the overriders
 * of FUN_0137ba50, their thunks in the base at +0x30 0x9667c0, 0x96a380 and
 * 0xb3e360), slot 6 Class137ba70's (0x4340) in the first and its own in the
 * others (FUN_0096a170, FUN_00b3e130, their thunks in the base at +0x28
 * 0x96a280 and 0xb3e260), slot 8 Class137ba70's but in 0x16b1468
 * (FUN_0096a390, its thunk 0x96a480). The destructor is each class's key
 * function: its complete destructor stores the three vptrs, tears the array
 * down (`lea rdi, [r15+0x48]; call 0x134f620`), then the bases' (FUN_0137eb00,
 * FUN_0137faa0, FUN_013967a0; the deleting ones beside them in slot 1). */
class Object016b13b8 : public Class137ba70 /* derived name */
{
  public:
    /* "TricoParticleParameterSet" (regs FUN_0092ddb0 0x934fb3: 0x70 bytes,
     * parent TricoParticleInstanceFactory; fields "Version" +0x40,
     * "TricoParticleParameterTable" +0x48 (kind 12, an array), "Tag" +0x60,
     * "InitialUpdate" +0x64, "cull" +0x68); inlined in the creator
     * FUN_00961a00 (0x961b0d to 0x961b8e): the version 80000, the array
     * with its lock word at +0x5c cleared, the cull flag 1 */
    Object016b13b8(const Name &name)
        : Class137ba70(name), Version(80000), Tag(0), InitialUpdate(0), cull(1)
    {
    }

    virtual ~Object016b13b8();
    void FUN_0137ba50(); /* FUN_009666d0 */
    /* Slots 9 to 11: FUN_00967110, FUN_009667d0, FUN_009668e0. */
    virtual void slot9();  /* derived name; not traced */
    virtual void slot10(); /* derived name; not traced */
    virtual void slot11(); /* derived name; not traced */

  private:
    int Version; /* +0x40 */
    /* +0x48: the tables (kind 12 of "TricoParticleParameterTable") */
    Array01343a80<Ref00503fb0<Object016b9108>> TricoParticleParameterTable;
    int Tag;           /* +0x60 */
    int InitialUpdate; /* +0x64 */
    int cull;          /* +0x68 */
};

class Object016cd098;

/* derived names: "TricoTextureObjectFactory" (regs FUN_0092ddb0 0x9321a5: 0x40 bytes, parent
 * ParticleObject, Class137ba70): nothing of its own but slot 9, which the class below fills */
class Factory058219f8 : public Class137ba70 /* derived name */
{
  public:
    Factory058219f8(const Name &name) : Class137ba70(name) {}

    virtual Object016cd098 *slot9() = 0; /* derived name */
};

/* derived name: what ParticleTextureInformation adds to TricoTextureObjectFactory, its registered
 * fields named as registered (regs FUN_0092ddb0 0x93b201): a base with no virtual function,
 * constructed before the class's vptr stores, so the creator clears it with the reference at
 * +0x38 in one run (0x969c66, 0x969c6c: +0x38 to +0x53) and stores the vptrs after */
struct Params016ccff8 /* derived name */
{
    Params016ccff8() : unknown40(0), unknown44(0), rotationType(0), alphaSync(0), blendOffset(0) {}

    int unknown40;     /* +0x40 */
    int unknown44;     /* +0x44 */
    int rotationType;  /* +0x48 */
    int alphaSync;     /* +0x4c */
    float blendOffset; /* +0x50 */
};

/* derived names: the class whose vtable is at 0x16ccff8
 * (config/vtables.derived.base.txt, stored by FUN_00969b40): "ParticleTextureInformation"
 * (regs FUN_0092ddb0 0x93b201: 0x58 bytes, parent TricoTextureObjectFactory). Slots 0 and 1
 * are the destructors folded with Object016b10c8's (0x1397860, 0x1397980: its destructor is
 * implicit, in line in the derived classes' (FUN_0137faa0)); slots 5 to 8
 * Class137ba70's; slot 9 the library's `return 0` (FUN_000042d0). */
class Object016ccff8 : public Factory058219f8, public Params016ccff8 /* derived name */
{
  public:
    Object016ccff8(const Name &name) : Factory058219f8(name) {}

    virtual Object016cd098 *slot9();
};

class Object0096a0a0; /* tlg_game_object0096a0a0.h */

/* derived names: "TricoParticleTextureSetNormal" (regs FUN_0092ddb0 0x945515: 0x70 bytes,
 * parent ParticleTextureInformation; its "TricoParticleTextureSet" array of kind 12 at +0x58) */
class Object016b1468 : public Object016ccff8 /* derived name */
{
  public:
    /* inlined in the creator FUN_00969cd0 (0x969ddd to 0x969e4a): the second base and the
     * reference at +0x38 cleared in one run, the vptrs, then the array with its lock word
     * at +0x6c */
    Object016b1468(const Name &name) : Object016ccff8(name) {}

    virtual ~Object016b1468();
    void FUN_0137ba50();              /* FUN_0096a290 */
    int FUN_00004340(int mask) const; /* FUN_0096a170 */
    void FUN_0137ba70(int bits);      /* FUN_0096a390 */
    /* Slot 9: FUN_0096a0a0, a new object over this one (leaf_0096a170.cpp) */
    virtual Object016cd098 *slot9(); /* derived name */

  private:
    /* +0x58: the texture sets (kind 12 of "TricoParticleTextureSet") */
    Array01343a80<Ref00503fb0<Object016b9108>> unknown58;
};

/* "TricoParticleSwingSetNormal" (regs FUN_0092ddb0 0x944255: 0x70 bytes, its
 * type at 0x58331f0, which the creator FUN_00b3dc00 leaves for the root's
 * constructor; the parent "ParticleSwingObjectInformation", 0x58 bytes, the
 * type of the creator of Object016b5900): the class whose vtable is at
 * 0x16b59a0 */
class TricoParticleSwingSetNormal : public Object016cf1c0
{
  public:
    /* inlined in its creator FUN_00b3dc00 after Object016cf1c0's members and
     * this class's vptrs: the array at +0x58 empty, its heap the current
     * one, its lock made free (0xb3dd7f..0xb3ddb0) */
    TricoParticleSwingSetNormal(const Name &name) : Object016cf1c0(name) {}

    virtual ~TricoParticleSwingSetNormal();
    void FUN_0137ba50();              /* FUN_00b3e270 */
    int FUN_00004340(int mask) const; /* FUN_00b3e130 */
    void *slot9(void *context); /* FUN_00b3de50 (leaf_00b3de50.cpp): the swung particle object */

    /* +0x58: the swings ("ParticlePositionSwing", regs FUN_0092ddb0
     * 0x944255), an array with its lock: the lock word at +0x6c made free
     * last (0xb3ddb0); FUN_009629c0 sets its elements by compare-and-swap
     * (0x962eb6) */
    Array01343a80<Ref00503fb0<Object016b9108>> swings;
};

static_assert(sizeof(TricoParticleSwingSetNormal) == 0x70,
              "TricoParticleSwingSetNormal is registered with 0x70 bytes");

/* The class whose vtable is at 0x16cd098 (config/vtables.derived.base.txt,
 * stored by FUN_0096a0a0, the creator of the class over it at 0x16b1508):
 * three bases, at +0x0 (slot 2 0x69a0, slots 3 and 4 pure), +0x10
 * (Object016cc450) and +0x20 (one pure slot), their offsets to top in the
 * vtable. Its destructor is its key function and holds only the base at
 * +0x10's (FUN_0137fe90: the vptr at +0x10, the reference at +0x18); the
 * deleting one is FUN_0137ff30. */
class Base016cd098_0 /* derived name */
{
  public:
    /* the int cleared (FUN_0096a0a0: `mov dword [rbx+8], 0`, first) */
    Base016cd098_0() : unknown8(0) {}

    virtual ~Base016cd098_0() {}

    virtual void slot2(); /* derived name; 0x69a0, not traced */

    int unknown8; /* +0x8 */
};

struct Object009690d0; /* tlg_game_object009690d0.h */

class Base016cd098_20 /* derived name */
{
  public:
    /* the slots of the object's target filled (FUN_00969e90 in
     * Object0096a0a0) */
    virtual int slot0(Object009690d0 *object) = 0; /* derived name */
};

class Object016cd098 /* derived name */
    : public Base016cd098_0,
      public Object016cc450,
      public Base016cd098_20
{
  public:
    Object016cd098() {}

    virtual ~Object016cd098();
    virtual void slot3() = 0; /* derived name; not traced */
    virtual void slot4() = 0; /* derived name; not traced */
};

#endif
