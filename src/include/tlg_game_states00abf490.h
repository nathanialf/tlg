/* src/include/tlg_game_states00abf490.h: the soldier AI modes
 * Object00abf490's constructor makes (0xabf490; game region;
 * docs/TARGETS.md), one class per vtable, over State00abf750: each its kind
 * and its fields to the size operator new is given, traced where a slot stores them. Every
 * name here is derived. */
#ifndef TLG_GAME_STATES00ABF490_H
#define TLG_GAME_STATES00ABF490_H

#include "tlg_game_node.h"
#include "tlg_game_object00abf490.h"

struct Entry0582ba10; /* tlg_game_object016b3730.h */

/* the vtable at 0x16b3730, kind 0, "AIMODE_SOL_Init" (slot 3, 0xac7410); 0x30 bytes */
class Object016b3730 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b3730(Object00abf490 *holder) : State00abf750(holder, 0)
    {
        unknown20 = -1.0f;
        unknown24 = 0;
        entry = 0;
        unknown28 = false;
    }

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

  private:
    const Entry0582ba10 *entry; /* +0x18: tlg_game_object016b3730.h */
    float unknown20;            /* +0x20 */
    int unknown24;              /* +0x24 */
    bool unknown28;             /* +0x28 */
};

static_assert(sizeof(Object016b3730) == 0x30, "Object016b3730");

/* the vtable at 0x16b3960, kind 1; 0x18 bytes */
class Object016b3960 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b3960(Object00abf490 *holder) : State00abf750(holder, 1) {}

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);
};

static_assert(sizeof(Object016b3960) == 0x18, "Object016b3960");

/* the vtable at 0x16b3780, kind 2; 0x20 bytes */
class Object016b3780 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b3780(Object00abf490 *holder) : State00abf750(holder, 2) {}

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

  private:
    int unknown18; /* +0x18: cleared by slot 5 (0xac7c7a) */
};

static_assert(sizeof(Object016b3780) == 0x20, "Object016b3780");

/* the vtable at 0x16b37d0, kind 3; 0x28 bytes */
class Object016b37d0 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b37d0(Object00abf490 *holder)
        : State00abf750(holder, 3), unknown18(false), unknown1c(0)
    {
    }

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot4();
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

  private:
    bool unknown18; /* +0x18 */
    int unknown1c;  /* +0x1c */
    int unknown20;  /* +0x20: -1 from slot 5 (leaf_00ac80e0.cpp) */
};

static_assert(sizeof(Object016b37d0) == 0x28, "Object016b37d0");

/* the vtable at 0x16b3820, kind 4; 0x18 bytes */
class Object016b3820 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b3820(Object00abf490 *holder) : State00abf750(holder, 4) {}

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);
};

static_assert(sizeof(Object016b3820) == 0x18, "Object016b3820");

/* the vtable at 0x16b3640, kind 5; 0x20 bytes */
class Object016b3640 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b3640(Object00abf490 *holder) : State00abf750(holder, 5) {}

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

  private:
    float unknown18; /* +0x18: -1.0f from slot 5 (0xac2341) */
    bool unknown1c;  /* +0x1c */
    bool unknown1d;  /* +0x1d */
    bool unknown1e;  /* +0x1e */
};

static_assert(sizeof(Object016b3640) == 0x20, "Object016b3640");

/* the vtable at 0x16b35a0, kind 6; 0x28 bytes */
class Object016b35a0 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b35a0(Object00abf490 *holder) : State00abf750(holder, 6) {}

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

    /* read by FUN_00abfac0 (`cmp byte [rax+0x19], 0` at 0xabfd3f) */
    bool isMarked() const
    {
        return marked;
    } /* derived name */

  private:
    bool ready;     /* +0x18: tlg_game_mode00ac1020.h */
    bool marked;    /* +0x19 */
    float start;    /* +0x1c */
    float markedAt; /* +0x20 */
};

static_assert(sizeof(Object016b35a0) == 0x28, "Object016b35a0");

