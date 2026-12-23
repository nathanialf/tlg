/* src/game/anzu/external/ps4/src/gnmx/: a file of the graphics
 * library (derived file name: the executable names only gfxcontext.cpp of them). */
#include "tlg_game_commandbuffer.h"
#include "tlg_game_group0132a670.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: entries of the table of function pointers at 0x16c5590
 * (entries 44, 56, 58, 100, 102, 108, 112 and 148; 110 is FUN_0132c680):
 * each writes one value of a shader's user data, selected by
 * the 4-byte slot entry its second argument indexes in the record's array at
 * +0x0 (the register at its byte +0x2). The entries that write a packet put
 * it into the graphics command buffer at +0x0 of their first argument: a
 * type-3 set-shader-register packet (0xc0017600 for one data dword,
 * 0xc0027600 for two; bit 1 set for the stage 0), the register's offset from
 * 0x2c00 being the stage's first user-data register (the 16-bit table at
 * 0x15cf6f0) plus the slot's. The entries that do not write a packet store
 * the value in the record's dword array at +0x18 at the slot's register less
 * 16. The packets are the command buffer's (tlg_game_commandbuffer.h,
 * written in command_buffer.cpp and inlined by the link). */

struct Slot0132c450 { /* derived name */
    u8 unknown0[2];
    u8 startRegister; /* +0x2 */
    u8 sizeLessOne;   /* +0x3: the dwords of a region less one (entry 44); derived name */
};

/* derived name: what the record's +0x10 points at: entry 44's dwords at +0x3dc */
struct Source0132c370 {
    u8 unknown0[0x3dc];
    u32 unknown3dc[16]; /* +0x3dc */
};

struct Record0132c450 {        /* derived name */
    const Slot0132c450 *slots; /* +0x0 */
    u32 stage;                 /* +0x8 */
    u8 unknownc[4];
    const Source0132c370 *unknown10; /* +0x10 */
    u32 *userData;                   /* +0x18 */
};

struct Object0132c450 {              /* derived name */
    CommandBuffer01496a80 *commands; /* +0x0 */
    u8 unknown8[0xe3e0];
    Group0132a670<Descriptor0132a670> blockE3e8; /* +0xe3e8: a group FUN_0132b6d0 brings forward */
    u8 unknownE400[0x88];
    void *unknownE488; /* +0xe488 */
    u8 unknownE490[0xcf];
    bool unknownE55f; /* +0xe55f: set by entry 102 */
    u16 unknownE560;  /* +0xe560 */
    u16 unknownE562;  /* +0xe562 */
    u8 unknownE564[0x14];
    void *unknownE578; /* +0xe578 */
};

/* entry 44: a region of user data, the slot's size of dwords from the record's
 * source (slot 44 of the vtable 0x16c5590: its address at 0x16c5700) */
// NONMATCHING: 209 bytes as the base, 46/63 in a module with command_buffer.cpp (round 2124C): every
// instruction the base's to the packet block; there the base reads the table first (`lea rcx` at
// 0x132c3cb, before `lea rdx, [r15 + 1]`) and tests the stage before the NOP's stores. Round 2126C
// (one mini): the table read before the reservation gives the same object (the load is sunk to the
// packet block either way; the table is constant, so the machine scheduler, given alias analysis
// (MachineScheduler.cpp:325, ScheduleDAGInstrs.cpp:1169), orders it freely and puts it after the
// stores, at its use). Round 2128C (reading devices on the mini): misched already puts the table
// and its load first; the post-RA list scheduler moves them below the stores because of the
// registers: the base holds the table and its value in RCX, the cursor+8 in RSI and dwords << 16
// in ESI, which greedy gives when the stage test's SETE (AL) is live before the table's lea.
// setUserDataRegion's `header = 0xc0007600 | (stage == 0) << 1` written before the table read (as
// its siblings) and `header | dwords << 16` at the store gives that allocation (53/63, 210 bytes),
// but the DAG order then puts the stage's shift before the dwords shift and
// TwoAddressInstructionPass (isProfitableToCommute: the later def tied) commutes the `or`
// (`or esi, eax` for the base's `or eax, esi`). Lead: the compare early with its zext and shift
// after the dwords shift, in a form the siblings support.
void FUN_0132c370(Object0132c450 *self, u32 index, Record0132c450 *record) /* derived name */
{
    const Slot0132c450 &slot = record->slots[index];
    self->commands->setUserDataRegion(record->stage, slot.startRegister,
                                      record->unknown10->unknown3dc, slot.sizeLessOne + 1);
}

