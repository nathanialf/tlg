/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_string01331840.h"
#include "tlg_math.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* derived names: the anime a camera plays (+0x2c8 of the camera): its name
 * at +0x28 */
struct Anime00614fb0 { /* derived name */
    u8 unknown0[0x28];
    Name name; /* +0x28 */
};

/* derived names: the settings of the camera's anime (+0x1c0 of the
 * camera) */
struct Settings00614fb0 { /* derived name */
    u8 unknown0[0xc0];
    int unknownC0; /* +0xc0 */
    u8 unknownC4[0x70];
    float time134; /* +0x134: zero for none */
    u8 unknown138[0x8];
    float angle140;    /* +0x140: in degrees */
    float angle144;    /* +0x144: in degrees */
    unsigned flags148; /* +0x148: bit 1 no blend, bit 2 handed to FUN_0063df50 */
    u8 unknown14c[0x4];
    Name name150; /* +0x150: added to the camera's names when not empty */
};

/* derived names: the object at +0x98 of the camera: a vector at +0xf0,
 * +0x110 and +0x460, an int at +0x400 */
struct View00614fb0 { /* derived name */
    u8 unknown0[0xf0];
    Float4A unknownF0; /* +0xf0 */
    u8 unknown100[0x10];
    Float4A unknown110; /* +0x110 */
    u8 unknown120[0x2e0];
    int unknown400; /* +0x400 */
    u8 unknown404[0x5c];
    Float4A unknown460; /* +0x460 */
};

struct Camera00614fb0;

/* derived names: the object at +0x1a0 of the camera: its camera at +0x28
 * and a blend from the camera's view at +0x2550 to +0x258c, started by bit
 * 3 at +0x2420 */
struct Blend00614fb0 { /* derived name */
    /* a blend over `duration` from the camera's view: its vectors at +0xf0,
     * +0x110 and +0x460 and its int at +0x400 kept, the time cleared, bit 3
     * set (the duration read at the call, before the copies: 0x615105
     * stores the register the test at 0x615021 loaded) */
    void start(float duration); /* derived name */

    u8 unknown0[0x28];
    Camera00614fb0 *camera; /* +0x28 */
    u8 unknown30[0x23f0];
    u8 flags2420; /* +0x2420: bit 3 a blend started */
    u8 unknown2421[0x12f];
    Float4A from2550;   /* +0x2550 */
    Float4A from2560;   /* +0x2560 */
    Float4A from2570;   /* +0x2570 */
    int from2580;       /* +0x2580 */
    int unknown2584;    /* +0x2584 */
    int unknown2588;    /* +0x2588 */
    float duration258c; /* +0x258c */
};

/* derived names: a camera that plays an anime (the message "[FinishAnime]
 * %s" at 0x1589550) */
struct Camera00614fb0 { /* derived name */
    u8 unknown0[0x98];
    View00614fb0 *view; /* +0x98 */
    u8 unknownA0[0xf4];
    unsigned flags194; /* +0x194: bit 1 an anime playing */
    u8 unknown198[0x8];
    Blend00614fb0 *blend; /* +0x1a0 */
    u8 unknown1a8[0x18];
    Settings00614fb0 *settings; /* +0x1c0 */
    u8 unknown1c8[0xa8];
    Float4A unknown270; /* +0x270 */
    u8 unknown280[0x48];
    Anime00614fb0 *anime; /* +0x2c8 */
    int unknown2d0;       /* +0x2d0 */
    u8 unknown2d4[0xc];
    Float4A unknown2e0; /* +0x2e0 */
    u8 unknown2f0[0xd60];
    Array05943280<Name> names; /* +0x1050 */
    u8 unknown1068[0xc9];
    u8 flags1131; /* +0x1131: bit 2 the view's vector kept */
};

inline void Blend00614fb0::start(float duration)
{
    View00614fb0 *view = camera->view;
    from2550 = view->unknownF0;
    from2560 = view->unknown110;
    from2570 = view->unknown460;
    from2580 = view->unknown400;
    duration258c = duration;
    unknown2584 = 0;
    unknown2588 = 0;
    flags2420 |= 8;
}

/* derived names: a message added to the camera's names: the arguments
 * formatted into 255 characters (the last byte cleared when vsnprintf
 * fails), then "CameraManager.AddMsg:%s:%d" with the level into a text
 * (0x15894e2), whose name is appended to the camera's names, the append
 * in line (`lea eax, [r15+1]; mov [rbx+0x1058], eax; cmp; jbe` at
 * 0x61233d, not the out-of-line add() FUN_00614fb0 calls) */
void FUN_00612220(Camera00614fb0 *camera, int level, const char *format, ...)
{
    va_list args;
    char message[0x100];
    va_start(args, format);
    if (vsnprintf(message, sizeof message - 1, format, args) < 0)
        message[sizeof message - 1] = 0;
    va_end(args);
    String01331840 text;
    FUN_01331840(&text, "CameraManager.AddMsg:%s:%d", message, level);
    const Name name(text);
    new (camera->names.append()) Name(name);
}

void FUN_0063df50(Blend00614fb0 *blend, const Vec4 *angles,
                  int unknown); /* derived name: not traced */
void FUN_00613910(Camera00614fb0 *camera, const Name &name,
                  int unknown); /* derived name: not traced */

/* derived names: the anime finished ("[FinishAnime] %s", with the anime's
 * name): the playing bit cleared; with no blend time (or blending off) the
 * angles of the settings set at once, else a blend from the view begun over
 * that time; then FUN_00613910 with the empty name and the settings' name
 * added to the camera's names */
void FUN_00614fb0(Camera00614fb0 *camera)
{
    if (camera->anime)
        FUN_00612220(camera, 1, "[FinishAnime] %s\n", camera->anime->name.string());
    Settings00614fb0 *settings = camera->settings;
    camera->flags194 &= ~2;
    Blend00614fb0 *blend = camera->blend;
    if ((settings->flags148 & 2) || settings->time134 == 0) {
        Vec4 angles = _mm_setzero_ps();
        lane(angles, 0) = settings->angle140 * 0.017453292f;
        lane(angles, 1) = settings->angle144 * 0.017453292f;
        FUN_0063df50(blend, &angles, (settings->flags148 >> 2) & 1);
        camera->unknown2d0 = settings->unknownC0;
        camera->unknown2e0 = camera->unknown270;
        if (!(camera->flags1131 & 4))
            camera->view->unknown460 = camera->unknown2e0;
    } else {
        blend->start(settings->time134);
    }
    FUN_00613910(camera, Name(), 0);
    if (settings->name150.length() != 0)
        camera->names.add(settings->name150);
}
