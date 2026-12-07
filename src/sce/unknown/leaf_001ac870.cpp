/* src/sce/unknown/: functions of the Sony SDK objects linked at the head of the game region (0x1a3a70 to 0x1afa60, one CIE each in .eh_frame), built by the game compiler and outside the game module, matched before their library is known. */
#include "tlg_types.h"
#include "tlg_format_table.h"
#include "tlg_sce_surface.h"

int FUN_001a70c0(u32 *out, u32 format); /* derived name (leaf_001a72a0.cpp) */
int FUN_001a70f0(u32 *out, u32 format); /* derived name (leaf_001a72a0.cpp) */
int FUN_001a7120(u32 *out, u32 format); /* derived name (leaf_001a72a0.cpp) */
int FUN_001a72a0(u32 *out, u32 format); /* derived name (leaf_001a72a0.cpp) */
int FUN_001a71f0(u32 a, u32 b, u32 c, u32 *out0, u32 *out2, u32 *out4,
                 u32 *out6); /* derived name (leaf_001a7180.cpp) */
int FUN_001a7360(u32 a, u32 b, u32 c, u32 *out0, u32 *out8, u32 *out10,
                 u32 *out12);     /* derived name (leaf_001a7180.cpp) */
int FUN_001a6f50(int kind);       /* derived name (leaf_001a6f50.cpp) */
int FUN_001a6f30(unsigned value); /* derived name: log2 (leaf_001a6f30.cpp) */

/* derived names: the third object's set-up (FUN_001ab470's kin, any number
 * of fragments): 0x80d30000 without a block, or FUN_001a44e0's error; the
 * block's words, the tile mode's kind, the slices in a tile by +0x8, the
 * measure's pitch, height and +0x8; a block compressed format counted in
 * blocks as FUN_001ab470 counts them; the packed bytes with the fragments,
 * the measure's size; the tile mode's fields (FUN_001a72a0 and FUN_001a7360
 * for a block whose +0x4 is 1, else FUN_001a70c0 and FUN_001a71f0) and the
 * sizes and shifts made of them. 0x80d30001 for a pitch or height not a
 * whole number of +0x68 or +0x6c, or a count times +0x40 below 4; else 0. */
