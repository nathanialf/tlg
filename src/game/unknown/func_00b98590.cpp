/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* The render library's utilities as this unit includes them, from props
 * (0x15b8147, 0x15b8188). */
#define RENDER_UTIL_DIR /* derived name */                                                         \
    "D:\\trico\\engine\\anzu\\engine_src\\props\\..\\render/ps4/util/"

#include "tlg_game_module00cb57e0.h"
#include "tlg_game_object016d0228.h"
#include "tlg_game_render_mutex.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00b98590 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then the file's module
 * (tlg_game_module00cb57e0.h) under the name at 0x15b5857 ("render_dev")
 * with the table of one named function at 0x16b71d0, the object at
 * 0x58b5ff8, the two pairs of a mutex and a condition variable by which the
 * render thread is handed its requests (FUN_00b91220, FUN_00b96ef0), each
 * registered with its destructor (0x139ddf0, 0x139ded0), and the renderer's
 * owner. The two objects' vptrs are stored at run time (0xb9871d, 0xb9877b);
 * their empty destructors are not registered. */

extern const char D_15b5857[11];

/* derived name: the table of the module's named functions */
extern const ModuleFunction00cb57e0 D_16b71d0[1];

/* derived names: the class of the vtable at 0x16b71e0, three slots: the
 * destructor, which does nothing (0xb997b0, 0xb997c0), and FUN_00b99790,
 * which hands its argument on to the member at +0x48 of the object at
 * 0x5938c40 (leaf_00b997b0.cpp, leaf_00b99790.cpp) */
class Object016b71e0 /* derived name */
{
  public:
    Object016b71e0() {}

    virtual ~Object016b71e0() {}

    virtual void FUN_00b99790(void *argument);
};

Module00cb57e0 D_58b5fd0(D_15b5857, D_16b71d0, 1); /* derived name: the file's module */
Object016b71e0 D_58b5ff8;                          /* derived name; handed on at 0xb8e59d */

/* derived names: the requests' mutex and condition variable (leaf_00b91220.cpp) */
Mutex D_58b6000;
ConditionVariable D_58b6010;

/* derived names: the answers' (leaf_00b96ef0.cpp) */
Mutex D_58b6020;
ConditionVariable D_58b6030;

Object016d0228 D_5835fc0; /* derived name: the renderer's owner (func_00b8a480.cpp) */
