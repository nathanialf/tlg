/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"
#include "tlg_game_loader013b7c50.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b6bc8.h"
#include "tlg_game_subtitlesystem00b753d0.h"
#include "tlg_game_vector.h"

/* derived names: FUN_00b74520 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then a lock at 0x58354b4 (taken at
 * 0xb7351f) and the array of counted references at 0x58354c0 with its own
 * lock, destroyed by the array's destructor (0x134f620). */
Lock059458a4 D_58354b4;
// NONMATCHING: the bytes are equal, but the destructor registered is Array01343a80's D1,
// which the base folds into its base class's (0x134f620, the row
// _ZN13Array05943280I11Ref00503fb0I14Object016b9108EED1Ev): no row resolves it.
Array01343a80<Ref00503fb0<Object0139d500>> D_58354c0;

/* derived names: calls the script function its name gives with count
 * arguments, its int result through the last pointer; nonzero on success
 * (leaf_00a2efa0.cpp). */
struct ScriptArgument00a2efa0; /* derived name */
int FUN_00a2efa0(const char *name, int count, const ScriptArgument00a2efa0 *arguments, int *result);

void FUN_00b753d0(SubtitleSystem00b753d0 *self);                             /* leaf_00b753d0.cpp */
void FUN_00b75130(SubtitleSystem00b753d0 *self, Subtitle00b75130 *subtitle); /* leaf_00b75130.cpp */

/* derived name: the subtitles (Object016b22e0's member at +0x98, stored at
 * 0xa6429c) */
extern Object016b6bc8 *D_58354b8;
extern Type00503fb0 *D_5989e80;       /* derived name: the nodes' type */
extern const Type00503fb0 *D_5828440; /* derived name: the subtitles' type (Subtitle00b75130) */

/* derived name: the subtitles stopped (Object016b22e0's destructor, 0xa64370,
 * before it takes the class down): the subtitles made and those waiting at
 * 0x58354c0 released and their blocks given back, then the subtitle at +0xa0
 * emptied by compare-and-swap */
void Object016b6bc8::FUN_00b728c0()
{
    array88.clear();
    D_58354c0.clear();
    heldA0.clear();
}

// NONMATCHING: 97/99, 384 bytes for 384 (round 2162C, in a mini): only the byte at +0x8 stored
// after the stack guard's load where the base stores it first (0xb73b05), ahead of the unlock's
// exchange. The search (an element pointer to the array's
// end, the base's `shl rax, 3` byte count) and the rest are equal (round 960B). Class (S), a
// compiler residual of the post-RA scheduler (round 1842C, FUN_008465b0's note, leaf_008461b0.cpp).
void Object016b6bc8::FUN_00b739c0(const Name &name)
{
    Object016d0130 *loaded = 0;
    for (const Ref00503fb0<Object016d0130> *element = array88.begin(); element != array88.end();
         ++element) {
        if (element->get()->name == name) {
            loaded = element->get();
            break;
        }
    }
    if (loaded)
        return;
    D_58354b4.lock();
    FUN_00b73b40(name);
    loaded8 = true;
    D_58354b4.unlock();
}

// NONMATCHING: module (with func_00c14bc0.cpp and leaf_00b746b0.cpp) 183 instructions for 183, 732 bytes
// against 714 (round 1284D): with the append through pushOwned the growth's owner lookup is the base's
// (`movzx edx, byte [rsi-0x10]; xor edi, edi; cmp edx, 0xa; jne`, then slot 5). Left: register assignment
// only: the base keeps the name in r14, the object in r13 and its count's address in rbx, the build the
// name in rbx, the object in r14 and the count's address in r13, and spills the name to [rbp-0x40] on both
// paths of the first reference where the base spills it once after the release. The value initialization
// (the vptr's slot cleared), the name's assignment with its compare folded against the cleared index, both
// references and the request are the base's (round 969B).
Object016d0130 *Object016b6bc8::FUN_00b73b40(const Name &name)
{
    Object016d0130 *subtitle = new Object016d0130();
    subtitle->name = name;
    FUN_00b746b0(Ref00503fb0<Object0139d500>(subtitle));
    array88.pushOwned(Ref00503fb0<Object016d0130>(subtitle));
    subtitle->unknown10 = D_5938c40->unknown38->request(name, FUN_00b74cf0, subtitle, 1, 1);
    return subtitle;
}

