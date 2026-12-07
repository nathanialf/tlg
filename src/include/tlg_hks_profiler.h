/* src/include/tlg_hks_profiler.h: Havok Script's profiler as the bytes
 * read it (hksProfiler.cpp, the file its assertions name): its writer and
 * buffer (moved from leaf_00dcaee0.cpp) and the user events' begin and end
 * (FUN_00de5050, FUN_00de5260). */
#ifndef TLG_HKS_PROFILER_H
#define TLG_HKS_PROFILER_H

#include "tlg_hks.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* The profiler's source, as its assertions pass it (`__FILE__` in
 * hksProfiler.cpp, which defines hks_beginuserevent). derived name. */
#define HKS_PROFILER_FILE                                                                          \
    "D:\\trico\\engine\\anzu\\external\\havok\\HavokScriptVM-2013.3.0\\build/../source/"           \
    "virtualMachine/Profile/hksProfiler.cpp"

/* derived names: four bytes of a value in the other order, in the type of
 * the value given, and a 64-bit value swapped as its two halves: the low
 * half as a u32 (a 32-bit `bswap` in the base), the high half as the
 * shifted 64-bit value (shifts and masks in the base) */
#define SWAP32(v)                                                                                  \
    ((((v) >> 24) & 0xff) | (((v) >> 8) & 0xff00) | (((v) << 8) & 0xff0000) |                      \
     (((v) << 24) & 0xff000000))

inline u8 swapBytes(u8 v) /* derived name */
{
    return v;
}

/* two bytes swapped (`movbe word` at 0x13bcd96) */
inline u16 swapBytes(u16 v) /* derived name */
{
    return u16((v >> 8) | (v << 8));
}

inline u32 swapBytes(u32 v) /* derived name */
{
    return SWAP32(v);
}

inline u64 swapBytes(u64 v) /* derived name */
{
    return SWAP32(v >> 32) | (u64(SWAP32(u32(v))) << 32);
}

/* derived names: the connection a full buffer is sent on (FUN_00dca5c0):
 * its state at +0x10, 4 when it is open, and slot 3 sending the bytes */
class Connection00dca5c0 /* derived name */
{
  public:
    virtual void slot0();                        /* derived name; not traced */
    virtual void slot1();                        /* derived name; not traced */
    virtual void slot2();                        /* derived name; not traced */
    virtual void send(u64 size, const u8 *data); /* derived name: slot 3 */

    u8 unknown8[0x8];
    int state; /* +0x10 */
};

/* derived names: what a buffer belongs to, its connection at +0x570 */
struct Owner00dca5c0 { /* derived name */
    u8 unknown0[0x570];
    Connection00dca5c0 *connection; /* +0x570 */
};

/* derived names: an output buffer of 0x3fe00 bytes: what it belongs to at
 * +0x8, its bytes at +0xc10 (a header of 0x18 bytes first, FUN_00dca5c0),
 * the count written at +0xc20 and at +0xc28 a flag set once a write would
 * pass the end (each write still made); values are written big-endian,
 * their bytes swapped after the test */
struct Buffer00dcaee0 { /* derived name */
    u8 unknown0[0x8];
    Owner00dca5c0 *owner; /* +0x8 */
    u8 unknown10[0xc00];
    u8 *data; /* +0xc10 */
    u8 unknownc18[0x8];
    u64 size; /* +0xc20 */
    int full; /* +0xc28 */

    template <class T> void write(T value) /* derived name */
    {
        if (size + sizeof(T) > 0x3fe00)
            full = 1;
        *reinterpret_cast<T *>(data + size) = swapBytes(value);
        size += sizeof(T);
    }
};

/* derived names: the writer: the state its records were last made for at
 * +0x8 (a record of tag 6 precedes those of another state), the time of its
 * last record (the time stamp counter) at +0x18, its buffer at +0x28, and
 * from +0x30 a count of the records of each tag (the tags reach 0x31; their
 * number is not traced) */
struct Writer00dcaee0 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
    lua_State
        *mainState;   /* +0x10, the state a flush is timed on without one given (FUN_00dca5c0) */
    u64 time;         /* +0x18 */
    int flushedCount; /* +0x20, counts[0x28] as it was at the last flush (FUN_00dca5c0) */
    u8 unknown24[0x4];
    Buffer00dcaee0 *buffer; /* +0x28 */
    int counts[0x32]; /* +0x30: indexed by the tag, zero-extended (`mov eax, r14d` at 0x13bcd33) */
};

void FUN_013bcc20(Writer00dcaee0 *writer, unsigned tag); /* derived name */
void FUN_00dca5c0(Writer00dcaee0 *writer, lua_State *s); /* derived name */

/* derived name: a record of tag 6 with the state (its address,
 * big-endian) when the writer's last records were another state's; the
 * state kept as the writer's (FUN_00dca840, FUN_00dcad50) */
inline void writeState(Writer00dcaee0 *writer, lua_State *s)
{
    if (writer->state == s)
        return;
    FUN_013bcc20(writer, 6);
    writer->buffer->write(reinterpret_cast<u64>(s));
    writer->state = s;
}

/* derived name: a record of a user event's begin (tag 0x30) or end (0x31):
 * FUN_013bcc20 starts it, then the event's index as a byte; a buffer that
 * came out full is handed to FUN_00dca5c0 */