/* entry 56: four times the product of the 16-bit values at +0xe560 and +0xe562 */
void FUN_0132c450(Object0132c450 *self, u32 index, Record0132c450 *record) /* derived name */
{
    u32 slot = record->slots[index].startRegister;
    self->commands->setUserData(record->stage, slot, self->unknownE560 * self->unknownE562 * 4);
}

// NONMATCHING: 42/47 in a module with command_buffer.cpp (round 2124C): the packet is the
// base's; the base zero-extends the index (`mov eax, esi`, 0x132c54f) in the entry, before the
// test of the record's array, the build after it, with the slot's loads. The slot read before the
// test (as the siblings read it first) leaves the zext in the guarded block too (InstCombine
// sinks the chain): 41/47. Round 2126C: the base's `mov eax, esi` is the zext's SUBREG_TO_REG,
// which MachineSink never sinks (MachineSink.cpp:470, 680) while it sinks the loads: the whole slot
// chain was in the entry at codegen, unsinkable at the last InstCombine (its use not in the entry's
// one-predecessor successor). A slot accessor of another unit read first is made readonly at the
// link and sunk by the link's first InstCombine (39/47). Lead: a form whose slot use at stage 1
// and before the link's inlining is not the guarded block's call.
/* entry 112: the record's own user-data array, when it has one */
void FUN_0132c540(Object0132c450 *self, u32 index, Record0132c450 *record) /* derived name */
{
    u32 *userData = record->userData;
    if (userData) {
        u32 slot = record->slots[index].startRegister;
        self->commands->setPointerInUserData(record->stage, slot, userData);
    }
}

/* entry 108: the pointer at +0xe488 */
void FUN_0132c5e0(Object0132c450 *self, u32 index, Record0132c450 *record) /* derived name */
{
    u32 slot = record->slots[index].startRegister;
    self->commands->setPointerInUserData(record->stage, slot, self->unknownE488);
}

/* entry 148: the pointer at +0xe578 */
void FUN_0132c6b0(Object0132c450 *self, u32 index, Record0132c450 *record) /* derived name */
{
    u32 slot = record->slots[index].startRegister;
    self->commands->setPointerInUserData(record->stage, slot, self->unknownE578);
}

/* entry 100: the block at +0xe3e8 brought up to date, then its pointer at +0x8 */
void FUN_0132c750(Object0132c450 *self, u32 index, Record0132c450 *record) /* derived name */
{
    u32 slot = record->slots[index].startRegister;
    FUN_0132b6d0(&self->blockE3e8, 1);
    self->commands->setPointerInUserData(record->stage, slot, self->blockE3e8.current);
}

/* entry 102: as entry 100, the pointer stored in the record's array */
void FUN_0132c800(Object0132c450 *self, u32 index, Record0132c450 *record) /* derived name */
{
    void **target =
        reinterpret_cast<void **>(&record->userData[record->slots[index].startRegister - 16u]);
    FUN_0132b6d0(&self->blockE3e8, 1);
    *target = self->blockE3e8.current;
    self->unknownE55f = true;
}

/* entry 58: the two words at +0xe560 and +0xe562 multiplied, times four, stored in the record's array */
void FUN_0132c500(Object0132c450 *self, u32 index, Record0132c450 *record) /* derived name */
{
    u32 *target = &record->userData[record->slots[index].startRegister - 16u];
    *target = self->unknownE560 * self->unknownE562 * 4;
}
