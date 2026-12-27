/* src/include/tlg_game_contactnearest0020c570.h: the nearest place on a contact's segment (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_CONTACTNEAREST0020C570_H
#define TLG_GAME_CONTACTNEAREST0020C570_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_array01368c90.h"
#include "tlg_game_block.h"
#include "tlg_game_curve00517a50.h"
#include "tlg_game_object016a7790.h"
#include "tlg_game_record0020c3c0.h"
#include "tlg_game_record01344560.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"

/* derived name: the record of a triangle among the contacts, negative where none is of it. It
 * stands in line at 0x208fe1 to 0x20901e (FUN_00208ba0, leaf_00208ba0.cpp) and again, on other
 * registers, at 0x209d23 to 0x209d62 (nearestToContact(), func_00a682a0.cpp): the count tested,
 * an index counted unsigned and sign-extended anew each turn, as at() takes it (0x209000,
 * 0x209d40), the record's +0xb4 compared, an unsigned compare with the count,
 * and the index's sign tested behind the hit; it has no address of its own. Inferred to be a
 * function: the sign test behind a hit is what an index handed back as an int leaves; the second
 * site is its warrant, and its two sites stand in two units, so it is the header's */
static inline int contactOfTriangle(const Array01343a80<Record01344560> &contacts,
                                    int triangle) /* derived name */
{
    for (u32 i = 0; i < contacts.size(); ++i)
        if (contacts.at(i).unknownb4 == triangle)
            return i;
    return -1;
}

/* derived name: what the job of one record of a section's contacts (FUN_00208ba0,
 * leaf_00208ba0.cpp) does behind its arrays, from 0x209abf on. Defined in func_00a682a0.cpp, whose
 * copies of the vector constants its body reads (0x209b05, 0x209b0d, 0x209b25); the link inlined
 * it in FUN_00208ba0, its one caller, and the base holds no copy (config/inlined.base.txt). That
 * it is a function is INFERRED from those places and from the values the base reads ahead of
 * FUN_00a68d00's call and keeps in the frame (0x209a09 to 0x209a41): arguments handed by value.
 * The task's +0x68 is handed over as the pointer: it is tested and read behind them (0x209a4a to
 * 0x209ab9) */
void nearestToContact(Array01343a80<Record01344560> *contacts, const Array01343a80<u32> *found,
                      const Record0020c3c0 *contact, Owner05943280 *heap, const void *unknown0,
                      Array01343a80<Record01344560> &records, Array01343a80<int> *words,
                      Array01343a80<Record013398d0> *results, int unknown48,
                      const Array01343a80<Record00220c10> *triangles, int groundMask,
                      float unknown44, int triangle, const Float4A &direction, const void *extra8,
                      const void *extra18, const void *extra20, const void *extra48,
                      const Extra016a7790 *extra); /* derived name */

/* derived names: the contact met beside a place, as FUN_00a6f1b0 fills it for FUN_00a698e0: the index
 * is made -1 ahead of the call (0xa6a35e) and asked behind it (0xa6a3f4); the others are read only
 * where it is not negative */
struct Found00a6f1b0 { /* derived name */ /* field names derived */
    int index;                            /* +0x0 */
    /* +0x4: where the asked one ends, along it (0xa715b1, 0xa7171b); +0x8: the place along that
     * contact (0xa6a662). Filled with the points below by one walk of two: the first of each, then the
     * second of each (0xa70d38, 0xa70d49, 0xa70d53, then 0xa70d60, 0xa70d69, 0xa70d73) */
    float ratios[2];
    /* on the asked one and on that contact, in the contact's frame (+0x10: 0xa715d0; +0x20: 0xa6a474)
     * and in the world (+0x30: 0xa715b5; +0x40: 0xa6a41a): each copied as one 16-byte move (0xa70d41
     * to 0xa70d73). No field stands at +0xc: that copy leaves it out */
    Vector013685a0 ownPlaces[2];
    Vector013685a0 places[2];
    int side;     /* +0x50: which of its two ends the way goes to (0xa6a408 to 0xa6a464) */
    float length; /* +0x54: from the place to that end (0xa6a446, 0xa6a578) */
    int joined;   /* +0x58: whether an end of one is an end of the other (0xa70d87) */
};

