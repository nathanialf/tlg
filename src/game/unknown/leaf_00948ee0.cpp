/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object0092cba0.h"
#include "tlg_game_object016b0f48.h"
#include "tlg_game_object016b8bb0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_ring016b0f48.h"
#include "tlg_math.h"

/* derived name: the reference the pointer at 0x5821088 is (func_009518b0.cpp):
 * the particles' heap, "particleAllocator", made by FUN_00949e10 */
extern AtomicRef0045c470<Owner05943280> D_5821088;

/* derived names: the names the links of the object at +0x88 are made under
 * (func_009518b0.cpp builds them from strings) */
extern Name D_5821040;
extern Name D_5821044;
extern Name D_5821048;
extern Name D_582104c;
extern Name D_5821050;
extern Name D_5821054;
extern Name D_5821058;
extern Name D_582105c;
extern Name D_5821060;
extern Name D_5821064;
extern Name D_5821068;
extern Name D_582106c;
extern Name D_5821078;
extern Name D_582107c;

/* derived names: the two script C functions FUN_00949e10 registers, "PutParticlePM"
 * (0x646 bytes, not written) and "SetParticleDtMultiple" (leaf_00948bf0.cpp) */
int FUN_009485a0(lua_State *state);
int FUN_00948bf0(lua_State *state);

/* FUN_00948c30: the members in order, the table's buckets and the held
 * reference cleared with one memset (0x948d61), then the vector set. */
Object016b0f48::Object016b0f48()
    : unknown2154(1), unknown2158(0), unknown21a8(0), unknown21b0(0), unknown21b4(0),
      unknown21b8(0), unknowna1d0(0), unknowna1d4(0)
{
    unknown2130.set(0.0f, 0.0f, 0.0f, 1.0f);
}

/* _ZN14Object016b0f48D1Ev (row FUN_00948ee0): the two particle globals
 * cleared in the script registry, the held object's links taken out of the
 * list at 0x59396d0 (as Object016acbe8::slot15, leaf_0076cd70.cpp) and the
 * reference emptied, the arrays emptied, the ring drained, the reference
 * at 0x5821088 emptied; then the members' destructors, last first. */
// NONMATCHING: written once from the base's order, its residual not worked: single-unit 3455 bytes against 3843 (the
// blocks of the arrays of elements with no destructor go back through FUN_00ebf3f0 there); not compared
Object016b0f48::~Object016b0f48()
{
    FUN_00c89a10(D_5938c40->functions, "PutParticlePM");
    FUN_00c89a10(D_5938c40->functions, "SetParticleDtMultiple");
    if (const Object016bdb18 *linked = linked88.get()) {
        if (linked->links.size() != 0) {
            Dispatcher00c644d0 *links = D_59396d0;
            for (int i = linked->links.size() - 1; i >= 0; --i) {
                const Link00c63970 &link = linked88.get()->links.at(i);
                for (unsigned n = link.count; n != 0; --n)
                    FUN_00c63970(links, link.first, link.second, linked88);
            }
        }
        linked88.clear();
    }
    references70.removeAll();
    references58.removeAll();
    references10.removeAll();
    nodes28.removeAll();
    objects40.removeAll();
    references2178.removeAll();
    references2160.removeAll();
    objects2190.removeAll();
    ring.clear();
    D_5821088.clear();
}

/* FUN_00949e10 (called by FUN_001bd010 on the object it made): the object
 * that holds the links made for 1024 and linked under the fourteen names,
 * each with an empty second name made for the call (14 slots, -0x38 to
 * -0xa0, each set to 0 before its call; nothing released after), the array of scene nodes set to 2048
 * empty references, +0x2154 set, the particles' heap of 64 MiB made over a
 * block of the first heap and named "particleAllocator", then the two
 * script functions registered; true */
int Object016b0f48::initialize()
{
    linked88.set(FUN_00c63220(0x400));
    FUN_00c633b0(D_59396d0, D_5821040, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821044, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821048, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_582104c, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821050, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821054, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821058, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_582105c, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821060, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821064, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821068, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_582106c, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_5821078, Name(), linked88);
    FUN_00c633b0(D_59396d0, D_582107c, Name(), linked88);
    nodes28.setSize(0x800);
    unknown2154 = 1;
    void *block = D_5943280[0].get()->slot4(0x4000000, 0x20, 1);
    Object016b8bb0 *heap = new Object016b8bb0("particleAllocator");
    FUN_00c9e680(heap, block, 0x4000000);
    D_5821088.set(heap);
    Object016b89c8 *functions = D_5938c40->functions;
    FUN_00c87e30(functions, "PutParticlePM", FUN_009485a0, 0);
    FUN_00c87e30(functions, "SetParticleDtMultiple", FUN_00948bf0, 0);
    return 1;
}
