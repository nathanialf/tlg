/* src/include/tlg_game_object016b9b20.h: the class whose vtable is at 0x16b9b20 (game region;
 * docs/TARGETS.md). data is the registration's; the others are derived. */
#ifndef TLG_GAME_OBJECT016B9B20_H
#define TLG_GAME_OBJECT016B9B20_H

#include "tlg_types.h"
#include "tlg_hk_reflect.h"
#include "tlg_game_filedata00d44b30.h"
#include "tlg_game_object016b9108.h"

struct Header00cf6380 { /* derived name */
    u32 offset0;        /* +0x0 */
    int count4;         /* +0x4 */
    u32 offset8;        /* +0x8 */
    int countc;         /* +0xc */
    u32 offset10;       /* +0x10 */
    int count14;        /* +0x14 */
    u32 offset18;       /* +0x18 */
    int count1c;        /* +0x1c */
};

/* derived names: a triangle of a resource's mesh, 20 bytes: three 16-bit
 * vertex indices (FUN_00eb28a0 reads them, last corner first); the rest is
 * not traced here */
struct Triangle00eb28a0 { /* derived name */
    u16 a;
    u16 b;
    u16 c;
    u16 unknown6;    /* 0xffff from FUN_00cfcfe0 */
    int unknown8;    /* 0 */
    int unknownc;    /* 2 */
    unsigned filter; /* +0x10: derived name, 0xc7001b or 0x5b */
};

/* derived names: a 64-byte entry of the third table of a resource's view:
 * its id at +0x20 (FUN_00cfe210 looks for it), the first of its vertices and
 * of its triangles in the view's first two tables (+0x24, +0x2c) with their
 * counts (+0x28, +0x30), as FUN_00e9a5f0 hands them on; the rest is not
 * traced */
struct Entry00cfe210 { /* derived name */
    float boxMin[4];   /* +0x0: the last 0 (0xcfdca1) */
    float boxMax[4];   /* +0x10 */
    int id;            /* +0x20 */
    u32 firstVertex;   /* +0x24 */
    int vertexCount;   /* +0x28 */
    u32 firstTriangle; /* +0x2c */
    int triangleCount; /* +0x30 */
    int unknown34;     /* 2 from FUN_00cfcfe0 */
    unsigned filter;   /* +0x38: derived name, as a triangle's */
    u8 unknown3c[0x4];
};

/* derived name: the three pointers and their counts, built from a header:
 * the vertices (three floats each), the triangles and the entries */
struct View00cf6380 {
    View00cf6380() : pointer0(0), pointer8(0), pointer10(0), count18(0), count1c(0), count20(0) {}

    explicit View00cf6380(const Header00cf6380 *header)
        : pointer0(reinterpret_cast<const float (*)[3]>(reinterpret_cast<u64>(header) +
                                                        header->offset0)),
          pointer8(reinterpret_cast<const Triangle00eb28a0 *>(reinterpret_cast<u64>(header) +
                                                              header->offset8)),
          pointer10(reinterpret_cast<const Entry00cfe210 *>(reinterpret_cast<u64>(header) +
                                                            header->offset10)),
          count18(header->count4), count1c(header->countc), count20(header->count14)
    {
    }

    const float (*pointer0)[3];       /* +0x0 */
    const Triangle00eb28a0 *pointer8; /* +0x8 */
    const Entry00cfe210 *pointer10;   /* +0x10 */
    int count18;                      /* +0x18 */
    int count1c;                      /* +0x1c */
    int count20;                      /* +0x20 */
};

/* derived names: what a resource's data gave when it was loaded (slot 5 of
 * the class at 0x16be490, FUN_00e9a5f0) and is let go by slot 6
 * (FUN_00e9a860): one object for each of the view's entries */
struct List00e9a860 { /* derived name */
    u32 count;
    hkReferencedObject **objects; /* +0x8 */
};

/* derived names: the class whose vtable is at 0x16b9b20
 * (config/vtables.derived.base.txt, stored by FUN_00cf5c50): a counted
 * object over a block of data. Registered "PhysicsMeshBuffer" (0x98 bytes,
 * regs FUN_00cf5df0 0xcf61d6): its file's data at +0x28. Its complete destructor (0xcf6440) and
 * deleting one (0xcf6670) undo the set-up as FUN_00cf65a0 does, inlined,
 * before the buffer's own destructor (its reset again, the block now null:
 * the stores only) and the base's */
class Object016b9b20 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00cf5c50: the vptr, the data emptied, then
     * the rest zero (0xcf5d93 to 0xcf5db7) */
    Object016b9b20(const Name &name)
        : Object016b9108(name), loaded58(0), pointer88(0), count90(0), setUp(false)
    {
    }

    virtual ~Object016b9b20();

    const Header00cf6380 *header() const
    {
        return static_cast<const Header00cf6380 *>(data.block);
    }

    u8 unknown24[0x4];      /* not traced */
    FileData00d44b30 data;  /* +0x28: registered; the block is the header */
    List00e9a860 *loaded58; /* +0x58: what slot 5 of the class at 0x16be490 loaded */
    View00cf6380 view;      /* +0x60 */
    const u8 *pointer88;    /* +0x88 */
    int count90;            /* +0x90 */
    bool setUp;             /* +0x94 */
};

extern Type00503fb0 *D_5946c30;

#endif
