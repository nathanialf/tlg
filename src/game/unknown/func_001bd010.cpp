/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_debuggeometries057c9c60.h"
#include "tlg_game_float2.h"
#include "tlg_game_heaps057c9f40.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_name.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object016c8208.h"
#include "tlg_game_record002033c0.h"
#include "tlg_game_string01331840.h"
#include "tlg_libc.h"

/* derived names: the creator, the deleter and the script function of the
 * debug geometry (leaf_00204080.cpp, leaf_00204250.cpp; 0x204e00 is not
 * written), and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00204080(void *, const Name &name);
void FUN_00204250(Object00cb65f0 *object);
int FUN_00204e00(lua_State *state);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

void FUN_001bbc00(Object016b9108 *object);        /* leaf_001bbc00.cpp */
Name FUN_002034c0(const Name &name, int unknown); /* leaf_002034c0.cpp */

/* derived name: what knows the name an object's name is looked up under
 * (leaf_00c781c0.cpp calls it): null until the start sets it, 0x1bd073 */
Name (*D_593a588)(const Name &name, int unknown);

/* derived names: the angle, in degrees, of a tangent and of a tangent's
 * square, by 256ths, each read at the middle of its step (FUN_01382740 reads
 * both by a quotient, 0x13827a3), and the square roots of 0 to 1 by 1024ths
 * (FUN_010913b0 reads it by an index held to 0 .. 1024, 0x109365f) */
float D_16dd440[257];
float D_16dd850[257];
float D_16ddc60[1025];

/* derived name: the sine and the cosine of a circle's 64 steps, first and
 * last the same place. Inferred: the base asks for both at every step
 * (0x1bd9fc, 0x1bda10) and holds no store of them, so nothing reads them in
 * the whole program; the steps' counter is 64 bits wide (0x1bda15), so the
 * values were still stored by an index behind the file's own first pass over
 * its variables: a pair set by its assignment, not a plain float */
static Float2 circle[64];

/* the registered type of DebugGeometry (leaf_00204080.cpp) */
extern Type00503fb0 *D_57c9b08; /* derived name */

/* derived name: the queue of messages (func_00a2f210.cpp) */
extern AtomicRef0045c470<Object016bdb18> D_5827650;

extern Name D_59396fc; /* func_00c64800.cpp */

/* derived names: guarded statics (0x57c9c48 (guard 0x57c9c40), 0x57c9c58 (guard 0x57c9c50)), each registered with Name's destructor 0x1331800 */
inline const Name &debugGeometryName() /* derived name */
{
    static Name D_57c9c48("DebugGeometry", false);
    return D_57c9c48;
}

inline const Name &debugMeshName() /* derived name */
{
    static Name D_57c9c58("DebugMesh", false);
    return D_57c9c58;
}

/* derived names: the named bits of "flags": a guarded static table
 * (0x57c9b20, guard 0x57c9b18; vtable 0x16c7020, the destructor 0x1331ee0
 * registered with __cxa_atexit) */
inline Object016c7020 &flagsNames057c9b20() /* derived name */
{
    static Object016c7020 D_57c9b20;
    return D_57c9b20;
}

/* derived names: the registration of the class "DebugGeometry" under
 * "DebugMesh" (0x540 bytes), once, on the heap of the table's third owner
 * (the thread's heap switched and put back in line, as FUN_00d457d0): its one
 * field, "flags" at +0x100 (kind 0x1, on the table flagsNames), then the
 * registry's entry (0x1bd83d). One function for each registration: D117 */
inline void registerDebugGeometry() /* derived name */
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_57c9b08) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        Object016c7020 &flagsTable = flagsNames057c9b20();
        if (flagsTable.size() == 0) {
            flagsTable.set(Name("Refresh"), 0, 0, 0);
            flagsTable.set(Name("ZTest"), 1, 0, 0);
        }
        field.setNamed(0x1, 0x0, &flagsTable, Name("flags", false), 0x100);
        fields.push(field);
        fields.lock.unlock();
        D_57c9b08 = FUN_00cbb0e0(D_5945a38, debugGeometryName(), debugMeshName().index, 0x540,
                                 &fields, 0x100, FUN_00204080, FUN_00204250, 0, 0);
    }
    D_16dc090 = saved;
}

