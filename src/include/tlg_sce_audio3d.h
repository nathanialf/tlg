/* The Sony 3D audio library functions the executable imports. Each name is the
 * import's verified NID name (tools/nid_names.py), reached through its PLT
 * stub; the parameter types are read from the calls in the base. */
#ifndef TLG_SCE_AUDIO3D_H
#define TLG_SCE_AUDIO3D_H

#include <stddef.h>

/* derived names: one attribute of an object, 0x18 bytes: which, its value and
 * the value's size (FUN_00ecc9a0 passes five) */
struct Audio3dAttribute { /* derived name */
    unsigned int id;
    const void *value; /* +0x8 */
    size_t size;       /* +0x10 */
};

/* derived names: the samples of attribute 1, 0x18 bytes */
struct Audio3dPcm {      /* derived name */
    unsigned int format; /* 1 from FUN_00ecc9a0, whose samples are floats */
    const void *samples; /* +0x8 */
    unsigned int count;  /* +0x10 */
};

/* derived names: the value of attribute 3, 0xc bytes */
struct Audio3dPosition { /* derived name */
    float x;
    float y;
    float z;
};

extern "C" {
/* Sets attributes of an object of a port; FUN_00ecc9a0 passes a voice's. */
int sceAudio3dObjectSetAttributes(unsigned int port, unsigned int object, size_t count,
                                  const Audio3dAttribute *attributes);
/* Pushes a port's queued audio; FUN_00ecc810 passes 1 as the blocking mode. */
int sceAudio3dPortPush(unsigned int port, int blocking);
/* Reserves an object of a port, its id stored through `object`; FUN_00ec62a0
 * passes a voice's +0xa0. */
int sceAudio3dObjectReserve(unsigned int port, unsigned int *object);
/* Gives an object of a port back; FUN_00ecc640 passes the object's id. */
int sceAudio3dObjectUnreserve(unsigned int port, unsigned int object);
}

#endif
