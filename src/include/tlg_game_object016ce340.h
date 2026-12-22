/* src/include/tlg_game_object016ce340.h: the class whose vtable is at
 * 0x16ce340 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016CE340_H
#define TLG_GAME_OBJECT016CE340_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16ce340
 * (config/vtables.derived.base.txt, stored by FUN_00a54070 FUN_0138cd60
 * FUN_0138ce30), derived from Object016b9108. 0xa0 bytes (`mov edi,
 * 0xa0` before operator new in the creator). Its own fields are traced
 * where its creator FUN_00a54070 sets them and its destructor FUN_0138cd60
 * tears them down.
 * The destructor is implicit: FUN_0138cd60 and the deleting
 * FUN_0138ce30 sit in the stretch of inline functions (from 0x1340000)
 * while the constructor is out of line, so the class has no key function
 * and the unit that constructs it (leaf_00a54070.cpp) emits the vtable
 * with both. */
class Object016ce340 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, the fields from +0x24
     * in their order: separate `mov dword` stores where the types alternate,
     * the four floats at +0x38 from the constant at 0x153cd20 (0, 10, 5, 2) and
     * the eight at +0x68 from the one at 0x14e54e0 in one store each (the
     * vectoriser: four or eight consecutive fields of one type), the name at
     * +0x94 and the int after it in one `mov qword` (the last two stores of one type) */
    Object016ce340(const Name &name)
        : Object016b9108(name), spell_type(0), tatoo_rate(0), object_max(200), initial_num(0.0f),
          delete_num(4), create_min(0.0f), create_max(10.0f), create_time_to_max(5.0f),
          create_time_max(2.0f), create_time_to_min(5.0f), create_time_min(2.0f), radius_min(100),
          radius_range(200), radius_max(500), CenterForce(1200.0f), unknown60(150.0f),
          clear_check_num(10), fade_value_min(0.4f), fade_value_max(0.7f), fade_start_time(0.5f),
          fade_end_time(0.5f), fade_out_time(2.0f), dizziness_bloom(1.0f), dizziness_exp(30.0f),
          dizziness_abbr(30.0f), dizziness_blur_scale(1.0f), dizziness_blur_bias(1.0f),
          invincible_time(0.0f), enable_guide_wait_time(0)
    {
    }

    /* the names are the registration's (type 0x5827eb0,
     * "SpellSystemParameter"); the one at +0x60 is not registered */
    int spell_type;             /* +0x24: zero from the constructor */
    int tatoo_rate;             /* +0x28: zero from the constructor */
    unsigned object_max;        /* +0x2c: 200 from the constructor */
    float initial_num;          /* +0x30: zero from the constructor */
    int delete_num;             /* +0x34: 4 from the constructor */
    float create_min;           /* +0x38: zero from the constructor */
    float create_max;           /* +0x3c: 10.0 from the constructor */
    float create_time_to_max;   /* +0x40: 5.0 from the constructor */
    float create_time_max;      /* +0x44: 2.0 from the constructor */
    float create_time_to_min;   /* +0x48: 5.0 from the constructor */
    float create_time_min;      /* +0x4c: 2.0 from the constructor */
    int radius_min;             /* +0x50: 100 from the constructor */
    int radius_range;           /* +0x54: 200 from the constructor */
    int radius_max;             /* +0x58: 500 from the constructor */
    float CenterForce;          /* +0x5c: 1200.0 from the constructor */
    float unknown60;            /* +0x60: 150.0 from the constructor; not traced */
    int clear_check_num;        /* +0x64: 10 from the constructor */
    float fade_value_min;       /* +0x68: 0.4 from the constructor */
    float fade_value_max;       /* +0x6c: 0.7 from the constructor */
    float fade_start_time;      /* +0x70: 0.5 from the constructor */
    float fade_end_time;        /* +0x74: 0.5 from the constructor */
    float fade_out_time;        /* +0x78: 2.0 from the constructor */
    float dizziness_bloom;      /* +0x7c: 1.0 from the constructor */
    float dizziness_exp;        /* +0x80: 30.0 from the constructor */
    float dizziness_abbr;       /* +0x84: 30.0 from the constructor */
    float dizziness_blur_scale; /* +0x88: 1.0 from the constructor */
    float dizziness_blur_bias;  /* +0x8c: 1.0 from the constructor */
    float invincible_time;      /* +0x90: zero from the constructor */
    Name enable_guide;          /* +0x94: empty from the constructor, released by the destructor */
    int enable_guide_wait_time; /* +0x98: zero from the constructor */
    u8 unknown9c[0x4];
};

#endif
