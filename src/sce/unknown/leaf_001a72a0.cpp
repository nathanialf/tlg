/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

#include "tlg_format_table.h"

/* derived names: stores the top five bits (27 to 31) of the format word the
 * format number selects in the table at 0x14d2e60 and returns 0; returns
 * 0x80d30000 without an output or for a number past 31. Called by
 * FUN_001a44e0, FUN_001a5cb0, FUN_001ac870 and FUN_012fd5c0. The table's
 * other readers, FUN_001a7060 to FUN_001a7120, make the same test and store
 * another bit range each. */
static const FormatWord001a72a0 D_14d2e60[32] = {
#include "gen/D_14d2e60.inc"
};

/* stores the 3 bits 22 to 24 of the format word */
int FUN_001a7060(u32 *out, u32 format) /* derived name */
{
    if (!out || format > 31) {
        return 0x80d30000;
    }
    *out = (D_14d2e60[format].bits >> 22) & 0x7;
    return 0;
}

/* stores the 4 bits 2 to 5 of the format word */
int FUN_001a7090(u32 *out, u32 format) /* derived name */
{
    if (!out || format > 31) {
        return 0x80d30000;
    }
    *out = (D_14d2e60[format].bits >> 2) & 0xf;
    return 0;
}

/* stores the 5 bits 6 to 10 of the format word */
int FUN_001a70c0(u32 *out, u32 format) /* derived name */
{
    if (!out || format > 31) {
        return 0x80d30000;
    }
    *out = (D_14d2e60[format].bits >> 6) & 0x1f;
    return 0;
}

/* stores the 3 bits 11 to 13 of the format word */
int FUN_001a70f0(u32 *out, u32 format) /* derived name */
{
    if (!out || format > 31) {
        return 0x80d30000;
    }
    *out = (D_14d2e60[format].bits >> 11) & 0x7;
    return 0;
}

/* stores the 2 bits 25 to 26 of the format word */
int FUN_001a7120(u32 *out, u32 format) /* derived name */
{
    if (!out || format > 31) {
        return 0x80d30000;
    }
    *out = (D_14d2e60[format].bits >> 25) & 0x3;
    return 0;
}

/* derived names: FUN_001a3c50 checks its three arguments (0x80d30000 for one
 * out of range or no output) and stores a number below 16; these four read
 * two-bit fields of the word that number selects in the table at 0x14d2ee0,
 * which no other function reads, and return FUN_001a3c50's status. */
static const FieldWord001a7180 D_14d2ee0[16] = {
#include "gen/D_14d2ee0.inc"
};

int FUN_001a3c50(u32 *out, u32 a, u32 b, u32 c); /* derived name */

/* stores bits 6 and 7 of the word */
int FUN_001a7180(u32 *out, u32 a, u32 b, u32 c) /* derived name */
{
    if (!out) {
        return 0x80d30000;
    }
    u32 index;
    int status = FUN_001a3c50(&index, a, b, c);
    if (status == 0) {
        *out = (D_14d2ee0[index].bits >> 6) & 0x3;
    }
    return status;
}

/* stores bits 0 and 1, 2 and 3, 4 and 5, 6 and 7 of the word, each where an output is given */
int FUN_001a71f0(u32 a, u32 b, u32 c, u32 *out0, u32 *out2, u32 *out4, u32 *out6) /* derived name */
{
    u32 index;
    int status = FUN_001a3c50(&index, a, b, c);
    if (status == 0) {
        u32 bits = D_14d2ee0[index].bits;
        if (out0) {
            *out0 = bits & 0x3;
        }
        if (out2) {
            *out2 = (bits >> 2) & 0x3;
        }
        if (out4) {
            *out4 = (bits >> 4) & 0x3;
        }
        if (out6) {
            *out6 = (bits >> 6) & 0x3;
        }
    }
    return status;
}

/* stores the 5 bits 27 to 31 of the format word */
int FUN_001a72a0(u32 *out, u32 format) /* derived name */
{
    if (!out || format > 31) {
        return 0x80d30000;
    }
    *out = D_14d2e60[format].bits >> 27;
    return 0;
}

/* stores bits 12 and 13 of the word */
int FUN_001a72f0(u32 *out, u32 a, u32 b, u32 c) /* derived name */
{
    if (!out) {
        return 0x80d30000;
    }
    u32 index;
    int status = FUN_001a3c50(&index, a, b, c);
    if (status == 0) {
        *out = (D_14d2ee0[index].bits >> 12) & 0x3;
    }
    return status;
}

/* stores bits 0 and 1, 8 and 9, 10 and 11, 12 and 13 of the word, each where an output is given */
int FUN_001a7360(u32 a, u32 b, u32 c, u32 *out0, u32 *out8, u32 *out10,
                 u32 *out12) /* derived name */
{
    u32 index;
    int status = FUN_001a3c50(&index, a, b, c);
    if (status == 0) {
        u32 bits = D_14d2ee0[index].bits;
        if (out0) {
            *out0 = bits & 0x3;
        }
        if (out8) {
            *out8 = (bits >> 8) & 0x3;
        }
        if (out10) {
            *out10 = (bits >> 10) & 0x3;
        }
        if (out12) {
            *out12 = (bits >> 12) & 0x3;
        }
    }
    return status;
}
