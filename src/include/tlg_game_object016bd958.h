/* src/include/tlg_game_object016bd958.h: the class whose vtable is at
 * 0x16bd958 and the records it holds (game region; docs/TARGETS.md). Every
 * name here is derived. Its constructor, destructor and slot 11 are in
 * leaf_00e57ec0.cpp. */
#ifndef TLG_GAME_OBJECT016BD958_H
#define TLG_GAME_OBJECT016BD958_H

#include "tlg_game_jsbuffer.h"
#include "tlg_game_jsdevicecontext.h"
#include "tlg_game_member00e57ec0.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_shared.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived name: the object at +0x30 of the record below, its view at
 * +0x48 bound by slot 11 as stage 1's first shader resource */
struct View00e58a70 /* derived name */
{
    u8 unknown0[0x48];
    JsShaderResourceView *value; /* +0x48 */
};

/* derived name: the record the object owns at +0x320: two references to
 * 64-bit-counted objects at +0x10 and +0x28, dropped last first when the
 * destructor (FUN_00e580b0) deletes it, and a pointer at +0x30 (slot 11);
 * the rest not traced */
struct Record00e580b0 /* derived name */
{
    u8 unknown0[0x10];
    SharedRef00901550<JsUnknown> shared10; /* +0x10 */
    u8 unknown18[0x10];
    SharedRef00901550<JsBuffer> shared28; /* +0x28: slot 11's constant buffer */
    View00e58a70 *view30;                 /* +0x30 */
};

/* derived name: a pointer that owns its object and deletes it when it goes
 * (0xe58142: `test rbx, rbx; je` around the record's teardown and operator
 * delete, after the member above it at +0x3b0 is released) */
template <class T> class Owned00e580b0 /* derived name */
{
  public:
    Owned00e580b0() : object(0) {}

    ~Owned00e580b0()
    {
        delete object;
    }

    T *operator->() const
    {
        return object;
    }

  private:
    T *object;
};

/* derived names: the class whose vtable is at 0x16bd958
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00e57ec0
 * and its complete destructor FUN_00e580b0), a scene node
 * (Object016b85e0); FUN_00e57d60 makes one (0x3e0 bytes) for the type
 * registry. The constructor sets its parameters: the flags at +0x238 (bits
 * 0 and 3 set last, after the reference), colours, vectors and floats, and
 * the counted reference at +0x3b0 to the object the global record's
 * member at +0x38 holds at +0x30. The fields the constructor leaves alone
 * are not traced. */
/* derived names: the node with flags at +0x238 and the int at +0x23c that
 * Object016bd958 and its siblings (the classes FUN_00c2a730, FUN_00814b80
 * and FUN_00e5a170 build: 0 and 1 stored, bits set in the flags by the
 * derived constructor's body) share: their stores come before the derived
 * vptr's (`mov dword [rbx+0x238], 0; mov dword [rbx+0x23c], 1; mov [rbx],
 * rax`), its own vptr store removed as dead. Its vtable is not referenced
 * by any byte and not traced. */
class FlaggedNode00e57ec0 : public Object016b85e0 /* derived name */
{
  public:
    FlaggedNode00e57ec0(const Name &name) : Object016b85e0(name), flags(0), unknown23c(1) {}

    virtual ~FlaggedNode00e57ec0() {}

  protected:
    u32 flags;      /* +0x238 */
    int unknown23c; /* +0x23c */
};

class Object016bd958 : public FlaggedNode00e57ec0 /* derived name */
{
  public:
    Object016bd958(const Name &name);
    virtual ~Object016bd958();
    virtual void slot10(); /* derived name; FUN_00e581f0, not traced */
    virtual void slot11(); /* derived name; FUN_00e58a70 */

  private:
    u8 unknown240[0x10];
    Float4 unknown250; /* +0x250 */
    Float4 unknown260; /* +0x260 */
    Float4 unknown270; /* +0x270 */
    u8 unknown280[0x10];
    float unknown290;  /* +0x290 */
    Float4 unknown294; /* +0x294 */
    float unknown2a4;  /* +0x2a4 */
    float unknown2a8;  /* +0x2a8 */
    float unknown2ac;  /* +0x2ac */
    u8 unknown2b0[0x30];
    Float4 unknown2e0; /* +0x2e0 */
    u8 unknown2f0[0x10];
    Float4 unknown300;                    /* +0x300 */
    Member00e57ec0 unknown310;            /* +0x310: not stored by the constructor */
    Owned00e580b0<Record00e580b0> record; /* +0x320 */
    u8 unknown328[0x8];
    int unknown330;          /* +0x330 */
    Color00c8abb0 colour334; /* +0x334 */
    u8 unknown33c[0x4];
    Float4 unknown340;       /* +0x340 */
    Color00c8abb0 colour350; /* +0x350 */
    Color00c8abb0 colour358; /* +0x358 */
    Float4 unknown360;       /* +0x360 */
    float unknown370;        /* +0x370 */
    float unknown374;        /* +0x374 */
    float unknown378;        /* +0x378 */
    u8 unknown37c[0x4];
    Float4 unknown380; /* +0x380 */
    Float4 unknown390; /* +0x390 */
    float unknown3a0;  /* +0x3a0 */
    float unknown3a4;  /* +0x3a4 */
    float unknown3a8;  /* +0x3a8 */
    u8 unknown3ac[0x4];
    Ref00503fb0<Object00d6eeb0> held; /* +0x3b0 */
    float unknown3b8;                 /* +0x3b8 */
    u8 unknown3bc[0x4];
    Float4 unknown3c0; /* +0x3c0 */
    float unknown3d0;  /* +0x3d0 */
};

#endif
