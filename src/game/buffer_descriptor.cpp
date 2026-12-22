/* src/game/buffer_descriptor.cpp: the steps of a buffer descriptor's set up,
 * which have no address of their own in the base: the link inlines them at
 * each caller (FUN_013032d0, 0x13032fd to 0x1303369; FUN_0131c450). Their
 * early stores to words 1 and 3 have no reader and stay in the base, so the
 * calls of FUN_012fd390 between them were still blocks of their own when the
 * link's dead store elimination ran. */
#include "tlg_types.h"

#include "tlg_game_format012fd300.h"
#include "tlg_game_jscomputecontext.h"

/* derived names: a buffer of 32-bit words over `bytes` at `address`: the
 * first descriptor words, the stride the format's bytes per element, the
 * count of elements in it, the word format (kind 4, unsigned, one channel) */
void initAsWords(Buffer013032d0 *buffer, const void *address, u32 bytes)
{
    Format012fd300 format;
    format.asInt = 0x4404;
    const u64 bits = reinterpret_cast<u64>(address);
    buffer->regs[0] = static_cast<u32>(bits);
    buffer->regs[1] = static_cast<u32>(bits >> 32) & 0xfff;
    buffer->regs[3] = 0x20000000;
    buffer->regs[1] = (buffer->regs[1] & ~0x3fff0000u) | (FUN_012fd390(&format) << 16);
    buffer->regs[2] = bytes / FUN_012fd390(&format);
    buffer->regs[3] = (buffer->regs[3] & ~0x7ffffu) | 0x24004;
}

/* derived name: the memory type of a buffer the GPU writes: word 3's bits 27
 * to 29 at 3, word 1's bits 12 to 15 at 7 */
void setMemoryTypeGC(Buffer013032d0 *buffer)
{
    buffer->regs[3] = (buffer->regs[3] & ~0x38000000u) | 0x18000000;
    buffer->regs[1] = (buffer->regs[1] & ~0xf000u) | 0x7000;
}