/* leaf_00a6f1b0.cpp. Its calls in FUN_00a698e0 (0xa6a3ef) and FUN_00a710f0 (0xa71581), sixteen
 * arguments: the answer (rdi), the contact's index and its side (esi, edx), the count (ecx), the grid
 * (r8), the contacts to leave out (r9: ints compared, 0xa6f5bf to 0xa6f5ee), the place along (xmm0);
 * on the stack the turns kept, lists of ints (0xa6f601 to 0xa6f6b8), a direction, the triangles, the
 * contacts, the contact, the mask, whether contacts of one +0xb8 are passed over (0xa6f9c6 to
 * 0xa6f9e4), a word tested alone (0xa701b4) and the heap. The float stands between the side and the
 * count: the entry puts r9, the count, xmm0 and the side away in that order (0xa6f1d2 to 0xa6f1ee).
 * Inferred: which pointer is to a constant */
void FUN_00a6f1b0(Found00a6f1b0 *found, int index, int side, float along, u32 number, void *answer,
                  const Array01343a80<int> *leftOut, const Array01343a80<Array01343a80<int>> *turns,
                  const Float4A &direction, const Array01343a80<Record00220c10> *triangles,
                  const Array01343a80<Record01344560> *path, const Record0020c3c0 *contact,
                  int groundMask, int unknown13, const void *unknown14,
                  const Owner05943280 *heap); /* derived name */

int FUN_00a710d0(const void *a, const void *b); /* derived name: leaf_00a710d0.cpp */

/* func_00a682a0.cpp. Where no place was met: the ratios of every record near that the segment misses,
 * printed (0xa697bc to 0xa69834 in FUN_00a69120, in line there). That it is a function of another file
 * than FUN_00a69120, taken in line at the link, is INFERRED, no second site known. Its witness is the
 * flag's form there (0xa69647, 0xa696b8, 0xa697ae, 0xa697bc, 0xa697c0), which comes only where this
 * body was a call to the unit. Measured without it and refuted: a local flag given constants, an inline
 * function that answers it, the two arrays declared ahead, FUN_0046a360's form of the question */
void reportMisses00a69120(const void *log, bool isNoneMet, const Array01343a80<int> &near,
                          const Array01343a80<Record01344560> *contacts, const Float4A &first,
                          const Float4A &second); /* derived name */

/* leaf_00a710f0.cpp. Its calls in FUN_00a72830 (0xa73422) and FUN_00a698e0 (0xa6a95b),
 * twenty-four arguments. In registers: the records and the ints by their addresses (rdi, rsi), those
 * of a length and of an int that is 0 (rdx, rcx: 0xa733ce, 0xa733f2; read behind the call as an int,
 * 0xa6a960, and kept as one, 0xa6ace2: whether the way closed), the count (r8d), the grid (r9) and
 * the place along (xmm0). On the stack: 0 or a word (8 bytes, 0xa6a93b), the index add() handed back
 * (0xa733e7, 0xa6a937), the index of the record hit (0xa733e2, 0xa6a932), which of its ends is behind
 * (0xa6a92e), the addresses of two colours and of a direction (0xa73305 to 0xa73353), the triangles,
 * the records searched, the contact, the mask, a level, a flag, an int, a word, two ints and the
 * heap. The 8-byte word is an array of indices to leave out (0xa713f1 to 0xa71400). Inferred: where
 * the float stands among the others and which pointer is to a constant */
void FUN_00a710f0(Array01343a80<Record01344560> *records, Array01343a80<int> *indices,
                  float *length, int *closed, u32 number, void *answer, float along,
                  const Array01343a80<int> *unknown7, int added, int index, int side,
                  const Value0134a530 &colour, const Value0134a530 &endColour,
                  const Float4A &direction, const Array01343a80<Record00220c10> *triangles,
                  const Array01343a80<Record01344560> *path, const Record0020c3c0 *contact,
                  int groundMask, int unknown18, int unknown19, int unknown20,
                  const void *unknown21, int unknown22, int unknown23,
                  const Owner05943280 *heap); /* derived name */

