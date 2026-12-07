/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_libc.h"
#include "tlg_simd.h"

/* the references' emptying is compiled once, in its own unit (leaf_0134f620.cpp;
 * `call 0x138c8d0` at 0x8bed2a) */
extern template void Array05943280<Ref00503fb0<Object016b9108>>::clear(unsigned);

/* derived name: the list a record's path names read in (not traced;
 * leaf_008e08e0.cpp) */
void FUN_008d8ed0(const char *path, Object016b02e0::List *list);

/* derived name: an object the rigid-body record lists, as this function
 * reaches it: a row of four floats at +0x130 (`vmovaps xmmword ptr [r15 +
 * 0x130]`); the class is not traced */
struct Body008bec90 : public Object016b9108 { /* derived name */
    u8 padding24[0x10c];
    Vec4 row130; /* +0x130 */
};

/* derived name: every object the record "F:<name> | EXT_REC:RigidBodyExt"
 * of the object's name lists (FUN_008d8ed0) gets the row at +0x130 set to
 * the value; the object is passed by value (each caller copies its
 * reference and passes the copy's address, FUN_008b7080 at 0x8bb138). An
 * object of the list is written to without a test for none (the null arm
 * stores at 0x130, 0x8bede5). The row is a vector register's type: the
 * count is read again after its store (`cmp dword ptr [r15 + 8]` at
 * 0x8bed85), which a store of floats would not make it do; the count is
 * read as an int at each pass (`movsxd rax, dword ptr [rbp - 0x248]; inc
 * rbx; cmp rbx, rax; jl`). */
// NONMATCHING: 711 bytes for 679 in a probe with func_00c14bc0.cpp and leaf_0139e0d0.cpp
// (p8bec90.sh, round 1324C): all but the loop's first arm is the base's; the base reads the count
// again after the row's store (0x8bed85) where this build forwards the read made after the raise
// across the store (the two offsets of one pointer, no alias) and threads the released arm apart.
// Lead: a store the unit's passes cannot see through (a setter the link inlines)
void FUN_008bec90(Ref00503fb0<Object016b9108> object, const Vec4 &value)
{
    Object016b02e0::List list;
    char path[0x200];
    sprintf(path, "F:%s | EXT_REC:RigidBodyExt", object.get()->name.string());
    list.clear(0);
    FUN_008d8ed0(path, &list);
    for (int i = 0; i < static_cast<int>(list.size()); ++i) {
        Ref00503fb0<Object016b9108> entry = list.at(i);
        static_cast<Body008bec90 *>(entry.get())->row130 = value;
    }
}
