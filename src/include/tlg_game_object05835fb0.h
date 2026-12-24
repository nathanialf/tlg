/* src/include/tlg_game_object05835fb0.h: the renderer, the object the pointer
 * at 0x5835fb0 holds (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT05835FB0_H
#define TLG_GAME_OBJECT05835FB0_H

#include "tlg_types.h"
#include "tlg_game_creation.h"
#include "tlg_math.h"

class JsDevice;
class JsDeviceContext;
class JsUnknown;
struct JsComputeShader;
class JsShaderResourceView;

/* derived names: a table of up to 0x400 objects, each with its count of
 * users, under a spin lock: FUN_00b88760 gives an object its place (the
 * index it already has, its count raised; else the first free entry, else
 * a new one at the end while there is room; -1 when full), FUN_00b88940
 * takes a user off an index. The renderer holds one at +0x45f0
 * (FUN_0095be70 at 0x95c2e2, FUN_00d501d0 at 0xd5162c) */
struct Record00d4d6b0 { /* derived name */

    struct Entry {          /* derived name */
        int count;          /* +0x0: its users */
        const void *object; /* +0x8: compared, never read through */
    };

    int FUN_00b88760(const void *object);

    Entry entries[0x400]; /* +0x0 */
    unsigned count;       /* +0x4000: the entries in use */
    Lock059458a4 lock;    /* +0x4004 */
};

/* derived names: the renderer, as far as its users read it: its device at
 * +0x2c8 (Record05948710's constructor, 0xd2e9c6), its device context at
 * +0x2d8 (handed to FUN_00b8a310) and two compute shaders at +0x1428
 * (FUN_00bd7a00) and +0x1438 (FUN_00bd7b40); the two references, the two
 * states and the blend states FUN_00bc4740 sets on a context (the states and
 * the first blend state as FUN_00bb4080 sets them); the table at +0x45f0
 * whose index Object016ba730's destructor hands to FUN_00b88940 */
struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    JsDevice *device; /* +0x2c8 */
    u8 unknown2d0[0x8];
    JsDeviceContext *context; /* +0x2d8 */
    u8 unknown2e0[0x3c0 - 0x2e0];
    void *frame3c0; /* +0x3c0: a stamp FUN_00b89d00 keeps per object (derived name) */
    u8 unknown3c8[0x838 - 0x3c8];
    JsUnknown *target838; /* +0x838 */
    u8 unknown840[0xe48 - 0x840];
    JsUnknown *targete48; /* +0xe48 */
    u8 unknowne50[0x1278 - 0xe50];
    JsComputeShader *shader1278; /* +0x1278: FUN_00bdb150's three, in its order */
    u8 unknown1280[0x8];
    JsComputeShader *shader1288; /* +0x1288 */
    u8 unknown1290[0x8];
    JsComputeShader *shader1298; /* +0x1298 */
    u8 unknown12a0[0x1428 - 0x12a0];
    JsComputeShader *shader1428; /* +0x1428 */
    u8 unknown1430[0x8];
    JsComputeShader *shader1438; /* +0x1438 */
    u8 unknown1440[0x31a0 - 0x1440];
    Float4 unknown31a0; /* +0x31a0: sixteen bytes FUN_00bdb150 copies into its constants */
    u8 unknown31b0[0x3bc8 - 0x31b0];
    void *state3bc8; /* +0x3bc8 */
    u8 unknown3bd0[0x3bf0 - 0x3bd0];
    void *state3bf0; /* +0x3bf0 */
    u8 unknown3bf8[0x3c78 - 0x3bf8];
    JsUnknown *blendStates[24]; /* +0x3c78 */
    u8 unknown3d38[0x4418 - 0x3d38];
    JsShaderResourceView *view4418; /* +0x4418: four views FUN_00bdb150 gives its shaders */
    u8 unknown4420[0x8];
    JsShaderResourceView *view4428; /* +0x4428 */
    JsShaderResourceView *view4430; /* +0x4430 */
    JsShaderResourceView *view4438; /* +0x4438 */
    u8 unknown4440[0x45f0 - 0x4440];
    Record00d4d6b0 record45f0; /* +0x45f0 */
};

static_assert(__builtin_offsetof(Object05835fb0, device) == 0x2c8 &&
                  __builtin_offsetof(Object05835fb0, context) == 0x2d8 &&
                  __builtin_offsetof(Object05835fb0, view4438) == 0x4438 &&
                  __builtin_offsetof(Object05835fb0, record45f0) == 0x45f0,
              "Object05835fb0: the offsets its users read");

extern Object05835fb0 *D_5835fb0;

#endif