// NONMATCHING: 420 vs 422 bytes in a mini with leaf_00b746b0.cpp and func_00c14bc0.cpp (3 compiles;
// the request's argument read before the loader's flag, now the base's): the null arm of the
// reference handed to FUN_00b746b0 folds its release's null test here, where the base tests the
// held pointer again after that arm's call (0xb73770); the thread flag via __tls_get_addr in the
// mini. FUN_00b74790's address is the base's lea now that its body is here (round 1250D).
void Object016b6bc8::FUN_00b73700(const Name &name)
{
    if (heldA0.get()->requested || name.index == 0)
        return;
    FUN_00b746b0(Ref00503fb0<Object0139d500>(heldA0.get()));
    heldA0.get()->name = name;
    heldA0.get()->requested = 1;
    heldA0.get()->unknown10 = D_5938c40->unknown38->request(name, FUN_00b74790, heldA0.get(), 1, 1);
}

// NONMATCHING: 1367 bytes for 1367, 296/333 in common in a mini with func_00503fb0.cpp, leaf_00b746b0.cpp
// and func_00c14bc0.cpp (3 compiles; the search indexOf's, the removal written in each arm as the base
// has it). Left: the lock's wait without the flags copy (pushfq/popfq, D88's wall); the thread flag via
// __tls_get_addr; registers: the search's count and index swapped (edx/esi), the kept reference's count
// in r12 for the base's r15, and the released element's count addressed [r14+8] for the base's lea r13.
void Object016b6bc8::FUN_00b74790(void *answer, void *argument, const Name &name)
{
    D_58354b4.lock();
    if (D_58354b8) {
        Object0139d500 *subtitle = static_cast<Object0139d500 *>(argument);
        if (subtitle->name == name) {
            subtitle->unknown1c = 1;
            subtitle->unknown10 = 0;
            D_58354c0.removeAt(D_58354c0.indexOf(Ref00503fb0<Object0139d500>(subtitle)));
            Object016b6bc8 *subtitles = D_58354b8;
            Object016d0108 *held = subtitles->heldA0.get();
            if (held->unknown1d) {
                held->FUN_0139d240();
                subtitles->emptiedC8 = true;
            } else {
                Object016b9108 *node = static_cast<Object016b9108 *>(answer);
                held->unknown20.set(node && node->isKindOf(D_5989e80) ? node : 0);
            }
        } else {
            /* an answer for an older name: the subtitle only stops waiting */
            D_58354c0.removeAt(D_58354c0.indexOf(Ref00503fb0<Object0139d500>(subtitle)));
        }
    }
    D_58354b4.unlock();
}

/* derived names: the function FUN_00b73b40's request calls with the
 * answer, the subtitle and the name: under the lock at 0x58354b4, when the
 * subtitles exist (0x58354b8), the subtitle marked and taken out of the
 * waiting array at 0x58354c0, given the answer when it is a subtitle (the
 * type at 0x5828440), and the name at +0x24 of each of its lines that has
 * one appended to the subtitles' names at +0xb0, +0xc8 set for each; the
 * name is not read */