/* leaf_00a68d00.cpp. Its first call in nearestToContact() (0x209af6): a count in edi (made unsigned from a
 * float, 0x209aeb, 0x209af0), the contacts' array by its address in rsi (0x209ad8), the contact's
 * copy by its address in rdx (0x209ad0, 0x209ae0) and the worker's heap in rcx (0x209ac8). It
 * hands back a pointer: rax is stored as 8 bytes at 0x209b15 and read at 0x209f1c, 0x20a0bf and
 * 0x20c088. It is of a square grid of cells, as many a side as the count: the second answer goes to
 * FUN_00a6de40 with the count and the heap (0x20b504 to 0x20b517), which empties one */
Cell0021f190 **FUN_00a68d00(u32 number, const Array01343a80<Record01344560> *contacts,
                            const Record0020c3c0 *contact, Owner05943280 *heap); /* derived name */

void FUN_00a6de40(Cell0021f190 **cells, u32 size,
                  const Owner05943280 *heap); /* derived name: leaf_00a6de40.cpp */

/* FUN_00a69120 asks both for the records near a segment and for where it meets each (0xa69264,
 * 0xa69360). The first is leaf_00a70ec0.cpp's. The second is not written: its answer is tested as an
 * int (0xa69365, 0xa6980a), two places are written by the first address and two floats by the second
 * (0xa6936d, 0xa69390, 0xa69812), and the four points are read. Inferred: that they are constants */
void FUN_00a70ec0(Array01343a80<int> *indices, int size, Array05943280<u32> *const *cells,
                  float left, float top, float right, float bottom); /* derived name */
int FUN_00a68460(Float4A *places, float *ratios, const Float4A &first, const Float4A &second,
                 const Vector013685a0 &start, const Vector013685a0 &end); /* derived name */

/* leaf_00a69120.cpp. Its call in nearestToContact() (0x209f8d), sixteen arguments: the addresses of an
 * index, a distance and a place that it fills (rdi, rsi, rdx: [rsp+0x4ac], [rsp+0x4a8],
 * [rsp+0x490]), of two ends and a direction (rcx, r8, r9: [rsp+0x4c0], [rsp+0x4b0],
 * [rsp+0x480]), then on the stack 1 (4 bytes), the count, FUN_00a68d00's answer, 0 (8 bytes), the
 * task's triangles, the contacts, the contact's copy, the task's +0x40 (4 bytes), the first word
 * of the task's +0x68 and the heap. The 0 is an array of the indices to leave out (0xa69309 to
 * 0xa6932f). Inferred: which pointer is to a constant */
void FUN_00a69120(int *index, float *distance, Float4A *place, const Float4A &first,
                  const Float4A &second, const Float4A &direction, int unknown6, u32 number,
                  void *unknown8, const Array01343a80<int> *unknown9,
                  const Array01343a80<Record00220c10> *triangles,
                  Array01343a80<Record01344560> *contacts, const Record0020c3c0 *contact,
                  int groundMask, const void *unknown14,
                  const Owner05943280 *heap); /* derived name */

/* func_00a682a0.cpp. Its first call in nearestToContact() (0x20a11d), twenty-three arguments. In registers:
 * the addresses of the job's three arrays (rdi, rsi, rdx: [rsp+0x258], [rsp+0x240], [rsp+0x228]:
 * the records, the words and the results, by their first writers at 0x2097da, 0x209898 and
 * 0x209949), the count (ecx, 0x20a112), FUN_00a68d00's answer (r8, 0x20a0bf) and 0 (r9d,
 * 0x20a0de); the distance or the place along (xmm0) and the level direction's first and third
 * lanes (xmm1, xmm2: 0x20a09d, 0x20a0a1). On the stack: the index (4 bytes, 0x20a0fb), the
 * place's address (0x20a0f6), the task's triangles (0x20a0f1), the contacts (0x20a0e1), the
 * contact's copy (0x20a0d9), the task's +0x40 (4 bytes, 0x20a0ba), whether the task's +0x44 is
 * not above zero (0x20a091, 0x20a0ce, 0x20a0e6, 0x20a0fe), the task's +0x48 (4 bytes, 0x20a0b6),
 * 0 (4 bytes, 0x20a115), the first word of the task's +0x68 (0x20a0b1), three words of it or -1
 * (4 bytes each: 0x20a0a5, 0x20a078, 0x20a06d) and the heap (0x20a068). Inferred: where the three
 * floats stand among the others (the registers do not say), which pointer is to a constant, what
 * the two zeros are and that nothing is handed back (rax is not read behind it, 0x20a122 to
 * 0x20a15b). The flag is an int: its 4 bytes are compared (0xa6a695, 0xa6a966) */