inline void writeDurationEvent(Writer00dcaee0 *writer, int tag, int id)
{
    FUN_013bcc20(writer, tag);
    writer->buffer->write(u8(id));
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
}

/* derived name: a record of a user event fired (tag 0x2f): FUN_013bcc20
 * starts it, then the event's index as a byte and its value as a double
 * (the float widened, big-endian; 0 for a single-shot event); a buffer that came out full is
 * handed to FUN_00dca5c0 */
inline void writeUserEvent(Writer00dcaee0 *writer, int id, float value)
{
    FUN_013bcc20(writer, 0x2f);
    writer->buffer->write(u8(id));

    union {
        double number;
        u64 bits;
    } data;

    data.number = value;
    writer->buffer->write(data.bits);
    if (writer->buffer->full)
        FUN_00dca5c0(writer, 0);
}

/* hks_fireuserevent (the name from its assertion message; its home
 * hksProfiler.cpp, no copy of it in the executable): the debugger's
 * single-shot event of the index fired and, with a profiler, recorded
 * (FUN_00de4c30) */
inline void hks_fireuserevent(lua_State *s, int id)
{
    HksUserEvent *uec =
        static_cast<HksNetworkDebugger *>(s->global->debugger->user)->GetUserEvent(id);
    if (!(uec)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x341f3541, "uec", "hks_fireuserevent", "No such event", HKS_PROFILER_FILE, 814);
        __builtin_trap();
    }
    if (!(uec->m_type == 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x3521fac2, "uec->m_type == HKS_PROFILE_SINGLE_SHOT_EVT", "hks_fireuserevent",
               "Event must be a single-shot event.", HKS_PROFILER_FILE, 815);
        __builtin_trap();
    }
    if (Writer00dcaee0 *profiler = s->global->profiler)
        writeUserEvent(profiler, id, 0.0f);
}

/* hks_fireuserevent (the name from its assertion message), its value
 * event's form: the event of the index fired with the value and, with a
 * profiler, recorded (FUN_00de4c30) */
inline void hks_fireuserevent(lua_State *s, int id, float value)
{
    HksUserEvent *uec =
        static_cast<HksNetworkDebugger *>(s->global->debugger->user)->GetUserEvent(id);
    if (!(uec)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x341f3543, "uec", "hks_fireuserevent", "No such event", HKS_PROFILER_FILE, 829);
        __builtin_trap();
    }
    if (!(uec->m_type == 1)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x3521fac4, "uec->m_type == HKS_PROFILE_VALUE_EVT", "hks_fireuserevent",
               "Event has wrong type", HKS_PROFILER_FILE, 830);
        __builtin_trap();
    }
    if (Writer00dcaee0 *profiler = s->global->profiler)
        writeUserEvent(profiler, id, value);
}

/* hks_beginuserevent (the name from its assertion message; its home
 * hksProfiler.cpp, no copy of it in the executable): the debugger's
 * duration event of the index made active and, with a profiler, its begin
 * recorded (FUN_00de5050) */
inline void hks_beginuserevent(lua_State *s, int id)
{
    HksUserEvent *uec =
        static_cast<HksNetworkDebugger *>(s->global->debugger->user)->GetUserEvent(id);
    if (!(uec)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x341f354b, "uec", "hks_beginuserevent", "No such event", HKS_PROFILER_FILE, 844);
        __builtin_trap();
    }
    if (!(uec->m_type == 2)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x3521faca, "uec->m_type == HKS_PROFILE_DURATION_EVT", "hks_beginuserevent",
               "Event must be a duration event", HKS_PROFILER_FILE, 845);
        __builtin_trap();
    }
    if (!(!uec->m_durationEventActive)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x3521facb, "!uec->m_durationEventActive", "hks_beginuserevent",
               "The event is already active.", HKS_PROFILER_FILE, 846);
        __builtin_trap();
    }
    uec->m_durationEventActive = true;
    if (Writer00dcaee0 *profiler = s->global->profiler)
        writeDurationEvent(profiler, 0x30, id);
}

/* hks_enduserevent (the name from its assertion message; its home
 * hksProfiler.cpp, no copy of it in the executable): the debugger's active
 * duration event of the index ended and, with a profiler, its end recorded
 * (FUN_00de5260) */
inline void hks_enduserevent(lua_State *s, int id)
{
    HksUserEvent *uec =
        static_cast<HksNetworkDebugger *>(s->global->debugger->user)->GetUserEvent(id);
    if (!(uec)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x341f354c, "uec", "hks_enduserevent", "No such event", HKS_PROFILER_FILE, 861);
        __builtin_trap();
    }
    if (!(uec->m_type == 2)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x3521facd, "uec->m_type == HKS_PROFILE_DURATION_EVT", "hks_enduserevent",
               "Event must be a duration event", HKS_PROFILER_FILE, 862);
        __builtin_trap();
    }
    if (!(uec->m_durationEventActive)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0x3521face, "uec->m_durationEventActive", "hks_enduserevent",
               "The event is not active", HKS_PROFILER_FILE, 863);
        __builtin_trap();
    }
    uec->m_durationEventActive = false;
    if (Writer00dcaee0 *profiler = s->global->profiler)
        writeDurationEvent(profiler, 0x31, id);
}

#endif
