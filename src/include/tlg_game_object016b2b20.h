/* src/include/tlg_game_object016b2b20.h: the class whose vtable is at
 * 0x16b2b20 (game region; docs/TARGETS.md), registered
 * "Ai2InstabilityEvaluator" (type record 0x5829b08, 0xf0 bytes:
 * FUN_00a969b0 at 0xa98b3b). derived names throughout. */
#ifndef TLG_GAME_OBJECT016B2B20_H
#define TLG_GAME_OBJECT016B2B20_H

#include "tlg_types.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b2b20
 * (config/vtables.derived.base.txt, stored by its constructor, inlined in
 * FUN_00a967f0), derived from Object016b9108: its slots 2 to 4 are the
 * base's. The registered fields from +0x8c; the rest is not traced. */
class Object016b2b20 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00a967f0: reset one, the score zero, then
     * the parameters, in the body in that order (0xa96930, 0xa9693b, then
     * 0xa96946 to 0xa9696c; +0x24 to +0x8b, +0x94 and the tail are not
     * stored) */
    Object016b2b20(const Name &name) : Object016b9108(name)
    {
        reset = 1;
        score = 0.0f;
        param_update_step = 1.0f / 60.0f;
        param_pos_scale = 1000.0f;
        param_pos_chase = 0.1f;
        param_decay = 0.9f;
        param_accel_blur = 10.0f;
        param_appeartime_chase = 0.1f;
        param_hidden_score_multiplier = 1.0f;
        param_hidden_minimum_move = 10.0f;
        param_hidden_move_score = 0.1f;
        param_hidden_unstable_score = 0.2f;
        param_hidden_step_limit = 100.0f;
        param_move_threshold = 50.0f;
        param_movediff_mul = 10.0f;
        param_movedifflv_max = 20.0f;
        param_lv_vel_dec = 2.0f;
        param_lv_vel_max = 40.0f;
        param_lv_vel_mul = 0.25f;
        param_level_mul = 0.99f;
        param_level_dec = 0.5f;
    }

    virtual ~Object016b2b20();

  private:
    u8 unknown24[0x68];
    float score; /* +0x8c: registered */
    int reset;   /* +0x90: registered */
    u8 unknown94[0x4];
    float param_update_step;             /* +0x98: registered */
    float param_pos_scale;               /* +0x9c: registered */
    float param_pos_chase;               /* +0xa0: registered */
    float param_decay;                   /* +0xa4: registered */
    float param_accel_blur;              /* +0xa8: registered */
    float param_appeartime_chase;        /* +0xac: registered */
    float param_hidden_score_multiplier; /* +0xb0: registered */
    float param_hidden_minimum_move;     /* +0xb4: registered */
    float param_hidden_move_score;       /* +0xb8: registered */
    float param_hidden_unstable_score;   /* +0xbc: registered */
    float param_hidden_step_limit;       /* +0xc0: registered */
    float param_move_threshold;          /* +0xc4: registered */
    float param_movediff_mul;            /* +0xc8: registered */
    float param_movedifflv_max;          /* +0xcc: registered */
    float param_lv_vel_dec;              /* +0xd0: registered */
    float param_lv_vel_max;              /* +0xd4: registered */
    float param_lv_vel_mul;              /* +0xd8: registered */
    float param_level_mul;               /* +0xdc: registered */
    float param_level_dec;               /* +0xe0: registered */
    u8 unknownE4[0xc];
};

extern Type00503fb0 *D_5829b08;

#endif