// NONMATCHING: 239/265, 966 bytes for 962 (5 compiles): every instruction the base's to the tail; there the
// registers of the last block differ: the base keeps the count in edi, +0x68 in ecx (the divisor the pitch is
// tested against, ecx then taking the 0x80d30001 the returns share) and +0x44 in esi; this build the count in
// r9d, +0x68 in edi and +0x44 in ecx (the shared 0x80d30001 materialised a division earlier; REX bytes give
// the 4). Measured: the tile's bytes as thickness * bits * 64 / 8 gave the base's `shl 3; and 0x1ffffff8` and
// r13/r15; the last test as a select on `> 3` the base's `cmova`. Next: what orders the greedy allocator's
// queue for the count (its live range from the +0x84 store through the select).
int FUN_001ac870(Object001ac870 *self, const SurfaceParams001aebe0 *params) /* derived name */
{
    if (!params)
        return 0x80d30000;
    SurfaceInfo001aebe0 info = {};
    int result = FUN_001a44e0(&info, params);
    if (result != 0)
        return result;
    self->unknown0 = params->unknown4;
    self->tileMode = params->tileMode;
    self->layout = info.unknown18;
    FUN_001a7060(&self->kind, self->tileMode);
    switch (self->layout) {
    case 4:
    case 5:
    case 6:
    case 11:
    case 12:
        self->thickness = 1;
        break;
    case 7:
    case 9:
    case 10:
    case 13:
    case 15:
        self->thickness = 4;
        break;
    case 8:
    case 14:
        self->thickness = 8;
        break;
    }
    self->width = params->width;
    self->height = params->height;
    self->depth = params->depth;
    self->bits = params->bits;
    self->pitch = info.pitch;
    self->height2c = info.height;
    self->unknown30 = info.unknown8;
    self->fragments = params->fragments;
    if (params->compressed) {
        switch (self->bits) {
        case 1: {
            if (self->kind != 0)
                return 0x80d30000;
            self->bits = 8;
            const u32 width = (self->width + 7) / 8;
            self->width = width ? width : 1;
            const u32 pitch = (self->pitch + 7) / 8;
            self->pitch = pitch ? pitch : 1;
            break;
        }
        case 4:
        case 8: {
            self->bits *= 16;
            const u32 width = (self->width + 3) / 4;
            self->width = width ? width : 1;
            const u32 height = (self->height + 3) / 4;
            self->height = height ? height : 1;
            const u32 pitch = (self->pitch + 3) / 4;
            self->pitch = pitch ? pitch : 1;
            const u32 height2c = (self->height2c + 3) / 4;
            self->height2c = height2c ? height2c : 1;
            break;
        }
        case 16:
            break;
        default:
            return 0x80d30000;
        }
    }
    self->bytes = (self->width * self->height * self->depth * self->bits * self->fragments + 7) / 8;
    self->size = info.size;
    u32 shift38, shift3c, shift44, shift40;
    if (params->unknown4 == 1) {
        FUN_001a72a0(&self->channelMode, self->tileMode);
        FUN_001a7360(self->tileMode, self->bits, self->fragments, &shift38, &shift3c, &shift44,
                     &shift40);
    } else {
        FUN_001a70c0(&self->channelMode, self->tileMode);
        FUN_001a71f0(self->tileMode, self->bits, self->fragments, &shift38, &shift3c, &shift44,
                     &shift40);
    }
    self->groupWidth = 1 << shift38;
    self->groupHeight = 1 << shift3c;
    self->groups = 2 << shift40;
    self->aspect = 1 << shift44;
    const u32 tileBytes = self->thickness * self->bits * 64 / 8; /* an 8 by 8 tile */
    u32 splitShift, tileShift;
    FUN_001a7120(&splitShift, params->tileMode);
    FUN_001a70f0(&tileShift, params->tileMode);
    u32 bytes;
    if (self->kind == 2) {
        bytes = 64 << tileShift;
    } else {
        const u32 split = tileBytes << splitShift;
        bytes = split > 256 ? split : 256;
    }
    self->splitBytes = bytes < 1024 ? bytes : 1024;
    self->interleaveBytes = 256;
    self->channels = FUN_001a6f50(self->channelMode);
    self->interleaveShift = FUN_001a6f30(self->interleaveBytes);
    self->interleaveMask = (1 << self->interleaveShift) - 1;
    self->channelShift = FUN_001a6f30(self->channels);
    self->groupShift = FUN_001a6f30(self->groups);
    self->channelMask = (self->channels - 1) << self->interleaveShift;
    self->groupOffset = params->unknown2d;
    self->channelOffset = 0;
    self->blockWidth = self->groupWidth * self->channels * self->aspect * 8;
    self->blockHeight = self->groupHeight * self->groups * 8 / self->aspect;
    self->slice = params->slice;
    if (self->pitch % self->blockWidth != 0)
        return 0x80d30001;
    if (self->height2c % self->blockHeight != 0)
        return 0x80d30001;
    return self->groups * self->channels > 3 ? 0 : 0x80d30001;
}

/* derived name: bit n of a coordinate (FUN_001ab7e0's helper, leaf_001aaaf0.cpp) */
static u32 bit001accb0(u32 value, u32 n)
{
    return (value >> n) & 1;
}

/* derived names: the bit offset of an element's fragment in the second
 * object's surface (read from the bytes): the element's place in its 8 by 8
 * tile (FUN_001ab7e0) and its fragment's; a one-slice tile larger than +0x48
 * cut across slices; the block of tiles and the tile in it; a channel number
 * from bits of x and y by +0x10 and a group number from bits of x and y by
 * the count of groups, both turned by the slice for some layouts and offset
 * by +0x8c and +0x88; the byte offset's low +0x74 bits at the bottom, then
 * the channel, the group and the rest. 0x80d30000 without an output or for a
 * z given with a slice at +0x14; 0x80d30001 for a tile set smaller than
 * +0x70; else 0. */
