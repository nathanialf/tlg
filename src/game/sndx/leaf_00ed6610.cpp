/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_sndx_instance.h"

/* derived name: hands `value` down the nodes of every instance in state 3:
 * the instance's byte at +0xf8 and int at +0x4cc are cleared before its
 * nodes are visited (FUN_00ede520, the flag set when the int at +0x2bc or
 * the byte at +0x532 is) and kept at +0xf7 and +0x4c8 after */
// NONMATCHING: 30/77 at the base's 303 bytes, one residual: the base reads
// the state into a register for its compare (`mov eax, [rbx+0x2c]; cmp eax,
// 3` at 0xed6684) where the build folds the load (`cmp dword [rbx+0x2c],
// 3`), which moves every later instruction by one. Mechanism (LLVM 3.7.1
// SelectionDAGBuilder.cpp visitLoad 2955-2994, SelectionDAGISel.cpp
// IsLegalToFold 1848): the fold is refused when the load's chain reaches
// the branch other than through the compare, that is when the load is put
// on the root (a volatile or an atomic read) or when something after it in
// the block takes the root; a second use of the value in the block refuses
// it too (X86 IsProfitableToFold). Measured: the field declared volatile is
// equal (round 936D, refused: one site is not the rule's two reads). Lead,
// not compiled: a second site reading +0x2c of an instance, to learn how
// the runtime reads the state (an atomic read helper, or a local of the
// state with a later use the optimizer drops after selection).
void FUN_00ed6610(float value) /* derived name */
{
    const u32 capacity = D_5a8e008->instanceCount;
    SndxInstance05a8e008 **instances =
        static_cast<SndxInstance05a8e008 **>(alloca(capacity * sizeof(SndxInstance05a8e008 *)));
    const u32 count = FUN_00ed8280(instances, capacity, 0, 0);
    for (u32 i = 0; i < count; ++i) {
        SndxInstance05a8e008 *instance = instances[i];
        if (instance->state == 3) {
            instance->unknownF8 = 0;
            instance->unknown4cc = 0;
            Node00ede520 *node = instance->nodes->first;
            while (node != 0) {
                Node00ede520 *next = node->link->next;
                const bool counted = instance->unknown2bc != 0;
                FUN_00ede520(node, instance->unknown532 | counted, value);
                node = next;
            }
            instance->unknownF7 = instance->unknownF8;
            instance->unknown4c8 = instance->unknown4cc;
        }
    }
}
