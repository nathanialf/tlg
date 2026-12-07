/* src/include/tlg_game_vertexcluster.h: the components registered as
 * "Modifier" and "VertexCluster" (game region; docs/TARGETS.md). The class
 * and field names are the registrations' (scratch c1537 regs.txt); the
 * layout between the records is not traced. */
#ifndef TLG_GAME_VERTEXCLUSTER_H
#define TLG_GAME_VERTEXCLUSTER_H

#include "tlg_game_node.h"

/* "VertexClusterParam" (FUN_00ca91a0 at 0xcaad8f, size 0x78): the wind,
 * texture and force parameters a cluster shares by reference; its fields
 * are not read here */
struct VertexClusterParam : Object016b9108 {};

/* "Modifier" (FUN_00ca4420 at 0xca4e13, size 0x58, parent EntityExt) */
struct Modifier : Component00503fb0 {
    u8 unknown34[0x14];
    unsigned flags; /* +0x48 */
    int command;    /* +0x4c (kind 0) */
    int active;     /* +0x50 (its kind not read): tested as a dword (FUN_008f2f80) */
};

/* "VertexCluster" (FUN_00cac080 at 0xcadbc3, size 0x140, parent Modifier) */
struct VertexCluster : Modifier {
    /* both lengths from their values (FUN_00cb27a0: the pair read before
     * either is stored, one quadword) */
    void setSimFadeLength(float length, float demoLength) /* derived name */
    {
        simFadeLength = length;
        simFadeDemoLength = demoLength;
    }

    unsigned simFlags;       /* +0x54 */
    float simFadeLength;     /* +0x58 */
    float simFadeDemoLength; /* +0x5c */
    float simFadeSpeed;      /* +0x60 */
    float simFadeValue;      /* +0x64 */
    u8 unknown68[0xa0];      /* +0x70 "simFadeCenter", +0x88 to +0xa0 the stream buffers */
    AtomicRef0045c470<VertexClusterParam> param; /* +0x108: the record "VertexClusterParam" */
    u8 unknown110[0x30];                         /* +0x110 "centers", +0x128 "Mesh" */
};

static_assert(offsetof(VertexCluster, simFadeLength) == 0x58 &&
                  offsetof(VertexCluster, param) == 0x108 && sizeof(VertexCluster) == 0x140,
              "VertexCluster");

#endif
