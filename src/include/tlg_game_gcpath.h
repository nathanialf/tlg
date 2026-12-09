/* src/include/tlg_game_gcpath.h: Path and GcPath (game region;
 * docs/TARGETS.md). The class names and the quoted field names are the
 * registrations' (facts); the other names are derived. */
#ifndef TLG_GAME_GCPATH_H
#define TLG_GAME_GCPATH_H

#include "tlg_math.h"
#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b85e0.h"

/* "Path" (FUN_00824120 registers it at 0x826adf, the type D_581b938, 0x2a0
 * bytes, parent "Entity"): its fields ("flags" +0x250, the "PathNode" and
 * "PathEdge" arrays +0x258 and +0x270, "folder" +0x288) are not traced; the
 * class over it puts its own from +0x29c. */
class Path : public Object016b85e0
{
    u8 unknown238[0x64];
};

/* "GcPath" (FUN_006720d0 registers it at 0x67422b, the type D_5812c80,
 * 0x300 bytes, parent "Path"): the registered fields, then three points
 * not registered: the joints its target is followed by (FUN_00674a20) */
class GcPath : public Path
{
  public:
    /* derived names: the target's two joints read into +0x2d0 and +0x2e0,
     * the player's ("jt_Head", "jt_Origin") when there is no target name,
     * the creature's ("jt_Root", "jt_Origin") when the name holds
     * "Condor", none otherwise; +0x2f0 the lower one at their middle
     * height. Called by FUN_00645d80 */
    void FUN_00674a20();

    unsigned spFlags;     /* +0x29c */
    Name paramName;       /* +0x2a0 */
    Name targetName;      /* +0x2a4 */
    Name enableFuncName;  /* +0x2a8 */
    Name enableFuncArg;   /* +0x2ac */
    float radius;         /* +0x2b0 */
    float targetDist;     /* +0x2b4 */
    float leaveDist;      /* +0x2b8 */
    float againstAddDist; /* +0x2bc */
    float activeTimeMin;  /* +0x2c0 */
    u8 unknown2c4[0xc];
    Float4A top;    /* +0x2d0 (derived name) */
    Float4A origin; /* +0x2e0 (derived name) */
    Float4A middle; /* +0x2f0 (derived name) */
};

static_assert(__builtin_offsetof(GcPath, spFlags) == 0x29c &&
                  __builtin_offsetof(GcPath, activeTimeMin) == 0x2c0 &&
                  __builtin_offsetof(GcPath, top) == 0x2d0 && sizeof(GcPath) == 0x300,
              "GcPath's registered offsets and size");

#endif