/* the vtable at 0x16b3550, kind 7; 0x20 bytes */
class Object016b3550 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b3550(Object00abf490 *holder) : State00abf750(holder, 7) {}

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

  private:
    float unknown18; /* +0x18: stored by slot 5 (0xac0218) */
};

static_assert(sizeof(Object016b3550) == 0x20, "Object016b3550");

/* the vtable at 0x16b35f0, kind 8; 0x20 bytes */
class Object016b35f0 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b35f0(Object00abf490 *holder) : State00abf750(holder, 8) {}

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

  private:
    bool unknown18; /* +0x18: cleared by slot 5 (leaf_00ac13d0.cpp) */
};

static_assert(sizeof(Object016b35f0) == 0x20, "Object016b35f0");

/* the vtable at 0x16b38c0, kind 9; 0x50 bytes */
class Object016b38c0 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b38c0(Object00abf490 *holder) : State00abf750(holder, 9), unknown4f(false) {}

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

  private:
    int unknown18;  /* +0x18 */
    int unknown1c;  /* +0x1c */
    bool unknown20; /* +0x20 */
    u8 unknown21[0x40 - 0x21];
    bool unknown40; /* +0x40 */
    int unknown44;  /* +0x44 */
    int unknown48;  /* +0x48 */
    bool unknown4c; /* +0x4c */
    bool unknown4d; /* +0x4d */
    bool unknown4e; /* +0x4e */
    bool unknown4f; /* +0x4f: set at the end of the first slot 5 (0xacc5a0) */
};

static_assert(sizeof(Object016b38c0) == 0x50, "Object016b38c0");

/* the vtable at 0x16b36e0, kind 10; 0x40 bytes */
class Object016b36e0 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b36e0(Object00abf490 *holder) : State00abf750(holder, 10) {}

    virtual ~Object016b36e0();
    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

  private:
    int state18;                        /* +0x18 */
    Ref00503fb0<Object016b9108> held20; /* +0x20: released by the destructor */
    float unknown28;                    /* +0x28: 3.0f from slot 5 (leaf_00ac33d0.cpp) */
    int unknown2c;                      /* +0x2c */
    void *unknown30;                    /* +0x30 */
    float saved38;                      /* +0x38 */
    int unknown3c;                      /* +0x3c */
};

static_assert(sizeof(Object016b36e0) == 0x40, "Object016b36e0");

/* the vtable at 0x16b3910, kind 11; 0x28 bytes */
class Object016b3910 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b3910(Object00abf490 *holder) : State00abf750(holder, 11) {}

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

  private:
    Object016b9108 *unknown18; /* +0x18: stored by slot 5 (0xacd59a) */
    float unknown20;           /* +0x20: minus infinity from slot 5 */
};

static_assert(sizeof(Object016b3910) == 0x28, "Object016b3910");

/* the vtable at 0x16b3870, kind 12; 0x28 bytes */
class Object016b3870 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b3870(Object00abf490 *holder) : State00abf750(holder, 12) {}

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

  private:
    int unknown18;  /* +0x18 */
    bool unknown1c; /* +0x1c */
    int unknown20;  /* +0x20 */
    bool unknown24; /* +0x24 */
};

static_assert(sizeof(Object016b3870) == 0x28, "Object016b3870");

/* the vtable at 0x16b3690, kind 13; 0x28 bytes */
class Object016b3690 : public State00abf750 /* derived name */
{
  public:
    explicit Object016b3690(Object00abf490 *holder) : State00abf750(holder, 13) {}

    virtual State00abf750 *slot2();
    virtual const char *slot3() const;
    virtual void slot5(State00abf750 *previous);
    virtual void slot6();
    virtual void slot7(State00abf750 *next);

  private:
    bool unknown18;  /* +0x18 */
    float unknown1c; /* +0x1c: -1.0f from slot 5 (0xac2ba2) */
    bool unknown20;  /* +0x20 */
};

static_assert(sizeof(Object016b3690) == 0x28, "Object016b3690");

#endif
