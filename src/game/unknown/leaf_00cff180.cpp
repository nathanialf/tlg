/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object00cffd30.h"
#include "tlg_sce_pad.h"

/* The imports FUN_00cff180 calls, named from their NIDs
 * (config/imports.base.txt). */
extern "C" {
int sceUserServiceInitialize(const void *parameters);
int sceSaveDataInitialize3(const void *parameters);
/* derived name: the import at 0x14b1898, whose NID has no verified name:
 * called with the address of 8 bytes of the frame that the function
 * neither sets nor reads (0xcff302, 0xcff3e1) */
void FUN_014b1898(unsigned long *value);
}

/* FUN_00cff180, slot 17 of the game object's vtable (address point
 * 0x16b9cc0): the two blocks of direct memory allocated and mapped, the
 * modules "render_dev", "havok", "sndx" and the game's opened and their
 * objects created, the user, pad and save libraries started, then the
 * object's slots 5 and 24 and the base's set-up (FUN_00c32940) */
// NONMATCHING: 46/331 at the base's instruction count, 1293 B against 1393 (1732E, two compiles).
// What remains, in the function's order: (1) the memory part's shape: the base has the two
// lengths' statements once per failing step (the first allocation's own copy at 0xcff3b4, the
// second allocation's and the first mapping's shared at 0xcff395 with sceKernelIsNeoMode's call
// hoisted above each `js`, 0xcff3dd shared by both) and no second test of the result on those
// paths; here one merged tail keeps the result in ebx and tests it again; (2) the base keeps a
// module function's pointer in the frame (`mov [rbp-0x40]`, `call [rbp-0x40]`) and `this` at
// -0x48 with the result's zero in r15; here the pointer is in r12 (frame 0x18 against 0x28).
// Not a row before: the vtable at 0x16b7e90 has no name in config/vtables*.txt (Object016b7ea0's
// reference cannot be placed), the import at 0x14b1898 has no verified name, and the record at
// +0xe8 has two other views in the tree. FUN_00cb57e0 is a plain call here: as an inline
// function of the header it is in line at all four sites (measured: 1944 B, no call left).
int Object013b3a80::slot17()
{
    static Object00cffd30 D_5946d88;
    int result;
    {
        unsigned long value;
        result =
            sceKernelAllocateDirectMemory(0, sceKernelGetDirectMemorySize(),
                                          Object00cffd30::size0(), 0x200000, 0, &D_5946d88.start0);
        if (result >= 0) {
            result = sceKernelAllocateDirectMemory(0, sceKernelGetDirectMemorySize(),
                                                   Object00cffd30::size1(), 0x200000, 3,
                                                   &D_5946d88.start8);
            if (result >= 0) {
                result = sceKernelMapDirectMemory(&D_5946d88.address10, Object00cffd30::size0(),
                                                  0x33, 0x80, D_5946d88.start0, 0x200000);
                if (result >= 0)
                    result = sceKernelMapDirectMemory(&D_5946d88.address18, Object00cffd30::size1(),
                                                      0x33, 0x80, D_5946d88.start8, 0x200000);
            }
        }
        D_5946d88.length20 = Object00cffd30::size0();
        D_5946d88.length28 = Object00cffd30::size1();
        FUN_014b1898(&value);
    }
    if (result < 0) {
        D_5946d88.release();
        return 0;
    }

    renderModule = FUN_00cb57e0("render_dev");
    if (!renderModule)
        return 0;
    unknown48 = ((Holder0139d9f0 * (*)()) moduleFunction(renderModule, "CreateRenderer"))();
    if (!unknown48)
        return 0;

    physicsModule = FUN_00cb57e0("havok");
    if (!physicsModule)
        return 0;
    queue = ((CommandQueue05938c40 * (*)()) moduleFunction(physicsModule, "CreatePhysics"))();
    if (!queue)
        return 0;

    soundModule = FUN_00cb57e0("sndx");
    if (soundModule)
        sound = ((Object016ba8e0 * (*)()) moduleFunction(soundModule, "CreateSoundManager"))();
    if (!sound)
        sound = new Object016ba8e0;

    const Name &name =
        unknowne8->moduleName.index ? unknowne8->moduleName : unknowne8->defaultModuleName;
    gameModule = FUN_00cb57e0(name.string());
    if (gameModule)
        game = ((Object016b7ea0 * (*)()) moduleFunction(gameModule, "CreateGame"))();
    else
        game = new Object016b7ea0;
    if (!game)
        return 0;

    if (sceUserServiceInitialize(0) < 0)
        return 0;
    if (scePadInit() != 0)
        return 0;
    if (sceSaveDataInitialize3(0) < 0)
        return 0;
    slot5();
    slot24();
    return Object00c324b0::slot17() != 0;
}
