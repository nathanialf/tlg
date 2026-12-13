/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* The type registration FUN_00a06650 with the six tables of named values it
 * names its fields by, and the slots that read the same tables: each
 * accessor is static, so it is held here with every one of its callers
 * (DECISIONS.md D50's addendum). */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the accessor of the table of 34 named values: the guarded
 * static array at 0x5828490 (guard 0x5828488; its destructor
 * FUN_00a65f10 registered with __cxa_atexit) and the guarded static table
 * over it at 0x5828630 (guard 0x5828628, vtable 0x16ce490). Called by the
 * three slots below and by FUN_00a06650; static, as DECISIONS.md D50's
 * addendum rules: the base drops its constant return, which IPSCCP does
 * for local linkage only. */
extern const char D_15c7e60[8];  /* "Default" */
extern const char D_15a5590[7];  /* "Gravel" */
extern const char D_15a5597[5];  /* "Sand" */
extern const char D_15a559c[6];  /* "Stone" */
extern const char D_15a55a2[5];  /* "Rock" */
extern const char D_15a55a7[5];  /* "Soil" */
extern const char D_15a55ac[6];  /* "Swamp" */
extern const char D_15a55b2[5];  /* "Leaf" */
extern const char D_15a55b7[6];  /* "Grass" */
extern const char D_15a55bd[10]; /* "LongGrass" */
extern const char D_15a55c7[5];  /* "Wood" */
extern const char D_15a55cc[10]; /* "ThickWood" */
extern const char D_15a55d6[8];  /* "Shallow" */
extern const char D_15b83f0[6];  /* "Water" */
extern const char D_15a55de[6];  /* "Metal" */
extern const char D_15a55e4[11]; /* "ThickMetal" */
extern const char D_15a55ef[7];  /* "Bronze" */
extern const char D_15a55f6[6];  /* "Glass" */
extern const char D_15a55fc[9];  /* "NoEffect" */
extern const char D_15a5605[10]; /* "StoneTile" */
extern const char D_15a560f[6];  /* "River" */
extern const char D_15a5615[4];  /* "Ivy" */
extern const char D_15a5619[4];  /* "Mud" */
extern const char D_15a561d[7];  /* "Branch" */
extern const char D_15a5624[11]; /* "MetalFence" */
extern const char D_15a562f[10]; /* "TreeTrunk" */
extern const char D_15a5639[10]; /* "LimeStone" */
extern const char D_15a5643[14]; /* "LimeStoneTile" */
extern const char D_15a5651[10]; /* "LimeMetal" */
extern const char D_15a565b[15]; /* "LimeMetalFence" */
extern const char D_15a566a[11]; /* "LimeGravel" */
extern const char D_15a5675[19]; /* "StoneTile_NoEffect" */
extern const char D_15a5688[11]; /* "ShortGrass" */
extern const char D_15a5693[18]; /* "NoSecondaryEffect" */

static Object016ce490 &FUN_00a64740()
{
    static NamedValue D_5828490[] = {
        {D_15c7e60, {0x7f, 0x7f, 0x7f}, 0},  {D_15a5590, {0x96, 0x96, 0x32}, 1},
        {D_15a5597, {0xff, 0xff, 0x7f}, 2},  {D_15a559c, {0xff, 0xff, 0x00}, 3},
        {D_15a55a2, {0xff, 0x7f, 0xff}, 4},  {D_15a55a7, {0xff, 0x00, 0xff}, 5},
        {D_15a55ac, {0x7f, 0xff, 0xff}, 6},  {D_15a55b2, {0x00, 0x7f, 0x00}, 7},
        {D_15a55b7, {0x00, 0xff, 0x00}, 8},  {D_15a55bd, {0x00, 0xff, 0x7f}, 9},
        {D_15a55c7, {0xff, 0x7f, 0x00}, 10}, {D_15a55cc, {0x7f, 0x7f, 0x00}, 11},
        {D_15a55d6, {0x00, 0xff, 0xff}, 12}, {D_15b83f0, {0x00, 0x00, 0xff}, 13},
        {D_15a55de, {0xff, 0x00, 0x00}, 14}, {D_15a55e4, {0x7f, 0x7f, 0xff}, 15},
        {D_15a55ef, {0x7f, 0x00, 0xff}, 16}, {D_15a55f6, {0x7f, 0x3f, 0x7f}, 17},
        {D_15a55fc, {0x7f, 0x00, 0x7f}, 18}, {D_15a5605, {0x7f, 0x3f, 0x3f}, 19},
        {D_15a560f, {0x7f, 0x7f, 0x3f}, 20}, {D_15a5615, {0x3f, 0x7f, 0x7f}, 21},
        {D_15a5619, {0x3f, 0x3f, 0x3f}, 22}, {D_15a561d, {0x3f, 0x3f, 0x7f}, 23},
        {D_15a5624, {0xff, 0xbf, 0x20}, 24}, {D_15a562f, {0x7f, 0x20, 0x20}, 25},
        {D_15a5639, {0x33, 0x66, 0xff}, 26}, {D_15a5643, {0x33, 0xcc, 0xcc}, 27},
        {D_15a5651, {0x00, 0x00, 0x99}, 28}, {D_15a565b, {0x32, 0xcd, 0x32}, 29},
        {D_15a566a, {0xe6, 0x9c, 0x4a}, 30}, {D_15a5675, {0x20, 0x7f, 0x7f}, 31},
        {D_15a5688, {0x00, 0x40, 0x00}, 32}, {D_15a5693, {0x7f, 0x7f, 0xfa}, 33},
    };
    static Object016ce490 D_5828630(D_5828490);
    return D_5828630;
}

/* derived names: slots 2 to 4 of the vtable at 0x16ce718 (stored by
 * FUN_0069d690 and FUN_0085eb50; slots 0 and 1 the shared empty and deleting bodies 0x1af750
 * and 0x21a00, an inline empty virtual destructor), each forwarding to slots
 * 3 to 5 of the table FUN_00a64740 returns. The accessor's return is the
 * constant address of its static (IPSCCP over the module), so the call is
 * kept and the table is reached at 0x5828630 directly. */
class Object016ce718 /* derived name */
{
  public:
    virtual ~Object016ce718() {}

    virtual const Name *FUN_0138db60(int index) const;
    virtual int FUN_0138db90(int index) const;
    virtual const char *FUN_0138dbc0(int index, const char *fallback) const;
};

const Name *Object016ce718::FUN_0138db60(int index) const
{
    return FUN_00a64740().entry(index);
}

int Object016ce718::FUN_0138db90(int index) const
{
    return FUN_00a64740().value(index);
}

const char *Object016ce718::FUN_0138dbc0(int index, const char *fallback) const
{
    return FUN_00a64740().name(index, fallback);
}

/* derived names: the accessor of the table of 5 named values: the guarded
 * static array at 0x5828660 (guard 0x5828658; its destructor
 * FUN_00a65f80 registered with __cxa_atexit) and the guarded static table
 * over it at 0x58286a8 (guard 0x58286a0, vtable 0x16ce4d8). Called by the
 * three slots below and by FUN_00a06650; static, as DECISIONS.md D50's
 * addendum rules: the base drops its constant return, which IPSCCP does
 * for local linkage only. */
extern const char D_15a56a5[8];  /* "Nothing" */
extern const char D_15a56ad[5];  /* "Slip" */
extern const char D_15a56b2[8];  /* "Stumble" */
extern const char D_15a56ba[10]; /* "ForceSlip" */
extern const char D_15a56c4[7];  /* "NoJump" */

static Object016ce4d8 &FUN_00a65190()
{
    static NamedValue D_5828660[] = {
        {D_15a56a5, {0x7f, 0x7f, 0x7f}, 0}, {D_15a56ad, {0x40, 0x00, 0x00}, 1},
        {D_15a56b2, {0x40, 0x40, 0x00}, 2}, {D_15a56ba, {0x00, 0x00, 0x40}, 3},
        {D_15a56c4, {0xbf, 0x10, 0x10}, 4},
    };
    static Object016ce4d8 D_58286a8(D_5828660);
    return D_58286a8;
}

/* derived names: slots 2 to 4 of the vtable at 0x16ce750 (stored by
 * FUN_0069d690; slots 0 and 1 the shared empty and deleting bodies 0x1af750
 * and 0x21a00, an inline empty virtual destructor), each forwarding to slots
 * 3 to 5 of the table FUN_00a65190 returns. The accessor's return is the
 * constant address of its static (IPSCCP over the module), so the call is
 * kept and the table is reached at 0x58286a8 directly. */
class Object016ce750 /* derived name */
{
  public:
    virtual ~Object016ce750() {}

    virtual const Name *FUN_0138dbf0(int index) const;
    virtual int FUN_0138dc20(int index) const;
    virtual const char *FUN_0138dc50(int index, const char *fallback) const;
};

const Name *Object016ce750::FUN_0138dbf0(int index) const
{
    return FUN_00a65190().entry(index);
}

int Object016ce750::FUN_0138dc20(int index) const
{
    return FUN_00a65190().value(index);
}

const char *Object016ce750::FUN_0138dc50(int index, const char *fallback) const
{
    return FUN_00a65190().name(index, fallback);
}

/* derived names: the accessor of the table of 2 named values: the guarded
 * static array at 0x58286d0 (guard 0x58286c8; its destructor
 * FUN_00a660b0 registered with __cxa_atexit) and the guarded static table
 * over it at 0x58286f0 (guard 0x58286e8, vtable 0x16ce520). Called by the
 * three slots below and by FUN_00a06650; static, as DECISIONS.md D50's
 * addendum rules: the base drops its constant return, which IPSCCP does
 * for local linkage only. */
extern const char D_15cc29a[6]; /* "FALSE" */
extern const char D_15a56cb[5]; /* "TRUE" */

static Object016ce520 &FUN_00a653b0()
{
    static NamedValue D_58286d0[] = {
        {D_15cc29a, {0x7f, 0x7f, 0x7f}, 0},
        {D_15a56cb, {0x00, 0x00, 0xff}, 1},
    };
    static Object016ce520 D_58286f0(D_58286d0);
    return D_58286f0;
}

/* derived names: slots 2 to 4 of the vtable at 0x16ce788 (stored by
 * FUN_0069d690; slots 0 and 1 the shared empty and deleting bodies 0x1af750
 * and 0x21a00, an inline empty virtual destructor), each forwarding to slots
 * 3 to 5 of the table FUN_00a653b0 returns. The accessor's return is the
 * constant address of its static (IPSCCP over the module), so the call is
 * kept and the table is reached at 0x58286f0 directly. */
class Object016ce788 /* derived name */
{
  public:
    virtual ~Object016ce788() {}

    virtual const Name *FUN_0138dc80(int index) const;
    virtual int FUN_0138dcb0(int index) const;
    virtual const char *FUN_0138dce0(int index, const char *fallback) const;
};

const Name *Object016ce788::FUN_0138dc80(int index) const
{
    return FUN_00a653b0().entry(index);
}

int Object016ce788::FUN_0138dcb0(int index) const
{
    return FUN_00a653b0().value(index);
}

const char *Object016ce788::FUN_0138dce0(int index, const char *fallback) const
{
    return FUN_00a653b0().name(index, fallback);
}

/* derived names: the accessor of the table of 2 named values: the guarded
 * static array at 0x5828770 (guard 0x5828768; its destructor
 * FUN_00a661b0 registered with __cxa_atexit) and the guarded static table
 * over it at 0x5828790 (guard 0x5828788, vtable 0x16ce5b0). Called by the
 * three slots below and by FUN_00a06650; static, as DECISIONS.md D50's
 * addendum rules: the base drops its constant return, which IPSCCP does
 * for local linkage only. */

static Object016ce5b0 &FUN_00a65650()
{
    static NamedValue D_5828770[] = {
        {D_15cc29a, {0x7f, 0x7f, 0x7f}, 0},
        {D_15a56cb, {0xff, 0x00, 0x00}, 1},
    };
    static Object016ce5b0 D_5828790(D_5828770);
    return D_5828790;
}

/* derived names: slots 2 to 4 of the vtable at 0x16ce7f8 (stored by
 * FUN_0069d690; slots 0 and 1 the shared empty and deleting bodies 0x1af750
 * and 0x21a00, an inline empty virtual destructor), each forwarding to slots
 * 3 to 5 of the table FUN_00a65650 returns. The accessor's return is the
 * constant address of its static (IPSCCP over the module), so the call is
 * kept and the table is reached at 0x5828790 directly. */
class Object016ce7f8 /* derived name */
{
  public:
    virtual ~Object016ce7f8() {}

    virtual const Name *FUN_0138dda0(int index) const;
    virtual int FUN_0138ddd0(int index) const;
    virtual const char *FUN_0138de00(int index, const char *fallback) const;
};

const Name *Object016ce7f8::FUN_0138dda0(int index) const
{
    return FUN_00a65650().entry(index);
}

int Object016ce7f8::FUN_0138ddd0(int index) const
{
    return FUN_00a65650().value(index);
}

const char *Object016ce7f8::FUN_0138de00(int index, const char *fallback) const
{
    return FUN_00a65650().name(index, fallback);
}

/* derived names: the accessor of the table of 2 named values: the guarded
 * static array at 0x58287c0 (guard 0x58287b8; its destructor
 * FUN_00a66230 registered with __cxa_atexit) and the guarded static table
 * over it at 0x58287e0 (guard 0x58287d8, vtable 0x16ce5f8). Called by the
 * three slots below and by FUN_00a06650; static, as DECISIONS.md D50's
 * addendum rules: the base drops its constant return, which IPSCCP does
 * for local linkage only. */

static Object016ce5f8 &FUN_00a657a0()
{
    static NamedValue D_58287c0[] = {
        {D_15cc29a, {0x7f, 0x7f, 0x7f}, 0},
        {D_15a56cb, {0xff, 0x00, 0x00}, 1},
    };
    static Object016ce5f8 D_58287e0(D_58287c0);
    return D_58287e0;
}

/* derived names: slots 2 to 4 of the vtable at 0x16ce830 (stored by
 * FUN_0069d690; slots 0 and 1 the shared empty and deleting bodies 0x1af750
 * and 0x21a00, an inline empty virtual destructor), each forwarding to slots
 * 3 to 5 of the table FUN_00a657a0 returns. The accessor's return is the
 * constant address of its static (IPSCCP over the module), so the call is
 * kept and the table is reached at 0x58287e0 directly. */
class Object016ce830 /* derived name */
{
  public:
    virtual ~Object016ce830() {}

    virtual const Name *FUN_0138de30(int index) const;
    virtual int FUN_0138de60(int index) const;
    virtual const char *FUN_0138de90(int index, const char *fallback) const;
};

const Name *Object016ce830::FUN_0138de30(int index) const
{
    return FUN_00a657a0().entry(index);
}

int Object016ce830::FUN_0138de60(int index) const
{
    return FUN_00a657a0().value(index);
}

const char *Object016ce830::FUN_0138de90(int index, const char *fallback) const
{
    return FUN_00a657a0().name(index, fallback);
}

/* derived names: the accessor of the table of 9 named values: the guarded
 * static array at 0x58288c0 (guard 0x58288b8; its destructor
 * FUN_00a663f0 registered with __cxa_atexit) and the guarded static table
 * over it at 0x5828938 (guard 0x5828930, vtable 0x16ce6d0). Called by the
 * three slots below and by FUN_00a06650; static, as DECISIONS.md D50's
 * addendum rules: the base drops its constant return, which IPSCCP does
 * for local linkage only. */
extern const char D_15a56d4[6]; /* "Floor" */
extern const char D_15a56da[5]; /* "Wall" */
extern const char D_15a56df[5]; /* "Roof" */
extern const char D_15a56e4[6]; /* "Fence" */
extern const char D_15a56ea[7]; /* "Pillar" */
extern const char D_15a56f1[6]; /* "Torch" */
extern const char D_15a9055[7]; /* "Switch" */
extern const char D_15a56f7[4]; /* "Far" */

static Object016ce6d0 &FUN_00a65bd0()
{
    static NamedValue D_58288c0[] = {
        {D_15a56a5, {0x7f, 0x7f, 0x7f}, 0}, {D_15a56d4, {0x7f, 0x40, 0x00}, 1},
        {D_15a56da, {0x00, 0x7f, 0x00}, 2}, {D_15a56df, {0x40, 0x7f, 0xbf}, 3},
        {D_15a56e4, {0x00, 0xff, 0xff}, 4}, {D_15a56ea, {0x7f, 0xbf, 0x40}, 5},
        {D_15a56f1, {0xff, 0x00, 0x7f}, 6}, {D_15a9055, {0x00, 0x00, 0x7f}, 7},
        {D_15a56f7, {0xbf, 0xbf, 0xbf}, 8},
    };
    static Object016ce6d0 D_5828938(D_58288c0);
    return D_5828938;
}

/* derived names: slots 2 to 4 of the vtable at 0x16ce8d8 (stored by
 * FUN_0069d690; slots 0 and 1 the shared empty and deleting bodies 0x1af750
 * and 0x21a00, an inline empty virtual destructor), each forwarding to slots
 * 3 to 5 of the table FUN_00a65bd0 returns. The accessor's return is the
 * constant address of its static (IPSCCP over the module), so the call is
 * kept and the table is reached at 0x5828938 directly. */
class Object016ce8d8 /* derived name */
{
  public:
    virtual ~Object016ce8d8() {}

    virtual const Name *FUN_0138dfe0(int index) const;
    virtual int FUN_0138e010(int index) const;
    virtual const char *FUN_0138e040(int index, const char *fallback) const;
};

const Name *Object016ce8d8::FUN_0138dfe0(int index) const
{
    return FUN_00a65bd0().entry(index);
}

int Object016ce8d8::FUN_0138e010(int index) const
{
    return FUN_00a65bd0().value(index);
}

const char *Object016ce8d8::FUN_0138e040(int index, const char *fallback) const
{
    return FUN_00a65bd0().name(index, fallback);
}

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00a06640.cpp), and the
 * registry's entry of a new type: the registry, the type's name, the
 * parent's name's index, the object's size, the field records, the caller's
 * int, the creator, the deleter, then a pointer and an int, both 0 here;
 * the type it made is returned */
