/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_log.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b7f00.h"
#include "tlg_types.h"

/* derived name: the calling thread's preload mode, not zero for a full
 * one (read by FUN_0057d2f0 too) */
extern __thread int D_16dc060;

/* derived names: what a preload is asked for: bit 0 of the flags at +0x28
 * asks for the minimum, the name at +0x2c is the one to load and the one at
 * +0x30 the one loaded; FUN_00c1d590 fills the counted reference at +0x38
 * and the field at +0x40 from the name */
struct Preload013a2260 { /* derived name */
    u8 unknown0[0x28];
    u32 flags28;                                 /* +0x28 */
    Name wanted; /* +0x2c */                     /* derived name */
    Name loaded; /* +0x30 */                     /* derived name */
    AtomicRef0045c470<Object016b9108> unknown38; /* +0x38 */
    Ref00503fb0<Object016b9108> unknown40;       /* +0x40 */
};

/* derived names: the class of the vtable at 0x16d05a0
 * (config/vtables.derived.base.txt), of which this is slot 16; the object
 * is not read and the class's other slots are not written */
class Object016d05a0 /* derived name */
{
  public:
    void FUN_013a2260(Preload013a2260 *preload);
};

/* FUN_013a2260: a named preload done in its mode, full or minimum, the
 * thread's own mode kept across it and the name logged */
// NONMATCHING: 55/64 in a probe with leaf_00c831d0.cpp (255 bytes for 255; single-unit keeps `xor edi, edi` for the log's unread first argument): a register order residual in the name's assignment, the wanted index in rcx and the table's address in rax in the base (`mov ecx, [rbx+0x2c]; cmp r14d, ecx; shl rcx, 5; lea rax, [table]`), rax and rcx exchanged in the build over nine instructions. Measured before the allocator: the index's interval and the table's are both 192 slots, so the lower register number (the index, the shift's result) is assigned first.
void Object016d05a0::FUN_013a2260(Preload013a2260 *preload)
{
    if (preload->wanted.index == 0)
        return;
    const int saved = D_16dc060;
    D_16dc060 = !(preload->flags28 & 1);
    FUN_00c1d590(&preload->wanted, &preload->unknown38, &preload->unknown40);
    preload->loaded = preload->wanted;
    FUN_00c831d0(0, "%s Preload : <%s>\n", D_16dc060 ? "Full" : "Minimum",
                 preload->loaded.string());
    D_16dc060 = saved;
}
