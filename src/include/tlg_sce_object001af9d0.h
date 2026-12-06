/* src/include/tlg_sce_object001af9d0.h: the table FUN_001af930 and
 * FUN_001af9d0 search (Sony SDK objects at the head of the game region,
 * docs/TARGETS.md) and its entries. Every name here is derived; class and
 * methods unknown. */
#ifndef TLG_SCE_OBJECT001AF9D0_H
#define TLG_SCE_OBJECT001AF9D0_H

#include "tlg_types.h"

/* derived names: a 16-byte entry: the byte at +0x2 is compared with a
 * caller's index (FUN_0131e850), the byte at +0x3 is FUN_001af9d0's key, and
 * the word at +0xc is the distance from itself to the entry's name
 * (`mov eax, [rbx]; lea rdi, [rax + rbx]` at 0x1af980 and 0x131e945). The
 * other fields are not traced. */
struct Entry001af9d0 /* derived name */
{
    u8 unknown0[2];
    u8 unknown2; /* +0x2 */
    u8 unknown3; /* +0x3: the key */
    u8 unknown4[0x8];
    u32 nameOffset; /* +0xc */

    const char *name() const /* derived name */
    {
        return reinterpret_cast<const char *>(&nameOffset) + nameOffset;
    }
};

/* derived names: the shader binary's 0x1c-byte footer after its header
 * (0x24 bytes) and code (FUN_001af770): the tables' counts and sizes */
struct Footer001af770 /* derived name */
{
    u32 count0;   /* +0x0: 24-byte records */
    u32 count4;   /* +0x4: 32-byte records */
    u32 count8;   /* +0x8: 36-byte records */
    u32 countc;   /* +0xc: 16-byte records */
    u8 count10;   /* +0x10: 16-byte records */
    u8 count11;   /* +0x11: 16-byte records */
    u8 count12;   /* +0x12: 16-byte records */
    u8 unknown13; /* +0x13 */
    u32 size14;   /* +0x14: bytes */
    u32 size18;   /* +0x18: bytes */
};

/* derived names: the program FUN_001af770 lays over a shader binary in
 * memory: the binary, its header (whose word at +0x10 is the code's size),
 * the code, the footer's counts and the tables that follow the footer, each
 * set only when it is not empty */
struct Object001af9d0 /* derived name */
{
    const void *binary;       /* +0x0 */
    const u8 *header;         /* +0x8 */
    const u8 *code;           /* +0x10 */
    u32 unknown18;            /* +0x18 */
    u32 unknown1c;            /* +0x1c */
    u32 unknown20;            /* +0x20 */
    u32 unknown24;            /* +0x24 */
    u8 unknown28;             /* +0x28: the count of the entries at +0x58 */
    u8 unknown29;             /* +0x29 */
    u8 unknown2a;             /* +0x2a */
    u8 unknown2b;             /* +0x2b */
    u32 unknown2c;            /* +0x2c */
    u32 unknown30;            /* +0x30 */
    const u8 *unknown38;      /* +0x38 */
    const u8 *unknown40;      /* +0x40 */
    const u8 *unknown48;      /* +0x48 */
    const u8 *unknown50;      /* +0x50 */
    Entry001af9d0 *unknown58; /* +0x58 */
    const u8 *unknown60;      /* +0x60 */
    const u8 *unknown68;      /* +0x68 */
    const u8 *unknown70;      /* +0x70 */
    const u8 *unknown78;      /* +0x78 */
};

/* derived name: the entry with that name and that byte at +0x2, or null */
Entry001af9d0 *FUN_001af930(const Object001af9d0 *self, const char *name, u8 index);
/* derived name: lays the program over a shader binary of `size` bytes: 0, or -1 with a report */
int FUN_001af770(Object001af9d0 *self, const void *binary, u32 size);
/* derived name: the first entry whose byte at +0x3 is the key, or null */
Entry001af9d0 *FUN_001af9d0(const Object001af9d0 *self, u8 key);

#endif
