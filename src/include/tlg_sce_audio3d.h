/* The Sony 3D audio library functions the executable imports. Each name is the
 * import's verified NID name (tools/nid_names.py), reached through its PLT
 * stub; the parameter types are read from the calls in the base. */
#ifndef TLG_SCE_AUDIO3D_H
#define TLG_SCE_AUDIO3D_H

extern "C" {
/* Pushes a port's queued audio; FUN_00ecc810 passes 1 as the blocking mode. */
int sceAudio3dPortPush(unsigned int port, int blocking);
/* Reserves an object of a port, its id stored through `object`; FUN_00ec62a0
 * passes a voice's +0xa0. */
int sceAudio3dObjectReserve(unsigned int port, unsigned int *object);
/* Gives an object of a port back; FUN_00ecc640 passes the object's id. */
int sceAudio3dObjectUnreserve(unsigned int port, unsigned int object);
}

#endif
