/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_drawcontext.h"

/* the graphics library's import (config/imports.base.txt), declared here
 * until tlg_sce_gnm.h takes it: writes the choice of one of the library's
 * own vertex shaders into `dwords` words of a command buffer; zero when
 * written. The parameter names are derived, read from this call. */
extern "C" int sceGnmSetEmbeddedVsShader(unsigned *commands, unsigned dwords, int shaderId,
                                         unsigned modifier);

/* derived names: a command buffer with the word after it whose bit 0 goes
 * with each draw (the pair at +0x47c0 and +0x47e8 of the draw context,
 * tlg_game_drawcontext.h), and the four packets FUN_01330140 writes into
 * it, each when there is room for it. */
struct DrawCommands01330140 /* derived name */
{
    CommandBuffer01496a80 commands; /* +0x0 */
    u32 unknown28;                  /* +0x28: bit 0 goes with each draw */

    /* the library's vertex shader, 29 words, kept only when it succeeds */
    void setEmbeddedVsShader(int shaderId, u32 modifier)
    {
        if (commands.remaining() < 29 && !commands.reserve(&commands, 29, commands.userData))
            return;
        if (sceGnmSetEmbeddedVsShader(commands.cursor, 29, shaderId, modifier) == 0)
            commands.cursor += 29;
    }

    /* the three-word packet 0xc0017900 setting the register 0x242, which
     * carries the bit 0x10000000 in the console's Neo mode */
    void setRegister242(u32 value)
    {
        if (commands.remaining() < 3 && !commands.reserve(&commands, 3, commands.userData))
            return;
        const int neoMode = FUN_012fcfd0();
        u32 *packet = commands.cursor;
        packet[0] = 0xc0017900;
        packet[1] = neoMode == 1 ? 0x10000242 : 0x242;
        packet[2] = value;
        commands.cursor = packet + 3;
    }

    /* the two-word packet 0xc0002a00 */
    void writePacket2a(u32 value)
    {
        if (commands.remaining() < 2 && !commands.reserve(&commands, 2, commands.userData))
            return;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0002a00;
        packet[1] = value;
        commands.cursor += 2;
    }

    /* the auto-index draw, seven words, kept only when it succeeds */
    void drawIndexAuto(u32 indexCount)
    {
        if (commands.remaining() < 7 && !commands.reserve(&commands, 7, commands.userData))
            return;
        if (sceGnmDrawIndexAuto(commands.cursor, 7, indexCount, unknown28 & 1) == 0)
            commands.cursor += 7;
    }
};

/* derived names: a draw of three generated indices with the library's
 * vertex shader 0: the shader, the register 0x242 set to 0x11, the packet
 * 0xc0002a00 with 0x400, the draw. The Neo mode's query is FUN_012fcfd0
 * inlined (its guarded static at 0x5ada910 read here). */
// NONMATCHING: the mode's compare: 369 bytes against 367 in a module with leaf_012fcfd0.cpp
// (single-unit the query is a call). The base compares the static in memory before the first
// word's store and branches after it (`cmp dword [rip], 1; mov ecx; mov [rax], 0xc0017900;
// je`); the build loads it (`mov edx, [rip]`) and compares after the store. Next lead, derived
// and not compiled: the compare made before the packet's stores (a bool of the mode) and the
// choice of the word after the first store.
void FUN_01330140(DrawCommands01330140 *self) /* derived name */
{
    self->setEmbeddedVsShader(0, 0);
    self->setRegister242(0x11);
    self->writePacket2a(0x400);
    self->drawIndexAuto(3);
}
