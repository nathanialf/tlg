/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object016a7620.h"

extern "C" u64 sceKernelReadTsc(void);

/* derived names: what sceSystemServiceGetStatus fills (0x88 bytes of the
 * frame, 0xcfec36): two flags at +0x4 and +0x5 read as one word (0xcfec4a);
 * the rest is not traced */
struct Status00cfebd0 { /* derived name */
    int unknown0;
    bool overlaid;   /* +0x4: the system's screen is over the game */
    bool background; /* +0x5: the game runs in the background */
    u8 unknown6[0x82];
};

extern "C" int sceSystemServiceGetStatus(Status00cfebd0 *status);

/* derived names: the frame's clock read from the time stamp counter; when
 * the game has its dispatcher, the system's status asked: while its screen
 * is over the game or the game is in the background the rate is 0, and a
 * change of that is posted as "SystemScreen.enter" or "SystemScreen.leave"
 * from "Engine" (a message made on the stack and handed on as a copy).
 * Then slot 25 of the base is handed the clock scaled by the rate. */
// NONMATCHING: 169/182 single-unit, 763 bytes of 763 (round 1816D). The first name is written at the
// site as the rowed sites that make a name from a string variable are (an empty string the empty name:
// `xor r14d, r14d; cmp byte [rbx], 0; je` at 0xcfec9b, strlen folded to 0x12 over the two literals,
// literal 1; d1816/name_ctor.tsv), and `hidden` an int (the zero-extension before the rate's branch,
// 0xcfec5c). Left: the message's copies of the "Engine" name: the base forms the entry's count address
// and spills it before the first `lock inc` (0xcfed03..0xcfed15) and loads -1 before the spilled address
// at each release (0xcfed21, 0xcfede6, 0xcfee17); the build increments first and reloads the address first.
void Object013b3a80::slot24()
{
    const u64 now = sceKernelReadTsc();
    clock.now = now;
    clock.elapsed = now - clock.last;
    clock.last = now;
    float rate = clock.rate;
    if (dispatcher) {
        Status00cfebd0 status;
        sceSystemServiceGetStatus(&status);
        const int hidden = status.overlaid || status.background;
        if (hidden)
            rate = 0.0f;
        if (hidden != systemScreen) {
            const char *event = hidden ? "SystemScreen.enter" : "SystemScreen.leave";
            Object016a7620 message(
                Name(event[0] ? FUN_013baad0(event, FUN_013bad90(event), strlen(event), true) : 0),
                Name("Engine"), Name());
            dispatcher->sendCopy(message);
            systemScreen = hidden;
        }
    }
    Object00c324b0::slot25(clock.now * rate, clock.elapsed * rate);
}
