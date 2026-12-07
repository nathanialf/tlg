/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_drawcontext.h"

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