void FUN_00a698e0(Array01343a80<Record01344560> *records, Array01343a80<int> *words,
                  Array01343a80<Record013398d0> *results, u32 number, void *unknown4,
                  const Array01343a80<int> *unknown5, int index, float distance, Float4A *place,
                  float levelX, float levelZ, const Array01343a80<Record00220c10> *triangles,
                  Array01343a80<Record01344560> *contacts, const Record0020c3c0 *contact,
                  int groundMask, int unknown15, int unknown48, int unknown17,
                  const void *unknown18, int unknown50, int unknown54, int unknown60,
                  const Owner05943280 *heap); /* derived name */

/* leaf_00a6ad30.cpp. Its first call in nearestToContact() (0x20a5bf), twenty-nine arguments; it calls
 * itself at two places (0xa6beaa, 0xa6c838). In registers: the addresses of six arrays the caller makes empty: rdi [rsp+0x400],
 * rsi [rsp+0x3a0], rdx [rsp+0x3e0], rcx [rsp+0x380], r8 [rsp+0x3c0], r9 [rsp+0x360]; the
 * distance (xmm0, 0x20a4c7) and the task's +0x44 (xmm1, 0x20a4d0). On the stack: the address of a
 * seventh empty array ([rsp+0x340], 0x20a5ab), of a count that starts at 0 (0x20a4a7, 0x20a5a6:
 * the callee adds one to it, 0xa6b076), of the job's three arrays (0x20a591, 0x20a58c, 0x20a577),
 * the count (4 bytes, 0x20a572), FUN_00a68d00's answer (0x20a56d), the results' count as it was
 * ahead of FUN_00a698e0's call (4 bytes, 0x20a559), the place's address (0x20a554), the
 * triangles (0x20a547), the contacts (0x20a53a), the contact's copy (0x20a535), the mask
 * (4 bytes, 0x20a531), the fourth, fifth and sixth 8-byte words of the task's +0x68 (0x20a525,
 * 0x20a509, 0x20a504), four 4-byte words of it or -1, -1, -1 and 0 (0x20a4fd, 0x20a4e7,
 * 0x20a4e0, 0x20a4d9) and the heap (0x20a48f). The arrays' elements, from the callee's own
 * bytes: 0xc0-byte records where it makes room in the first, the third and the fifth (0xa6b253
 * and 0xa6b265; 0xa6b316; 0xa6b4f5 and 0xa6b507, each record put in by FUN_01344560, 0xa6b566);
 * ints where the second and the seventh take another array's ints (FUN_0136ae70, 0xa6b2f0 and
 * 0xa6b628) and 4-byte words in the fourth (0xa6b3b3). Inferred: that the 0xc0-byte records are
 * this record, that the fourth and the sixth hold ints (the caller compares them signed, 0x20a60d
 * to 0x20a613; the sixth takes one 4-byte word at a time, 0xa6b57b), where the two floats stand
 * among the others, which pointer is to a constant, that the two counts are unsigned and that
 * nothing is handed back (its body is not read past those places) */
