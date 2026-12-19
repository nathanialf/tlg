/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"

bool FUN_001a6f10(unsigned value);      /* derived name */
int FUN_001a6f30(unsigned value);       /* derived name */
int FUN_001a7000(int kind);             /* derived name */
bool FUN_001a7040(u32 value);           /* derived name */
bool FUN_001a7050(u32 value);           /* derived name */
int FUN_001a7060(u32 *out, u32 format); /* derived name */
int FUN_001a7090(u32 *out, u32 format); /* derived name */
int FUN_001a70f0(u32 *out, u32 format); /* derived name */
int FUN_001a7120(u32 *out, u32 format); /* derived name */

/* derived names: the index (below 16) of a word of the table FUN_001a7180's
 * four readers decode, for a format number, a count of 1 to 128 and a power
 * of two of 1 to 8 (`samples`): the format's 4-bit kind (bits 2 to 5 of its
 * word, FUN_001a7090) must be one of 4 to 15; its per-kind factor
 * (FUN_001a7000) times the count times 8 is a row's bytes, shifted by the
 * format's bits 25 and 26 and raised to 0x100 at least, or 64 shifted by its
 * bits 11 to 13 when its bits 22 to 24 are 2, then capped at 0x400; the row's
 * bytes times the samples, capped at that, must be a power of two from 64 to
 * 4096, and its log2 less 6, plus 8 for the kinds 5, 6, 9, 10, 11 and 15, is
 * stored. 0x80d30000 without an output or for an argument out of range, a
 * reader's status otherwise. */
// NONMATCHING: 118/124, 429 bytes both (round 2082S): the row's bytes are the base's with the tile's 8 * 8
// first (FUN_001ab470's form: `shl edi, 6; shr edi, 3`). Left: the three `!call() ||` tests: the base tests the
// call's byte (`test al, al; je`), this build its negation (`xor al, 1; jne`): FindMergedConditions
// (SelectionDAGBuilder.cpp 3.7.1:1405) makes the `xor` leaf a CaseBlock on the exported xor, MachineSink moves it
// to the test and the peephole drops the `test`. Measured: the two predicates declared returning u8 here give
// EQUAL 124/124, but their definitions (rows FUN_001a6f10, FUN_001a7040) then extend the result (`movzx eax,
// al`) and move, so the type is bool and the leaf's form is still open (round 2082S, r282/p/c50_u8.cpp)
int FUN_001a3c50(u32 *out, u32 format, u32 count, u32 samples) /* derived name */
{
    if (!out) {
        return 0x80d30000;
    }
    if (!FUN_001a6f10(samples) || samples > 8) {
        return 0x80d30000;
    }
    u32 kind;
    int status = FUN_001a7090(&kind, format);
    if (status != 0) {
        return status;
    }
    if (!FUN_001a7040(kind) || count < 1 || count > 128) {
        return 0x80d30000;
    }
    if (!FUN_001a6f10(samples) || samples < 1 || samples > 16) {
        return 0x80d30000;
    }
    u32 mode;
    status = FUN_001a7060(&mode, format);
    if (status != 0) {
        return status;
    }
    u32 shift;
    status = FUN_001a7120(&shift, format);
    if (status != 0) {
        return status;
    }
    u32 tileShift;
    status = FUN_001a70f0(&tileShift, format);
    if (status != 0) {
        return status;
    }
    u32 rowBytes = 8 * 8 * count * FUN_001a7000(kind) / 8; /* an 8 by 8 tile, as FUN_001ab470's */
    u32 size = rowBytes << shift;
    size = size > 0x100 ? size : 0x100;
    u32 limit = (u32)(mode == 2 ? 64ULL << tileShift : size);
    limit = limit < 0x400 ? limit : 0x400;
    u32 bytes = rowBytes * samples;
    bytes = bytes < limit ? bytes : limit;
    if (FUN_001a6f10(bytes) && bytes >= 64 && bytes <= 4096) {
        int log = FUN_001a6f30(bytes >> 6);
        *out = FUN_001a7050(kind) ? log + 8 : log;
        return 0;
    }
    return 0x80d30000;
}