/* derived name: the game's start, once, before its loop: the resource
 * manager's two words and the look-up of names set (0x1bd05e, 0x1bd06c,
 * 0x1bd073), the tables of angles and roots worked out (0x1bd080 to
 * 0x1bd2df), then every class the game registers and every script function
 * (377 names of fields made in line, 126 calls of FUN_00c87e30, the last at
 * 0x1db843); it answers 1 (0x1db889). Its one argument goes to the manager.
 * Nothing calls it directly */
// NONMATCHING: a draft from the head: 0x1bd010 to 0x1be190, 4,480 bytes of 125,078; 899 of the base's 932
// instructions there aligned (registers masked, round 2358E). Left there: the frame's size, the argument kept in it
// (0x1bd02b), what is spilled, a count read through its kept address (0x1be0f2), and addresses the linker makes.
// Next: 0x1be190, FUN_00a1d2d0 called, then the thread's heap and the global at 0x57c9388 tested (0x1be1e5)
int FUN_001bd010(void *argument) /* derived name */
{
    /* read once for both words (0x1bd05a). They are untyped in its class:
     * the first is the function that takes a scene's root */
    Member05938c40_38 *resources = D_5938c40->unknown38;
    resources->unknown118[0] = reinterpret_cast<void *>(FUN_001bbc00);
    resources->unknown118[1] = argument;
    D_593a588 = FUN_002034c0;

    for (int i = 0; i < 257; ++i) {
        const float tangent = (i + 0.5f) / 256.0f;
        D_16dd440[i] = atanf(tangent) * 57.295776f;
        D_16dd850[i] = atanf(sqrtf(tangent)) * 57.295776f;
    }
    for (int i = 0; i < 1024; ++i)
        D_16ddc60[i] = sqrtf(i / 1024.0f);
    D_16ddc60[1024] = 1.0f;

    registerDebugGeometry();
    FUN_00c87e30(D_5938c40->functions, "DbgGeom_Command", FUN_00204e00, "");
    for (int i = 0; i < 64; ++i) {
        const float angle = i * (6.2831855f / 63.0f);
        circle[i] = Float2(sin(angle), cos(angle));
    }

    /* the debug geometries: the count of those made starts at 4498
     * (0x1bda23), then the list of them and the node they stand under */
    D_57c9b10 = 4498;
    D_57c9c60 = new DebugGeometries057c9c60;
    D_57c9c80.set(D_5945a38->object(Name("_debug_geometry_world"), D_5939080));
    FUN_00c55dd0(static_cast<Object016b85e0 *>(D_57c9c80.get()), D_5938c40->world.get(), 0);

    /* the queue of messages, with room for 128, linked under one name
     * (0x1bdbb5, 0x1bdca1) */
    D_5827650.set(FUN_00c63220(128));
    FUN_00c633b0(D_5938c40->links, D_59396fc, Name(), D_5827650);

    /* the heaps of the mesh sections (0x1bdca6) */
    if (!D_57c9f40.get()) {
        D_57c9f40.set(new Object016b8c00("mesh_section"));
        D_57c9f20.set(new Object016b8c00("mesh_section_before"));
        D_57c9f48.set(new Object016b8c00("mesh_section_after"));
        D_57c9f50.set(new Object016b8c00("mesh_section_nearest"));
    }

    /* a heap of 1 MiB for each job that can work on them at once (0x1be004).
     * The count is unsigned: it is asked for zero alone (0x1be019) */
    const unsigned jobs = D_5989c08->slot9();
    for (unsigned i = 0; i < jobs; ++i) {
        Object016b8bb0 *heap = new Object016b8bb0(String01331840("mesh_section_job_%0d", i).text);
        FUN_00c9e680(heap, D_57c9f40.get()->slot4(0x100000, 0x20, 1), 0x100000);
        FUN_0020d3d0(Ref00503fb0<Object016b8bb0>(heap));
    }
    return 1;
}
