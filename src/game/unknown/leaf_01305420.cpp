/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

#include "tlg_game_jsunknown.h"
#include "tlg_game_object05adaaa8.h"
#include "tlg_game_object0130acb0.h"
#include "tlg_game_jsrasterizerstate.h"

/* The device's source file, as the report names it (0x15cc515). */
#define JS_DEVICE_CPP                                                                              \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsDevice.cpp" /* derived name */

/* derived names: six objects of the render the device's creator makes; the
 * device's destructor drops them */
extern JsUnknown *D_5adaab0;
extern JsUnknown *D_5adaab8;
extern JsUnknown *D_5adaac0;
extern JsUnknown *D_5adaac8;
extern JsUnknown *D_5adaad0;
extern JsUnknown *D_5adaad8;

/* derived name: a reference dropped where there is one, the pointer left */
template <class T> static inline void releaseObject(T *object)
{
    if (object)
        object->Release();
}

/* the device's own objects and the render's dropped, the objects waiting in
 * the delete list deleted, the blocks given back, the counts of children and
 * blocks printed; the device no longer the render's */
JsDevice::~JsDevice()
{
    if (volatileMemory->memory())
        DeallocateGarlicMemory(volatileMemory->memory());
    releaseObject(defaultRasterizerState);
    releaseObject(unknown30280[0]);
    releaseObject(unknown30280[1]);
    releaseObject(unknown30250[0]);
    releaseObject(unknown30250[1]);
    releaseObject(unknown30250[2]);
    D_5adaab0->Release();
    D_5adaab8->Release();
    D_5adaac0->Release();
    D_5adaac8->Release();
    D_5adaad0->Release();
    D_5adaad8->Release();
    releaseObject(unknown30280[2]);
    releaseObject(unknown30280[3]);

    if (m_deleteObjectCount != 0) {
        m_mutex.Lock();
        for (u32 i = 0; i < m_deleteObjectCount; i++) {
            if (m_deleteObjects[i]->isReleased())
                delete m_deleteObjects[i];
        }
        m_deleteObjectCount = 0;
        m_mutex.Unlock();
    }

    if (unknown302c8)
        DeallocateGarlicMemory(unknown302c8);
    unknown302c8 = nullptr;
    if (unknown302d0)
        DeallocateGarlicMemory(unknown302d0);
    unknown302d0 = nullptr;
    if (unknown302a8)
        DeallocateGarlicMemory(unknown302a8);
    unknown302a8 = nullptr;
    if (unknown302b0)
        DeallocateOnionMemory(unknown302b0);
    unknown302b0 = nullptr;

    printf("m_childCount %ld\n", m_childCount);
    printf("m_garlicAllocateCount %ld\n", m_garlicAllocateCount);
    printf("m_garlicDeallocateCount %ld\n", m_garlicDeallocateCount);
    printf("m_onionAllocateCount %ld\n", m_onionAllocateCount);
    printf("m_onionDeallocateCount %ld\n", m_onionDeallocateCount);

    /* the report's text is `JsDeviceChild::m_pDevice == this`: the global is
     * that class's static member */
    if (D_5adaaa8 != this) {
        AnzuAssertFailed(JS_DEVICE_CPP, 228, __FUNCTION__, "JsDeviceChild::m_pDevice == this");
        __builtin_debugtrap();
    }
    D_5adaaa8 = nullptr;
}