class Object00cb65f0;
Object016b9108 *FUN_00a064d0(void *, const Name &name);
void FUN_00a06640(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* derived names: the registered type (leaf_00a07310.cpp reads it) */
extern Type00503fb0 *D_5826b50;

/* derived names: the class's name, and its parent's: guarded statics
 * (0x5826b60, guard 0x5826b58; 0x57ca3b8, guard 0x57ca3b0, among the
 * parent's own data), each registered with Name's destructor 0x1331800;
 * the registry's pointer is read before the first guard, as the first
 * argument */
static const Name &typeName() /* derived name */
{
    static Name D_5826b60("RBAttributeExt", false); /* derived name */
    return D_5826b60;
}

inline const Name &entityExtName() /* derived name */
{
    static Name D_57ca3b8("EntityExt", false); /* derived name */
    return D_57ca3b8;
}

/* derived names: the registration of the class "RBAttributeExt" under
 * "EntityExt" (Object016b1b48, leaf_00a07210.cpp; 0x50 bytes), once, on the
 * heap of the table's third owner: its six fields, each a value of a table
 * of named values, appended to a locked local array under the array's
 * lock, then the registry's entry. Called by FUN_001bd010. */
// NONMATCHING: 18/632 by position, 586/632 in common: the calls, their
// arguments and their order are the base's, and each field's block is; left: the
// creator's and deleter's defaults are GOT loads under cmove (FUN_00a064d0 not
// in the module; the base's lea then cmovne), the two lock-wait loops lack the
// base's pushfq/popfq pair, the first two arguments' registers are swapped
// (r13 and the slot at rbp-0xd8), the heap index is a call single-unit
void FUN_00a06650(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    ThreadHeapScope05943280 scope(D_5943280[2]);
    if (D_5826b50)
        return;
    Array01343a80<Record002033c0> fields;
    Record002033c0 field;
    fields.lock.lock();
    field.setNamed(0xc, 0x1000000, &FUN_00a64740(), Name("material", false), 0x34);
    fields.push(field);
    field.setNamed(0xc, 0x1000000, &FUN_00a65190(), Name("action", false), 0x38);
    fields.push(field);
    field.setNamed(0xc, 0x1000000, &FUN_00a653b0(), Name("grip", false), 0x44);
    fields.push(field);
    field.setNamed(0xc, 0x1000000, &FUN_00a65650(), Name("stair", false), 0x48);
    fields.push(field);
    field.setNamed(0xc, 0x1000000, &FUN_00a657a0(), Name("beam", false), 0x3c);
    fields.push(field);
    field.setNamed(0xc, 0x1000000, &FUN_00a65bd0(), Name("bgParts", false), 0x40);
    fields.push(field);
    fields.lock.unlock();
    D_5826b50 =
        FUN_00cbb0e0(D_5945a38, typeName(), entityExtName().index, 0x50, &fields, flags,
                     create ? create : FUN_00a064d0, destroy ? destroy : FUN_00a06640, 0, 0);
}
