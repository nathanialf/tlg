/* src/include/tlg_game_sound00e7d320.h: the sound object at +0x100 of the
 * object the pointer at 0x5938c40 holds, which the script's "Sound..."
 * C functions call (leaf_00e7d320.cpp). Every name here is derived. */
#ifndef TLG_GAME_SOUND00E7D320_H
#define TLG_GAME_SOUND00E7D320_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: a sound started by FUN_00d62fe0, 0x20 bytes: the object
 * its name gave, the second name, the volume, a word cleared at the start
 * and the sound's id. The same layout as leaf_00d634e0.cpp's
 * Record00d634e0, whose copy moves the 16 bytes from +0xc in one; the two
 * are not yet shown to be one class. */
struct SoundEntry00d62fe0 {                     /* derived name */
    AtomicRef0045c470<Object016b9108> resource; /* +0x0 */
    Name other;                                 /* +0x8 */
    float volume;                               /* +0xc */
    u64 unknown10;                              /* +0x10: 0 at the start */
    int id;                                     /* +0x18 */
};

/* derived names: the sound object; its virtual slots as the script's C
 * functions call them, its fields as FUN_00d62fe0 reads them */
class Sound00e7d320 /* derived name */
{
  public:
    virtual void slot0();                                       /* derived name; not traced */
    virtual void slot1();                                       /* derived name; not traced */
    virtual void slot2();                                       /* derived name; not traced */
    virtual void slot3();                                       /* derived name; not traced */
    virtual void slot4();                                       /* derived name; not traced */
    virtual void slot5();                                       /* derived name; not traced */
    virtual void slot6();                                       /* derived name; not traced */
    virtual void setCategoryVolume(int category, float volume); /* derived name */
    virtual float categoryVolume(int category);                 /* derived name */
    virtual void slot9();                                       /* derived name; not traced */
    virtual void slot10();                                      /* derived name; not traced */
    virtual void slot11();                                      /* derived name; not traced */
    virtual void slot12();                                      /* derived name; not traced */
    virtual void slot13();                                      /* derived name; not traced */
    virtual void slot14();                                      /* derived name; not traced */
    virtual void slot15();                                      /* derived name; not traced */
    virtual void slot16();                                      /* derived name; not traced */
    virtual void slot17();                                      /* derived name; not traced */
    virtual void slot18();                                      /* derived name; not traced */
    virtual void slot19();                                      /* derived name; not traced */
    virtual void slot20();                                      /* derived name; not traced */
    virtual void slot21();                                      /* derived name; not traced */
    virtual void slot22();                                      /* derived name; not traced */
    virtual void slot23();                                      /* derived name; not traced */
    virtual void setVariable(const char *name, float value);    /* derived name */
    virtual const char *slot25(const char *first, const char *second); /* derived name */
    virtual void setSlowDisabled(int disabled);                        /* derived name */
    virtual int soundFxCount(const char *name);                        /* derived name */
    virtual const char *slot28(const char *first, int second);         /* derived name */
    virtual void slot29();             /* derived name; not traced */
    virtual int activeInstanceCount(); /* derived name */

    u8 unknown8[0xf0];
    /* +0xf8: the sounds started (FUN_00d62fe0 appends one per start) */
    Array05943280<SoundEntry00d62fe0> sounds;
    u8 unknown110[0x18];
    int nextId; /* +0x128: the id the next sound started takes */
};

/* derived name: a sound started on the sound object by its name, with a
 * second name (the empty one for none) and a volume: its id, -1 when the
 * name gives no object (leaf_00d62fe0.cpp) */
int FUN_00d62fe0(Sound00e7d320 *sound, const Name *name, const Name *other, float volume);

#endif
