/* The C library's <setjmp.h>, as much of it as the executable's imports
 * attest (setjmp, longjmp), declared by us (docs/FINISHING.md rule 8: the
 * C library's API through headers of our own). The buffer is FreeBSD's
 * amd64 one, twelve words and one more. */
#ifndef TLG_SETJMP_H
#define TLG_SETJMP_H

typedef struct _jmp_buf {
    long _jb[12 + 1];
} jmp_buf[1];

extern "C" {
int setjmp(jmp_buf env);
[[noreturn]] void longjmp(jmp_buf env, int value); /* FreeBSD declares it __dead2 */
}

#endif
