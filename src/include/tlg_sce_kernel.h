/* The Sony kernel functions the executable imports, declared here because the
 * build is freestanding (-nostdinc). Each name is the import's verified NID
 * name (tools/nid_names.py), reached through its PLT stub; the parameter
 * types are read from the calls in the base. */
#ifndef TLG_SCE_KERNEL_H
#define TLG_SCE_KERNEL_H

struct SceKernelSemaObject;                           /* derived name */
typedef SceKernelSemaObject *SceKernelSema;           /* derived name: an 8-byte handle */
struct SceKernelEventFlagObject;                      /* derived name */
typedef SceKernelEventFlagObject *SceKernelEventFlag; /* derived name: an 8-byte handle */

/* The POSIX mutex of the kernel library: a handle, as FreeBSD's
 * pthread_mutex_t is a pointer to the library's own record (the critical
 * section's 16 bytes hold it and an int). */
struct SceKernelEqueueObject; /* derived name */
typedef SceKernelEqueueObject
    *SceKernelEqueue; /* derived name: an 8-byte handle (`mov r12, [rax]` at 0x218941) */
typedef unsigned int SceKernelUseconds;

/* a time in seconds and nanoseconds (0x218929: 0 and 100000 stored as two qwords) */
struct SceKernelTimespec {
    long tv_sec;
    long tv_nsec;
};

/* an event a queue returns, 32 bytes (0x21897b: its address `[rbp-0x68]`, the next local at -0x44); its
 * fields are not read by the code written so far */
struct SceKernelEvent {
    unsigned long ident;
    short filter;
    unsigned short flags;
    unsigned int fflags;
    long data;
    void *udata;
};

struct pthread_mutex;
typedef pthread_mutex *pthread_mutex_t;

/* A mutex's attributes: a handle, as FreeBSD's pthread_mutexattr_t is (the
 * critical section's constructor keeps one on its stack, 0x184f). */
struct pthread_mutex_attr;
typedef pthread_mutex_attr *pthread_mutexattr_t;

/* FreeBSD's recursive mutex type (the critical section's settype passes 2,
 * 0x188e). */
#define PTHREAD_MUTEX_RECURSIVE 2

/* A thread of the kernel library: a handle (hkThread keeps one, 0x104c0). */
struct pthread;
typedef pthread *pthread_t;

/* A thread's attributes: a handle, as FreeBSD's pthread_attr_t is. */
struct pthread_attr;
typedef pthread_attr *pthread_attr_t;

/* A read-write lock of the kernel library: a handle, as FreeBSD's
 * pthread_rwlock_t is (0x1393750 passes the address of the one at +0x8). */
struct pthread_rwlock;
typedef pthread_rwlock *pthread_rwlock_t;

/* A read-write lock's attributes: a handle, as FreeBSD's pthread_rwlockattr_t
 * is (0xb33e00 makes one on its stack around the lock's creation). */
struct pthread_rwlockattr;
typedef pthread_rwlockattr *pthread_rwlockattr_t;

/* A condition variable of the kernel library: a handle, as FreeBSD's
 * pthread_cond_t is (the render's condition variable keeps one at +0x0,
 * 0x139ded0). */
struct pthread_cond;
typedef pthread_cond *pthread_cond_t;

/* A condition variable's attribute: a handle, as FreeBSD's
 * pthread_condattr_t is (0xd684fb passes the address of an 8-byte slot). */
struct pthread_condattr;
typedef pthread_condattr *pthread_condattr_t;

/* A thread's scheduling parameter: its priority (CreateDevice passes 0x100,
 * 0xb8c341). */
struct SceKernelSchedParam {
    int sched_priority;
};

/* FreeBSD's pthread.h: a joinable thread, and the scheduling the attributes
 * give rather than inherit (CreateDevice passes 0 for both, 0xb8c35b). */
#define PTHREAD_CREATE_JOINABLE 0
#define PTHREAD_EXPLICIT_SCHED 0

/* The SDK's success value, which the render's checks compare with by name
 * ("rc == SCE_OK", 0x15cefe8). */
#define SCE_OK 0