void FUN_00a6ad30(Array01343a80<Record01344560> *unknown0, Array01343a80<int> *unknown1,
                  Array01343a80<Record01344560> *unknown2, Array01343a80<int> *unknown3,
                  Array01343a80<Record01344560> *unknown4, Array01343a80<int> *unknown5,
                  float distance, float unknown44, Array01343a80<int> *unknown8, int *count,
                  Array01343a80<Record01344560> *records, Array01343a80<int> *words,
                  Array01343a80<Record013398d0> *results, u32 number, void *answer,
                  u32 resultsBefore, Float4A *place, const Array01343a80<Record00220c10> *triangles,
                  Array01343a80<Record01344560> *contacts, const Record0020c3c0 *contact,
                  int groundMask, const void *extra18, const void *extra20, const void *extra48,
                  int unknown50, int unknown54, int unknown60, int unknown64,
                  Owner05943280 *heap); /* derived name */

/* leaf_00a6ce30.cpp. Its call in nearestToContact() (0x20ac0b), eight arguments. In registers: the
 * address of an array the caller makes empty (rdi, [rsp+0x2d0]:
 * the callee sets its count to 0, 0xa6ce68, and extends it by FUN_00a734c0, 0xa6cf7a, so its
 * elements are that function's), of an int that starts at 0 (rsi, [rsp+0x438]: the callee stores
 * 1 there, 0xa6cec0), of an int that starts at -1 (rdx, [rsp+0x43c]: kept at 0xa6ce4c), and of
 * three arrays filled by FUN_00a698e0 (rcx, r8, r9: [rsp+0x320], 0x308, 0x2f0; the callee reads
 * 4-byte words of the second, 0xa6cf42, and 0x1c-byte records of the third, 0xa6cf0e). On the
 * stack: 0 (4 bytes, 0x20ac04: the callee takes it from the third array's count, 0xa6ceb1) and
 * the heap (0x20abcf). The number is a count of results to leave out (0xa6ceb1). Inferred: that it
 * is unsigned, and that nothing is handed back */
void FUN_00a6ce30(Array01343a80<Record01344560> *joined, int *whole, int *last,
                  Array01343a80<Record01344560> *records, Array01343a80<int> *words,
                  Array01343a80<Record013398d0> *results, u32 resultsBefore,
                  const Owner05943280 *heap); /* derived name */

void FUN_00a72830(Array01343a80<Record01344560> &records, Array01343a80<int> *indices,
                  Array01343a80<Record01344560> &path, Array01343a80<int> *pathIndices,
                  const int *whole, float *offset, float distance, Float4A *point, int *index,
                  const Array01343a80<Record01344560> *joined, int limit, u32 number,
                  const Array01343a80<Record00220c10> *triangles, const Record0020c3c0 *contact,
                  int groundMask, int unknown50, const void *unknown58, const void *unknown60,
                  const void *unknown68, const void *unknown70, const void *unknown78,
                  const void *unknown80, int unknown88, int unknown90,
                  Owner05943280 *heap); /* derived name: func_00a682a0.cpp */

/* derived name: how far two points are from each other (0x20cb35 to 0x20cc25 twice side by side,
 * 0x20cce1 to 0x20cd32, 0x20d0b6 to 0x20d11c), by the class's own difference, which takes its right
 * side by value (tlg_game_curve00517a50.h): the far end's lanes are read x, y, z ahead of the
 * differences (0x20cb77, 0x20cb86, 0x20cb8d). That it is a function is inferred */
static inline float distanceBetween(const Float4A &a, const Float4A &b)
{
    const Float4A way = a - b;
    return sqrtf(way.x * way.x + way.y * way.y + way.z * way.z);
}

/* derived name: a point through a matrix, its fourth row added, w 1 (0x20b06f to 0x20b19b and
 * 0x20b1a6 to 0x20b286, both in nearestToContact()). That it is a function is inferred from the two
 * sites */
static inline Float4A pointBy(const Matrix01343ce0 &matrix, const Float4A &v) /* derived name */
{
    return Float4A(
        v.x * matrix.rows[0].x + v.y * matrix.rows[1].x + v.z * matrix.rows[2].x + matrix.rows[3].x,
        v.x * matrix.rows[0].y + v.y * matrix.rows[1].y + v.z * matrix.rows[2].y + matrix.rows[3].y,
        v.x * matrix.rows[0].z + v.y * matrix.rows[1].z + v.z * matrix.rows[2].z + matrix.rows[3].z,
        1.0f);
}

