/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_libc.h"
#include "tlg_sce_object001af9d0.h"
#include "tlg_types.h"

/* derived name: points `table` at the cursor and moves the cursor past it, when the table is not empty */
template <typename T> static inline void takeTable(T *&table, const u8 *&cursor, u32 size)
{
    if (size) {
        table = reinterpret_cast<T *>(const_cast<u8 *>(cursor));
        cursor += size;
    }
}

/* derived name: lays the program over a shader binary of `size` bytes (its
 * 0x24-byte header, the code, the 0x1c-byte footer, then the tables the
 * footer counts): 0, or -1 after a report when the binary is null, empty, or
 * not the size its contents add up to */
// NONMATCHING: FUN_001af770: one instruction long (126 against 125) and registers from the footer on: the
// bounds check's `code + codeSize + sizeof(Footer)` and the cursor past the footer are one value here (CSE), so the
// footer and the cursor live apart and one count spills; the base recomputes the footer (`lea rdx, [rsi + rcx + 0x24]`)
// and steps it past itself (`add rdx, 0x1c`). Measured: the check as `bytes + required > bytes + size` folds to an
// integer compare, as `code + (codeSize + sizeof(Footer))` the footer folds into every load's address.
int FUN_001af770(Object001af9d0 *self, const void *binary, u32 size) /* derived name */
{
    if (!binary) {
        printf("Error: shaderBinary is NULL.\n");
        return -1;
    }
    if (!size) {
        printf("Error: shaderBinarySize is 0.\n");
        return -1;
    }
    const u8 *bytes = static_cast<const u8 *>(binary);
    self->binary = binary;
    self->header = bytes;
    self->code = bytes + 0x24;
    u32 codeSize = *reinterpret_cast<const u32 *>(bytes + 0x10); /* Header::m_codeSize */
    const u8 *end = bytes + size;
    if (self->code + codeSize + sizeof(Footer001af770) > end) {
        printf("Error: shaderBinarySize %u is not sufficient to hold sizeof(Header) (%u) + "
               "Header::m_codeSize (%u) + sizeof(Footer) (%u) = %u\n",
               size, 0x24u, codeSize, static_cast<u32>(sizeof(Footer001af770)),
               static_cast<u32>(codeSize + 0x24 + sizeof(Footer001af770)));
        return -1;
    }
    const Footer001af770 *footer = reinterpret_cast<const Footer001af770 *>(self->code + codeSize);
    self->unknown18 = footer->count0;
    self->unknown1c = footer->count4;
    self->unknown20 = footer->count8;
    self->unknown24 = footer->countc;
    self->unknown28 = footer->count10;
    self->unknown29 = footer->count11;
    self->unknown2a = footer->count12;
    self->unknown2b = footer->unknown13;
    self->unknown2c = footer->size14;
    self->unknown30 = footer->size18;
    u32 size38 = self->unknown18 * 24;
    u32 size40 = self->unknown1c * 32;
    u32 size48 = self->unknown20 * 36;
    u32 size50 = self->unknown24 * 16;
    u32 size58 = self->unknown28 * 16;
    u32 size60 = self->unknown29 * 16;
    u32 size68 = self->unknown2a * 16;
    const u8 *cursor = reinterpret_cast<const u8 *>(footer + 1);
    takeTable(self->unknown38, cursor, size38);
    takeTable(self->unknown40, cursor, size40);
    takeTable(self->unknown48, cursor, size48);
    takeTable(self->unknown50, cursor, size50);
    takeTable(self->unknown58, cursor, size58);
    takeTable(self->unknown60, cursor, size60);
    takeTable(self->unknown68, cursor, size68);
    takeTable(self->unknown70, cursor, self->unknown2c);
    takeTable(self->unknown78, cursor, self->unknown30);
    if (cursor - bytes != size) {
        printf("Error: shaderBinarySize %u is not equal to Program size %ld\n", size,
               cursor - bytes);
        return -1;
    }
    return 0;
}
