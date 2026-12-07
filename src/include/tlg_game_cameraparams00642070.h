/* src/include/tlg_game_cameraparams00642070.h: the camera parameters by
 * name, a table of 1024 buckets at +0xb8 of the game camera (game region;
 * docs/TARGETS.md): FUN_00642070 enters a name, its index as the hash and a
 * reference to the parameters' object (FUN_0063ce90, FUN_006364e0,
 * FUN_0063b710 call it). Every name here is derived. */
#ifndef TLG_GAME_CAMERAPARAMS00642070_H
#define TLG_GAME_CAMERAPARAMS00642070_H

#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* an entry, 0x18 bytes: the hash at +0x0, the name at +0x4, the reference
 * at +0x8 (both cleared when it is made: `mov dword [r15+4], 0; mov qword
 * [r15+8], 0` at 0x64215e), the next entry at +0x10 */
struct CameraParam00642070 {           /* derived name */
    u32 hash;                          /* +0x0 */
    Name name;                         /* +0x4 */
    Ref00503fb0<Object016b9108> value; /* +0x8 */
    CameraParam00642070 *next;         /* +0x10 */
};

typedef NameTable<CameraParam00642070, 1024> CameraParams00642070; /* derived name */

/* FUN_00642070 (leaf_00642070.cpp), called by its three users */
extern template void
CameraParams00642070::setCopy<Ref00503fb0<Object016b9108>>(const Name &name, unsigned hash,
                                                           Ref00503fb0<Object016b9108> value);

#endif