// NONMATCHING: 1423 bytes for 1435 (2 compiles; the alignment score is low, every block is the base's in kind):
// the frame is 0x68 against 0x78 (the base spills `bits` and keeps x and y in r10/r11 the other way round), the
// tile's bytes are thickness * bits * fragments here (the base fragments * (bits * thickness)), the
// thickness test is made first here, and the group's rotation, offset and split are narrowed to 32 bits here
// (the base adds and xors in 64 bits before the mask; the channel's chain is 64-bit in both). Next: the group's
// chain (which operand keeps it 64-bit: the group kept as u64 from the switch, or the mask read as u64).
int FUN_001accb0(const Object001ac870 *self, u64 *bits, u32 x, u32 y, u32 z,
                 u32 fragment) /* derived name */
{
    if (!bits)
        return 0x80d30000;
    const u32 layout = self->layout;
    const u64 element = FUN_001ab7e0(x, y, z, self->bits, self->kind, layout);
    u32 px = x;
    u32 py = y;
    if (layout == 5 || layout == 9) { /* derived: these two layouts take x and y inside one block */
        px = x % self->blockWidth;
        py = y % self->blockHeight;
    }
    u32 channel = 0;
    switch (self->channelMode) {
    case 10:
        channel = (bit001accb0(px, 4) ^ bit001accb0(py, 3) ^ bit001accb0(px, 5)) |
                  (bit001accb0(px, 3) ^ bit001accb0(py, 4)) << 1 |
                  (bit001accb0(px, 5) ^ bit001accb0(py, 5)) << 2;
        break;
    case 12:
        channel = (bit001accb0(px, 3) ^ bit001accb0(py, 3) ^ bit001accb0(px, 4)) |
                  (bit001accb0(px, 4) ^ bit001accb0(py, 4)) << 1 |
                  (bit001accb0(px, 5) ^ bit001accb0(py, 5)) << 2;
        break;
    case 18:
        channel = (bit001accb0(px, 3) ^ bit001accb0(py, 3) ^ bit001accb0(px, 4)) |
                  (bit001accb0(px, 4) ^ bit001accb0(py, 4)) << 1 |
                  (bit001accb0(px, 5) ^ bit001accb0(py, 5)) << 2 |
                  (bit001accb0(px, 6) ^ bit001accb0(py, 5)) << 3;
        break;
    }
    const u32 groupHeight = self->groupHeight;
    const u32 groups = self->groups;
    const u32 tx = px >> FUN_001a6f30(self->groupWidth * self->channels);
    const u32 ty = py >> FUN_001a6f30(groupHeight);
    u32 group = 0;
    switch (groups) {
    case 2:
        group = bit001accb0(tx, 3) ^ bit001accb0(ty, 3);
        break;
    case 4:
        group = (bit001accb0(tx, 3) ^ bit001accb0(ty, 4)) |
                (bit001accb0(tx, 4) ^ bit001accb0(ty, 3)) << 1;
        break;
    case 8:
        group = (bit001accb0(tx, 3) ^ bit001accb0(ty, 5)) |
                (bit001accb0(tx, 4) ^ bit001accb0(ty, 4) ^ bit001accb0(ty, 5)) << 1 |
                (bit001accb0(tx, 5) ^ bit001accb0(ty, 3)) << 2;
        break;
    case 16:
        group = (bit001accb0(tx, 3) ^ bit001accb0(ty, 6)) |
                (bit001accb0(tx, 4) ^ bit001accb0(ty, 5) ^ bit001accb0(ty, 6)) << 1 |
                (bit001accb0(tx, 5) ^ bit001accb0(ty, 4)) << 2 |
                (bit001accb0(tx, 6) ^ bit001accb0(ty, 3)) << 3;
        break;
    }

    const u32 thickness = self->thickness;
    u32 tileBytes = 8 * 8 * self->bits * thickness * self->fragments / 8;
    u64 elementOffset;   /* in bits */
    if (self->kind == 2) /* an element's fragments together */
        elementOffset = element * self->bits * self->fragments + fragment * self->bits;
    else
        elementOffset = element * self->bits + fragment * (tileBytes / self->fragments) * 8;
    u64 splitSlices = 1;
    u64 splitSlice = 0;
    if (thickness == 1 && tileBytes > self->splitBytes) {
        splitSlices = tileBytes / self->splitBytes;
        splitSlice = elementOffset / (self->splitBytes * 8);
        elementOffset %= self->splitBytes * 8;
        tileBytes = self->splitBytes;
    }
    const u32 cutBytes = tileBytes < self->splitBytes ? tileBytes : self->splitBytes;
    if (self->interleaveBytes > self->groupWidth * cutBytes * self->groupHeight)
        return 0x80d30001;
    if (self->interleaveBytes > self->groupWidth * cutBytes * self->channels * self->aspect)
        return 0x80d30001;

    const u32 blockWidth = self->blockWidth;
    const u32 blockHeight = self->blockHeight;
    const u64 blockBytes =
        tileBytes * (blockWidth / 8) * (blockHeight / 8) / (self->groups * self->channels);
    const u64 blocksAcross = self->pitch / blockWidth;
    const u64 blockY = y / blockHeight;
    const u64 blockX = x / blockWidth;
    const u64 blocksDown = self->height2c / blockHeight;
    if (z != 0 && self->slice != 0)
        return 0x80d30000;
    const u32 slice = self->slice ? self->slice : z;
    const u64 sliceIndex = splitSlices * z / thickness + splitSlice;
    const u64 tileRow = y / 8 % self->groupHeight;
    const u64 tileColumn = x / 8 / self->channels % self->groupWidth;
    const u64 tileOffset = (tileRow * self->groupWidth + tileColumn) * tileBytes;

    const u64 halfChannels = self->channels / 2;
    u64 channelRotation = 0;
    switch (self->layout) {
    case 12:
    case 13:
    case 14:
        channelRotation = (halfChannels - 1 > 1 ? halfChannels - 1 : 1) * (slice / thickness);
        break;
    }
    const u64 channelIndex =
        channel ^ ((channelRotation + self->channelOffset) & (self->channels - 1));
    u64 groupRotation = 0;
    switch (self->layout) {
    case 4:
    case 7:
    case 8:
        groupRotation = slice / thickness * (self->groups / 2 - 1);
        break;
    case 12:
    case 13:
    case 14:
        groupRotation =
            (halfChannels - 1 > 1 ? halfChannels - 1 : 1) * (slice / thickness) / self->channels;
        break;
    }
    u64 splitRotation = 0;
    switch (self->layout) {
    case 4:
    case 6:
    case 11:
    case 12:
        splitRotation = (self->groups / 2 + 1) * splitSlice;
        break;
    }
    const u64 groupIndex =
        ((groupRotation + self->groupOffset) ^ group ^ splitRotation) & (self->groups - 1);

    const u64 blockOffset =
        ((sliceIndex * blocksDown + blockY) * blocksAcross + blockX) * blockBytes;
    const u64 totalOffset = elementOffset + (blockOffset + tileOffset) * 8;
    const u64 byteOffset = totalOffset >> 3;
    u64 address = byteOffset & self->interleaveMask;
    address |= channelIndex << self->interleaveShift;
    address |= groupIndex << (self->interleaveShift + self->channelShift);
    address |= (byteOffset >> self->interleaveShift)
               << (self->interleaveShift + self->channelShift + self->groupShift);
    *bits = address << 3 | (totalOffset & 7);
    return 0;
}
