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

struct Object001af9d0 /* derived name */
{
    u8 unknown0[0x28];
    u8 unknown28; /* +0x28: the count */
    u8 unknown29[0x2f];
    Entry001af9d0 *unknown58; /* +0x58 */
};

/* derived name: the entry with that name and that byte at +0x2, or null */
Entry001af9d0 *FUN_001af930(const Object001af9d0 *self, const char *name, u8 index);
/* derived name: the first entry whose byte at +0x3 is the key, or null */
Entry001af9d0 *FUN_001af9d0(const Object001af9d0 *self, u8 key);

#endif
