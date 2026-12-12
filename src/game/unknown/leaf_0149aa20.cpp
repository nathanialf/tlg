/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* The render library's utilities as this unit includes them (0x15cefab,
 * 0x15ce370). */
#define RENDER_UTIL_DIR /* derived name */ "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4/util/"

#include "tlg_game_render_mutex.h"

extern "C" int sceGnmAddEqEvent(SceKernelEqueue queue, int id, void *data);

/* derived name: the static object at 0x5adac98 (made by FUN_01323040, this
 * unit's initializer, which registers its destructor with __cxa_atexit at
 * 0x13235fa): the end-of-pipeline event queue, two mutexes and two
 * condition variables, destroyed in reverse order. The members' names are
 * the ones their Create calls give ("submitWait:m_mutexRequest" and the
 * rest); the queue's is derived from its own ("EOP QUEUE"). */
class Object0149aa20 /* derived name */
{
  public:
    Object0149aa20()
    {
        sceKernelCreateEqueue(&m_eopQueue, "EOP QUEUE");
        sceGnmAddEqEvent(m_eopQueue, 0x40, 0);
        m_mutexRequest.Create("submitWait:m_mutexRequest");
        m_mutexSubmitDone.Create("submitWait:m_mutexSubmitDone");
        m_condRequest.Create("submitWait:m_condRequest");
        m_condSubmitDone.Create("submitWait:m_condSubmitDone");
        unknown8 = true;
        unknown50 = 0;
        unknown58 = 0;
    }

    ~Object0149aa20();

  private:
    SceKernelEqueue m_eopQueue;         /* derived name; +0x0 */
    bool unknown8;                      /* +0x8: set once the rest is made */
    Mutex m_mutexRequest;               /* +0x10 */
    Mutex m_mutexSubmitDone;            /* +0x20 */
    ConditionVariable m_condRequest;    /* +0x30 */
    ConditionVariable m_condSubmitDone; /* +0x40 */
    /* +0x50 and +0x58: two counts the render thread and the submit thread
     * share: volatile, as FUN_00b97280 changes them only under a lock
     * prefix (`lock inc` at 0xb97e60, `lock dec` at 0xb975e8) and the
     * initializer stores each zero by itself (0x13235bb, 0x13235c6) */
    volatile u64 unknown50; /* +0x50 */
    volatile u64 unknown58; /* +0x58 */
};

Object0149aa20::~Object0149aa20() {}

Object0149aa20 D_5adac98;
