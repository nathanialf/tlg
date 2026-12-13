/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_object016ae370.h"
#include "tlg_game_vector.h"

/* derived names: FUN_0080fa00 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then one name from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_1597321[30];

Name D_581af1c(D_1597321, false);

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x581abe8]; mov [0x59458a8], rax` before the
 * constructor's call); registered as "AreaFxPlane" */
extern Type059458a8 *D_581abe8;

// NONMATCHING: 71/115 in its unit alone (550 vs 539 B, round 1846E), the
// stores in the base's order (the zero members in the constructor's list,
// the rest assigned in the body in field order). Two differences: the base
// reads VECTOR_Y as two 64-bit loads and negates x, y and z in integer
// registers (`mov rax, [0x581ac00]` at 0x80ac46, `xor eax, 0x80000000`),
// ours as three `vmovss` loads and `vxorps`; the base stores curveArea's x
// alone (`mov dword [rbx+0x300], 0x3f800000` at 0x80acfd) and merges y, z, w
// with maxNum (`vmovups [rbx+0x304], xmm1`), ours merges the four lanes and
// stores maxNum alone. Round 1848E: `const Float4 up(lanes(VECTOR_Y))`
// gives the same bytes (SROA promotes the temporary at the unit stage and
// InstCombine folds the bitcast back into float loads). The xor needs i32
// lane loads at the link's GVN (widened from the 16-aligned lane 0) and a
// float read through a bitcast: the temporary must reach the link alive (its
// address passed to a call inlined only there, whole_read.md), which also
// takes customDirection's four stores out of the unit stage's 16-store chunk
// (vptr, +0x268, flags, fireMin/fireMax 8, then curveArea's x the 16th: the
// base's x alone). The call is not identified.
/* derived name: the creator of Object016ae370, of FUN_002188b0's shape and
 * signature (the first argument is not used): the object's 0x340 bytes
 * allocated, the creation lock taken, the type's record left, and the object
 * constructed in place (0xc55320 called, the rest inlined) */
Object016b85e0 *FUN_0080ab20(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016ae370));
    D_59458a4.lock();
    D_59458a8 = D_581abe8;
    return new (memory) Object016ae370(name);
}