// NONMATCHING: 1073 bytes for 1073, 269/280 in a mini with func_00503fb0.cpp, leaf_00b746b0.cpp
// and func_00c14bc0.cpp (round 1850C, 2 compiles; the count and index unsigned, the base's `je`
// guard and `movsxd` of the index each pass). Left: FUN_00b74790's two residuals: the arguments'
// copies in the other order after the lock (`mov [rbp-0x88], rdi` before `mov r15, rsi` at
// 0xb74d22), and the search's count and index swapped (edx/esi), the base's index cleared in a
// block of its own after the guard (`xor esi, esi` at 0xb74e17), the build's before the test.
void Object016b6bc8::FUN_00b74cf0(void *answer, void *argument, const Name &name)
{
    D_58354b4.lock();
    if (D_58354b8) {
        Object016d0130 *subtitle = static_cast<Object016d0130 *>(argument);
        subtitle->unknown1c = 1;
        subtitle->unknown10 = 0;
        D_58354c0.removeAt(D_58354c0.indexOf(Ref00503fb0<Object0139d500>(subtitle)));
        Object016b6bc8 *subtitles = D_58354b8;
        Object016b9108 *node = static_cast<Object016b9108 *>(answer);
        subtitle->unknown20.set(node && node->isKindOf(D_5828440) ? node : 0);
        subtitles->addNames(subtitle);
    }
    D_58354b4.unlock();
}

/* derived names: the script function "Subtitle_End" (FUN_00a645a0): the
 * system ended, the subtitles made and the subtitle at +0xa0 emptied, the
 * waiting names released */
void Object016b6bc8::FUN_00b73640()
{
    FUN_00b753d0(&system10);
    FUN_00b72dd0();
    heldA0.get()->FUN_0139d240();
    emptiedC8 = false;
    namesB0.removeAll();
    loaded8 = false;
    changed9 = true;
    stateC = 0;
}

/* derived names: the script function "Subtitle_Start" (FUN_00a644b0), under
 * the lock at 0x58354b4: nothing when the current subtitle has the name;
 * else what is shown is ended, the subtitle a name names made the current
 * one (one already made found by its name, else every other dropped and a
 * new one asked for), and, when its answer is there, started at once if its
 * first line has no name or the subtitle at +0xa0 holds that name; if not,
 * the names of the subtitles answered from this one on are gathered and the
 * first asked for (FUN_00b73700). Answers whether a subtitle was started. */
bool Object016b6bc8::FUN_00b73e10(const Name &name)
{
    bool started = false;
    D_58354b4.lock();
    if (!held78.get() || !(held78.get()->name == name)) {
        if (system10.shown.unknown0) {
            FUN_00b753d0(&system10);
        } else if (stateC == 1) {
            if (FUN_00a2efa0("SubtitleSystem.CB_End", 0, 0, 0))
                stateC = 0;
            held78.clear();
        }
        current80 = indexOf(name);
        if (current80 < 0) {
            FUN_00b72dd0();
            held78.set(FUN_00b73b40(name));
        } else {
            held78 = array88.at(current80);
        }
        stateC = 0;
        if (held78.get()->unknown1c) {
            Subtitle00b75130 *subtitle =
                static_cast<Subtitle00b75130 *>(held78.get()->unknown20.get());
            if (subtitle->lines.size()) {
                /* the line's type is tested twice: once where it is taken from
                 * the subtitle, once where its name is (0xb74241 to 0xb74271,
                 * 0xb74274 to 0xb74286) */
                Line00b75130 *line = asLine(subtitle->lines.at(0).get());
                const Line00b75130 *named = line->isKindOfInLine(D_5828438) ? line : 0;
                Name first(named->name24);
                if (first.index == 0 || (heldA0.get()->requested && first == heldA0.get()->name)) {
                    stateC = 2;
                    FUN_00b75130(&system10,
                                 static_cast<Subtitle00b75130 *>(held78.get()->unknown20.get()));
                }
            }
        }
        if (stateC == 0) {
            stateC = 1;
            if (heldA0.get()->unknown10)
                heldA0.get()->unknown1d = 1;
            else
                emptyA0();
            unknowna8 = 0;
            namesB0.removeAll();
            for (unsigned i = current80; i < array88.size(); ++i) {
                Object016d0130 *waiting = array88.at(i).get();
                if (!waiting->unknown1c)
                    break;
                addNames(waiting);
            }
            if (namesB0.size())
                FUN_00b73700(namesB0[0]);
        }
        loaded8 = true;
        changed9 = true;
        started = true;
    }
    D_58354b4.unlock();
    return started;
}
