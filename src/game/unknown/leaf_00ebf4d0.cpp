/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_object00f0e560.h"

/* derived names: the sound runtime's calls on a handle (the first argument
 * an int, `mov edi, [rbx+0xc]`); what they do is not traced. */
void FUN_00ed7e60(int handle, u32 xfader);
void FUN_00ed7180(int handle);
void FUN_00ed5e10(int handle);

/* derived names: the owner of the entries below, which counts them at +0x84 */
struct Owner016beae0 { /* derived name */
    u8 unknown0[0x84];
    int count84; /* +0x84 */
};

/* derived names: the class whose vtable is at 0x16beae0
 * (config/vtables.derived.base.txt; built by FUN_00eb6be0), an entry of an
 * intrusive list over Object00f0e560 holding a handle of the sound runtime
 * (+0xc, negative for none) and another at +0x28. Its destructor
 * (0xebf4d0; the deleting one 0xebf580) releases the handle when it holds
 * one (the second handed back first when it holds that too: each then
 * marked -1, the four bytes at +0x34 reset), tells its owner (+0x20) there
 * is one fewer, then the base takes it out of its list. */
class Object016beae0 : public Object00f0e560 /* derived name */
{
  public:
    virtual ~Object016beae0();

  private:
    Owner016beae0 *owner; /* +0x20 */
    SoundHandle other28;  /* +0x28 */
    u8 unknown2c[0x8];
    s8 unknown34;    /* +0x34 */
    s8 unknown35[2]; /* +0x35 */
    s8 unknown37;    /* +0x37 */
};

/* The four bytes at +0x34: a byte, a pair and a byte. The pair is set in one
 * 16-bit store (a two-byte memset), which the byte stores on either side do
 * not join: `mov byte [rbx+0x34], 0xfe; mov word [rbx+0x35], 0xffff; mov byte
 * [rbx+0x37], 0xff`, the same three stores at 0xeb6e4d, 0xeb7095 and 0xebd6a7
 * (there with another store between the word and the last byte). A
 * three-byte memset puts the last byte before the word (its two stores are
 * unordered); four byte stores become one 32-bit store. */
Object016beae0::~Object016beae0()
{
    if (sound.id >= 0) {
        if (other28.id >= 0) {
            FUN_00ed7e60(sound.id, other28.id);
            other28.id = -1;
        }
        FUN_00ed7180(sound.id);
        FUN_00ed5e10(sound.id);
        sound.id = -1;
        unknown34 = -2;
        memset(unknown35, -1, sizeof(unknown35));
        unknown37 = -1;
    }
    owner->count84--;
}

/* derived names: empty; defined here, out of line (tlg_game_object00f0e560.h) */
SoundHandle::~SoundHandle() {}