/* derived name: a record's box made that of its second segment's two ends: made apart, then put in
 * the record, each lane stored once (0x20b2f1 to 0x20b37d; 0xa72b87 to 0xa72c40 and 0xa731c2 to
 * 0xa73259 in FUN_00a72830). That it is a function is inferred from the three sites */
static inline void boxSecondSegment(Record01344560 &record) /* derived name */
{
    Box00a67e40 box;
    box.minimum = Float4A(1e9f, 1e9f, 1e9f, 1.0f);
    box.maximum = Float4A(-1e9f, -1e9f, -1e9f, 1.0f);
    box.add(record.ownEnds[0].x, record.ownEnds[0].y, record.ownEnds[0].z);
    box.add(record.ownEnds[1].x, record.ownEnds[1].y, record.ownEnds[1].z);
    record.unknown90 = box.minimum;
    record.unknowna0 = box.maximum;
}

/* derived name: the place on a contact's segment that is nearest to a position, and how far it is
 * (0x20caf7 to 0x20cd32: in line in FUN_0020c570 and at no other place of the base, so it has no
 * address of its own). That it is a function, and one defined in a header, is INFERRED: the tests
 * behind it stand in the order that a distance read from memory gives (0x20cfd4, 0x20cfdc,
 * 0x20d02e: the fold of SimplifyCFG.cpp:2057 to :2170 is refused at :2113), so the unit kept it a
 * call and its two results in memory, and the link took the one call in line (InlineCost.cpp:1114
 * to :1117), which it does for a definition of inline linkage and not for a function of another
 * unit (its sibling over the record's second segment, FUN_00a6cc50, stands out of line with one
 * call, 0xa73490, and gives its results through pointers: 0xa6ce07 to 0xa6ce1b). Its two inputs
 * and two results are the values the base holds at 0x20caf7 and reads behind 0x20cd32 */
inline void nearestOnContact(const Record01344560 &contact, const Float4A &position, Float4A &place,
                             float &distance) /* derived name */
{
    /* the direction by value: its lanes are made ahead of the differences and of `along`, so each
     * product has the later-made value first: the difference (0x20cb41, 0x20cb46, 0x20cb4f) and
     * `along` (0x20ccb0, 0x20ccb5, 0x20ccba); inferred from the products' operand order */
    const Float4A direction = contact.unknown30;
    /* the position from the start, by the difference that takes its right side by value
     * (tlg_game_curve00517a50.h; leaf_00517a50.cpp:23, FUN_01405660): the start's lane is read
     * ahead of the position's (0x20caf7, 0x20cafd; 0x20cb04, 0x20cb0b; 0x20cb20, 0x20cb27), the
     * three differences stand together (0x20cb35 to 0x20cb3d) and the first distance takes them
     * again (0x20cbcc, 0x20cbd2, 0x20cbe4) */
    const Float4A offset = position - contact.ends[0];
    const float along = offset.x * direction.x + offset.y * direction.y + offset.z * direction.z;
    if (along < 0.0f || along > contact.unknownb0) {
        /* beyond an end: the nearer one, moved a little inwards (0x20cc2f, 0x20cc70) */
        const float first = distanceBetween(position, contact.ends[0]);
        const float second = distanceBetween(position, contact.ends[1]);
        if (first > second) {
            /* the end's point whole, its w's address ahead of the products (0x20cc3f), then the three
             * members moved (0x20cc48 to 0x20cc68); the same at the start (0x20cc78 to 0x20cc9d) */
            place = contact.ends[1];
            place.x -= direction.x * 0.00001f;
            place.y -= direction.y * 0.00001f;
            place.z -= direction.z * 0.00001f;
            distance = second;
        } else {
            place = contact.ends[0];
            place.x += direction.x * 0.00001f;
            place.y += direction.y * 0.00001f;
            place.z += direction.z * 0.00001f;
            distance = first;
        }
    } else {
        place = Float4A(contact.ends[0].x + direction.x * along,
                        contact.ends[0].y + direction.y * along,
                        contact.ends[0].z + direction.z * along, contact.ends[0].w);
        distance = distanceBetween(position, place);
    }
}

#endif
