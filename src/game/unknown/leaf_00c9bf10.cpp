/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016bda38.h"

/* derived names: an object of the functions FUN_00bc4970 and FUN_00c99f90
 * (not traced): nine counted references from +0x50, an int at +0x164 its
 * slot 5 answers. Its class is not traced. */
class Object00c9bf10 /* derived name */
{
  public:
    virtual void slot0(); /* derived name; not traced */
    virtual void slot1(); /* derived name; not traced */
    virtual void slot2(); /* derived name; not traced */
    virtual void slot3(); /* derived name; not traced */
    virtual void slot4(); /* derived name; not traced */
    virtual int slot5();  /* derived name; not traced */

    void fillDefaults(); /* derived name */

  private:
    u8 unknown8[0x48];
    AtomicRef0045c470<Object016b9108> held50; /* +0x50 */
    AtomicRef0045c470<Object016b9108> held58; /* +0x58 */
    AtomicRef0045c470<Object016b9108> held60; /* +0x60 */
    AtomicRef0045c470<Object016b9108> held68; /* +0x68 */
    AtomicRef0045c470<Object016b9108> held70; /* +0x70 */
    AtomicRef0045c470<Object016b9108> held78; /* +0x78 */
    AtomicRef0045c470<Object016b9108> held80; /* +0x80 */
    AtomicRef0045c470<Object016b9108> held88; /* +0x88 */
    AtomicRef0045c470<Object016b9108> held90; /* +0x90 */
    u8 unknown98[0xcc];
    int unknown164; /* +0x164: slot 5's answer */
};

/* derived name: each empty reference takes one of the three objects of the
 * record at +0x38 of the global record (read once), in turn; then slot 5's
 * answer is kept at +0x164 */
void Object00c9bf10::fillDefaults()
{
    Member05938c40_38 *defaults = D_5938c40->unknown38;
    if (!held50.get())
        held50.set(defaults->textures.whiteTexture.get());
    if (!held58.get())
        held58.set(defaults->textures.normalTexture.get());
    if (!held60.get())
        held60.set(defaults->textures.whiteTexture.get());
    if (!held68.get())
        held68.set(defaults->textures.whiteTexture.get());
    if (!held70.get())
        held70.set(defaults->textures.blackTexture.get());
    if (!held78.get())
        held78.set(defaults->textures.blackTexture.get());
    if (!held80.get())
        held80.set(defaults->textures.normalTexture.get());
    if (!held88.get())
        held88.set(defaults->textures.blackTexture.get());
    if (!held90.get())
        held90.set(defaults->textures.whiteTexture.get());
    unknown164 = slot5();
}