extern "C" {
int pthread_mutex_destroy(pthread_mutex_t *mutex);
int pthread_mutex_init(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr);
int pthread_mutexattr_init(pthread_mutexattr_t *attr);
int pthread_mutexattr_settype(pthread_mutexattr_t *attr, int type);
int pthread_mutexattr_destroy(pthread_mutexattr_t *attr);
int pthread_mutex_lock(pthread_mutex_t *mutex);
int pthread_mutex_trylock(pthread_mutex_t *mutex);
int pthread_mutex_unlock(pthread_mutex_t *mutex);
int pthread_join(pthread_t thread, void **valuePtr);
int pthread_attr_init(pthread_attr_t *attr);
int pthread_attr_destroy(pthread_attr_t *attr);
int pthread_attr_setdetachstate(pthread_attr_t *attr, int detachState);
int pthread_attr_setstacksize(pthread_attr_t *attr, unsigned long stackSize);
/* FreeBSD's pthread_create with the new thread's name. */
int pthread_create_name_np(pthread_t *thread, const pthread_attr_t *attr,
                           void *(*startRoutine)(void *), void *arg, const char *name);
int sceKernelCreateSema(SceKernelSema *sema, const char *name, unsigned int attr, int initCount,
                        int maxCount, const void *option);
int sceKernelDeleteSema(SceKernelSema sema);
int sceKernelDeleteEventFlag(SceKernelEventFlag ef);
/* Sets bits of an event flag (FUN_00f16450 sets bit 0). */
int sceKernelSetEventFlag(SceKernelEventFlag ef, unsigned long bitPattern);
/* Waits for bits of an event flag (FUN_00ecc810 passes bit 0 and the mode 0x11). */
int sceKernelWaitEventFlag(SceKernelEventFlag ef, unsigned long bitPattern, unsigned int waitMode,
                           unsigned long *resultPattern, unsigned int *timeout);
/* A direct-memory range given back: its start (an offset, not an address)
 * and its length (0xcffd45). */
int sceKernelReleaseDirectMemory(long start, unsigned long len);
/* A flexible-memory range given back: its address and its length (the NID
 * verified as "sceKernelReleaseFlexibleMemory"; FUN_001b0020). */
int sceKernelReleaseFlexibleMemory(void *addr, unsigned long len);
int sceKernelAddHRTimerEvent(SceKernelEqueue eq, int id, SceKernelTimespec *ts, void *udata);
int sceKernelWaitEqueue(SceKernelEqueue eq, SceKernelEvent *ev, int num, int *out,
                        SceKernelUseconds *timeout);
int sceKernelUsleep(SceKernelUseconds microseconds);
int sceKernelWaitSema(SceKernelSema sema, int needCount, unsigned int *timeout);
int sceKernelSignalSema(SceKernelSema sema, int signalCount);
int scePthreadMutexDestroy(pthread_mutex_t *mutex);
int scePthreadMutexInit(pthread_mutex_t *mutex, const pthread_mutexattr_t *attr, const char *name);
int scePthreadMutexattrInit(pthread_mutexattr_t *attr);
int scePthreadMutexattrDestroy(pthread_mutexattr_t *attr);
int scePthreadMutexattrSettype(pthread_mutexattr_t *attr, int type);
int scePthreadMutexattrSetprotocol(pthread_mutexattr_t *attr, int protocol);
int scePthreadCondDestroy(pthread_cond_t *cond);
int scePthreadCondInit(pthread_cond_t *cond, const pthread_condattr_t *attr, const char *name);
int scePthreadCondattrInit(pthread_condattr_t *attr);
int scePthreadCondattrDestroy(pthread_condattr_t *attr);
int scePthreadCondBroadcast(pthread_cond_t *cond);
int scePthreadCondSignal(pthread_cond_t *cond);
int scePthreadCondWait(pthread_cond_t *cond, pthread_mutex_t *mutex);
int scePthreadAttrInit(pthread_attr_t *attr);
int scePthreadAttrDestroy(pthread_attr_t *attr);
int scePthreadAttrSetdetachstate(pthread_attr_t *attr, int detachState);
int scePthreadAttrSetinheritsched(pthread_attr_t *attr, int inheritSched);
int scePthreadAttrSetschedparam(pthread_attr_t *attr, const SceKernelSchedParam *param);
int scePthreadAttrSetstacksize(pthread_attr_t *attr, unsigned long stackSize);
int scePthreadAttrSetaffinity(pthread_attr_t *attr, unsigned long mask);
int scePthreadCreate(pthread_t *thread, const pthread_attr_t *attr, void *(*entry)(void *),
                     void *arg, const char *name);
/* Waits for a thread to end (FUN_00f16450 passes no place for its value). */
int scePthreadJoin(pthread_t thread, void **value);
int scePthreadMutexLock(pthread_mutex_t *mutex);
int scePthreadMutexUnlock(pthread_mutex_t *mutex);
int scePthreadRwlockattrInit(pthread_rwlockattr_t *attr);
int scePthreadRwlockattrDestroy(pthread_rwlockattr_t *attr);
/* The lock made with its attributes and a name (0xb33e00). */
int scePthreadRwlockInit(pthread_rwlock_t *rwlock, const pthread_rwlockattr_t *attr,
                         const char *name);
int scePthreadRwlockDestroy(pthread_rwlock_t *rwlock);
int scePthreadRwlockRdlock(pthread_rwlock_t *rwlock);
int scePthreadRwlockUnlock(pthread_rwlock_t *rwlock);
int scePthreadRwlockWrlock(pthread_rwlock_t *rwlock);
void scePthreadYield(void);
unsigned long sceKernelGetProcessTime(void); /* microseconds since the process began */
pthread_t scePthreadSelf(void); /* the calling thread (0x69d42f compares it with a lock's owner) */
/* A thread's event queue made and destroyed, and the calling thread ended
 * (FUN_00d6db10, the entry of the game's threads). */
int sceKernelCreateEqueue(SceKernelEqueue *eq, const char *name);
int sceKernelDeleteEqueue(SceKernelEqueue eq);
[[noreturn]] void scePthreadExit(void *value);
}

#endif
