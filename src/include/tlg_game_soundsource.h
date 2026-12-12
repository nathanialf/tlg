/* src/include/tlg_game_soundsource.h: two of the sound source entities the
 * executable registers (FUN_00a31aa0 0xa3b9f9: SoundSourceElement, 0x260
 * bytes, parent Entity; FUN_00b4d530 0xb50b1e: SoundSourceLiner, 0x340
 * bytes, parent Entity). The class names and the named fields are the
 * registrations'; the rest are derived names. */
#ifndef TLG_GAME_SOUNDSOURCE_H
#define TLG_GAME_SOUNDSOURCE_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

class SoundSourceElement : public Object016b85e0
{
  public:
    u8 unknown238[0x240 - 0x238];
    Name refEntityName; /* +0x240 */
    Name volumeName;    /* +0x244 */
    u8 unknown248[0x8];
    Float4A velocity; /* +0x250 */
};

class SoundSourceLiner : public Object016b85e0
{
  public:
    u8 unknown238[0x258 - 0x238];
    int unknown258; /* +0x258: 3, or 4 when FUN_00a46330's sixth argument is true */
    int unknown25c; /* +0x25c: 4 from FUN_00a46330 */
    u8 unknown260[0x8];
    Name name268;       /* +0x268 */
    Name request;       /* +0x26c */
    float radius;       /* +0x270 */
    float distance;     /* +0x274 */
    float distanceBias; /* +0x278 */
    u8 unknown27c[0x4];
    Array05943280<Ref00503fb0<SoundSourceElement>>
        elements; /* +0x280: the field SoundSourceElement */
    u8 unknown298[0x340 - 0x298];
};

static_assert(offsetof(SoundSourceElement, refEntityName) == 0x240 &&
                  offsetof(SoundSourceElement, velocity) == 0x250 &&
                  sizeof(SoundSourceElement) == 0x260,
              "SoundSourceElement");
static_assert(offsetof(SoundSourceLiner, request) == 0x26c &&
                  offsetof(SoundSourceLiner, elements) == 0x280 &&
                  sizeof(SoundSourceLiner) == 0x340,
              "SoundSourceLiner");

/* the type SoundSourceLiner registers (FUN_00b4d530 0xb50b1e) */
extern Type00503fb0 *D_5833e58;

/* derived names: gives the element's refEntityName the name of the entity
 * it is handed, or releases it when it is handed none */
void FUN_00b4d190(SoundSourceElement *self, const Object016b9108 *object);

/* derived names: a SoundSourceElement made for the entity, put under the
 * liner, handed the entity's name and kept in the liner's elements */
void FUN_00b51aa0(SoundSourceLiner *liner, Object016b85e0 *entity);

#endif
