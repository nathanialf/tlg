/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object016c1300.h"

/* derived names: FUN_0109d7d0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 5 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15c6d3c[6];
extern const char D_15c6d42[16];
extern const char D_15c6d52[11];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];
extern const char D_15c8ce2[34];

Name D_5ad1240(D_15cb5dd, false);
Name D_5ad1244(D_15cb5e6, false);
Name D_5ad1150(D_15c6d3c, false);
Name D_5ad1154(D_15c6d42, false);
Name D_5ad1248(D_15c6d52, false);

/* derived names: FUN_0108d910, the constructor (the form of Object016c0180's,
 * FUN_00fbde90): the members in the list, then the body's clears, the -1
 * pair, the name from its string, the registry and the two pointers. The
 * vectors at +0x420 and +0x700 are zeroed in the list: MemCpyOpt merges
 * their stores with the body's zero stores and places the two memsets at the
 * scan's end, before the -1 pair, with their addresses where the list
 * computed them (cookbook 36940). Object00c1b7f0's constructor
 * (leaf_00c1b7f0.cpp) and the heap index (leaf_0139e0d0.cpp) are inlined by
 * the link: equal only in a module with those units. */
Object016c1300::Object016c1300(const Name &name)
    : Object00c1b7f0(name), unknown194(), unknown1c0(0), unknown1c4(4.0f),
      unknown280(_mm_setzero_ps()), unknown290(_mm_setzero_ps()), unknown2a0(_mm_setzero_ps()),
      unknown2b0(_mm_setzero_ps()), unknown2c0(_mm_setzero_ps()), unknown2d0(_mm_setzero_ps()),
      unknown2e0(_mm_setzero_ps()), unknown2f0(_mm_setzero_ps()), unknown310(_mm_setzero_ps()),
      unknown320(_mm_setzero_ps()), unknown330(_mm_setzero_ps()), unknown340(_mm_setzero_ps()),
      unknown350(_mm_setzero_ps()), unknown360(_mm_setzero_ps()), unknown370(_mm_setzero_ps()),
      unknown380(_mm_setzero_ps()), unknown420(_mm_setzero_ps()), unknown430(_mm_setzero_ps()),
      unknown440(_mm_setzero_ps()), unknown450(_mm_setzero_ps()), unknown460(_mm_setzero_ps()),
      unknown470(_mm_setzero_ps()), unknown480(_mm_setzero_ps()), unknown490(_mm_setzero_ps()),
      unknown4a0(_mm_setzero_ps()), unknown4b0(_mm_setzero_ps()), unknown4c0(_mm_setzero_ps()),
      unknown4d0(_mm_setzero_ps()), unknown4e0(_mm_setzero_ps()), unknown4f0(_mm_setzero_ps()),
      unknown500(_mm_setzero_ps()), unknown510(_mm_setzero_ps()), unknown520(_mm_setzero_ps()),
      unknown530(_mm_setzero_ps()), unknown540(_mm_setzero_ps()), unknown550(_mm_setzero_ps()),
      unknown560(_mm_setzero_ps()), unknown570(_mm_setzero_ps()), unknown580(_mm_setzero_ps()),
      unknown590(_mm_setzero_ps()), unknown5a0(_mm_setzero_ps()), unknown5b0(_mm_setzero_ps()),
      unknown5c0(_mm_setzero_ps()), unknown5d0(_mm_setzero_ps()), unknown5e0(_mm_setzero_ps()),
      unknown5f0(_mm_setzero_ps()), unknown600(_mm_setzero_ps()), unknown610(_mm_setzero_ps()),
      unknown620(_mm_setzero_ps()), unknown630(_mm_setzero_ps()), unknown640(_mm_setzero_ps()),
      unknown650(_mm_setzero_ps()), unknown660(_mm_setzero_ps()), unknown670(_mm_setzero_ps()),
      unknown680(_mm_setzero_ps()), unknown690(_mm_setzero_ps()), unknown6a0(_mm_setzero_ps()),
      unknown6b0(_mm_setzero_ps()), unknown6c0(_mm_setzero_ps()), unknown6d0(_mm_setzero_ps()),
      unknown700(_mm_setzero_ps()), unknown710(_mm_setzero_ps()), unknown720(_mm_setzero_ps()),
      unknown730(_mm_setzero_ps()), unknown740(_mm_setzero_ps()), unknown750(_mm_setzero_ps()),
      unknown760(_mm_setzero_ps()), unknown770(_mm_setzero_ps()), unknown7d0(), unknown830()
{
    active1d8 = 0;
    unknown1dc = 0;
    unknown1cc = false;
    unknown1d0 = -1;
    unknown1d4 = -1;
    name1c8 = Name(D_15c8ce2, false);
    registry = 0;
    unknown1f8 = 0;
    unknown200 = 0;
}
