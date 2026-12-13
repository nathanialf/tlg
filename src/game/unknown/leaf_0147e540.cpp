/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d6b08.h"
#include "tlg_math.h"

/* derived names: the two entry indices each class's slot 2 reads, ints of
 * the maker's unit (FUN_0122be10's, written there; FUN_0123ed80 reads them
 * too) */
extern int D_5ad7934;
extern int D_5ad7938;
extern int D_5ad7948;
extern int D_5ad794c;
extern int D_5ad795c;
extern int D_5ad7960;
extern int D_5ad7970;
extern int D_5ad7974;

/* derived name: the product of two rotations (leaf_013439c0.cpp) */
void FUN_013439c0(Float4A *product, const Float4A *first, const Float4A *second); /* derived name */

/* derived names: the class whose vtable is at 0x16d7078
 * (config/vtables.derived.base.txt, stored by FUN_0122be10), derived from
 * Object016d6b08: slot 2 is its own (FUN_0147e540), slot 4 FUN_0147e600.
 * Its destructor is the implicit one: slot 2 is the key function, so this
 * file emits the vtable. */
class Object016d7078 : public Object016d6b08 /* derived name */
{
  public:
    virtual void slot2(); /* derived name */
};

/* derived name: the base's slot 2, then the rotation of the target's entry
 * D_5ad7934, inverted (x, y and z negated), times the rotation of the entry
 * D_5ad7938 (FUN_013439c0, called and not inlined); the product is kept
 * and not read (the base's frame holds it between the two operands). */
// The fourth float passes through unchanged and is read first (`const float w`): the row
// FUN_013e3840's form (leaf_013e3840.cpp), this function its twin over another class.
// Its three siblings 0x147e630, 0x147e720,
// 0x147e810 (slot 2 of the vtables at 0x16d6fc8, 0x16d6f18, 0x16d6e68) have the same body over
// the index pairs at 0x5ad7948, 0x5ad795c, 0x5ad7970 (0x14 bytes apart).
void Object016d7078::slot2()
{
    Object016d6b08::slot2();
    const FadeTargetEntry013d2490 *entries = owner->target->entries;
    const Vec4 &to = entries[D_5ad7938].unknown20;
    const Vec4 &from = entries[D_5ad7934].unknown20;
    Float4A rotation;
    _mm_store_ps(&rotation.x, to);
    Float4A turn;
    const float w = lane(from, 3);
    const Float4A inverse(-lane(from, 0), -lane(from, 1), -lane(from, 2), w);
    FUN_013439c0(&turn, &inverse, &rotation);
}

/* derived names: the class whose vtable is at 0x16d6fc8 (config/vtables.derived.base.txt,
 * stored by FUN_0122be10), derived from Object016d6b08: slot 2 is its own (FUN_0147e630),
 * slot 4 FUN_0147e6f0; slot 2 is the key function, so this file emits the vtable. */
class Object016d6fc8 : public Object016d6b08 /* derived name */
{
  public:
    virtual void slot2(); /* derived name */
};

/* derived name: Object016d7078::slot2 over the entries D_5ad7948 and D_5ad794c */
void Object016d6fc8::slot2()
{
    Object016d6b08::slot2();
    const FadeTargetEntry013d2490 *entries = owner->target->entries;
    const Vec4 &to = entries[D_5ad794c].unknown20;
    const Vec4 &from = entries[D_5ad7948].unknown20;
    Float4A rotation;
    _mm_store_ps(&rotation.x, to);
    Float4A turn;
    const float w = lane(from, 3);
    const Float4A inverse(-lane(from, 0), -lane(from, 1), -lane(from, 2), w);
    FUN_013439c0(&turn, &inverse, &rotation);
}

/* derived names: the class whose vtable is at 0x16d6f18 (config/vtables.derived.base.txt,
 * stored by FUN_0122be10), derived from Object016d6b08: slot 2 is its own (FUN_0147e720),
 * slot 4 FUN_0147e7e0; slot 2 is the key function, so this file emits the vtable. */
class Object016d6f18 : public Object016d6b08 /* derived name */
{
  public:
    virtual void slot2(); /* derived name */
};

/* derived name: Object016d7078::slot2 over the entries D_5ad795c and D_5ad7960 */
void Object016d6f18::slot2()
{
    Object016d6b08::slot2();
    const FadeTargetEntry013d2490 *entries = owner->target->entries;
    const Vec4 &to = entries[D_5ad7960].unknown20;
    const Vec4 &from = entries[D_5ad795c].unknown20;
    Float4A rotation;
    _mm_store_ps(&rotation.x, to);
    Float4A turn;
    const float w = lane(from, 3);
    const Float4A inverse(-lane(from, 0), -lane(from, 1), -lane(from, 2), w);
    FUN_013439c0(&turn, &inverse, &rotation);
}

/* derived names: the class whose vtable is at 0x16d6e68 (config/vtables.derived.base.txt,
 * stored by FUN_0122be10), derived from Object016d6b08: slot 2 is its own (FUN_0147e810),
 * slot 4 FUN_0147e8d0; slot 2 is the key function, so this file emits the vtable. */
class Object016d6e68 : public Object016d6b08 /* derived name */
{
  public:
    virtual void slot2(); /* derived name */
};

/* derived name: Object016d7078::slot2 over the entries D_5ad7970 and D_5ad7974 */
void Object016d6e68::slot2()
{
    Object016d6b08::slot2();
    const FadeTargetEntry013d2490 *entries = owner->target->entries;
    const Vec4 &to = entries[D_5ad7974].unknown20;
    const Vec4 &from = entries[D_5ad7970].unknown20;
    Float4A rotation;
    _mm_store_ps(&rotation.x, to);
    Float4A turn;
    const float w = lane(from, 3);
    const Float4A inverse(-lane(from, 0), -lane(from, 1), -lane(from, 2), w);
    FUN_013439c0(&turn, &inverse, &rotation);
}
