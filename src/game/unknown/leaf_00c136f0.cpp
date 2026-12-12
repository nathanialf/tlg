/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object00c14000.h"

void FUN_00c140b0(Object016b7e70 *object, unsigned index); /* derived name; not traced */

/* derived names: a copy of `source` made in `copy` (FUN_0059da80 destroys
 * the old object there first, then calls this with the source's own heap):
 * the source's first pass run if it is still to run, then a new object
 * over the source's parents from the heap given, its first table the
 * source's, every entry marked 2 and the second pass run (FUN_00c14000), as
 * FUN_00c13b80 does in mode 1 */
// NONMATCHING: 49/82, same size (304 bytes), in a mini with leaf_0139e0d0.cpp (currentHeapIndex inlined; 2
// compiles, round 1814C). The mini reads the heap index's thread variable through __tls_get_addr (`lea rdi; call`)
// where the base has the initial-exec form (`mov rax, fs:[0]; add rax, [rip+...]`, 0xc13777), and the base sets
// the marking loop's index (`xor ebx, ebx`, 0xc13763) before the vptr's store, kept in rbx across both calls, where
// this build zeroes eax in the loop's preheader (as FUN_00c13b80's base does, 0xc13bd3). Lead: MachineCSE joining the
// index's zero with the heap index's default 0 (`mov ecx, 0`, 0xc1378f, a rematerialised copy), which needs the
// module's TLS form first: measure in the whole module.
void FUN_00c136f0(Object016b7e70 *copy, Owner05943280 *heap, Object016b7e70 *source)
{
    if (!source->first) {
        for (unsigned i = 0; i < source->count; ++i) {
            if (source->marks[i] & 1) {
                FUN_00c140b0(source, i);
                source->marks[i] &= ~1;
            }
        }
        source->first = 1;
    }
    const Array05943280<unsigned> *parents = &source->parents;
    const Entry00c14000 *entries = source->entries38;
    new (copy) Object016b7e70;
    FUN_00c13de0(copy, heap, parents);
    memcpy(copy->entries38, entries, copy->count * sizeof(Entry00c14000));
    copy->first = 1;
    for (unsigned i = 0; i < copy->count; ++i)
        copy->marks[i] = 2;
    copy->second = 0;
    FUN_00c14000(copy);
}
