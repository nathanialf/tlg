/* The C library functions the executable imports, declared here because the
 * host's libc headers are hidden (-nostdlibinc; docs/FINISHING.md rule 8).
 * Each name is the import's verified NID name (tools/nid_names.py), reached
 * through its PLT stub. The build is hosted, so memcpy, memmove and memset
 * are the compiler's builtins, lowered as the base shows (D11). */
#ifndef TLG_LIBC_H
#define TLG_LIBC_H

#include <stdarg.h>

#include "stdlib.h"

typedef long time_t;
/* FreeBSD's clock_t, a 32-bit int (the seed at 0xdb5f keeps eax). */
typedef int clock_t;
/* The C library's stream, opaque here (FreeBSD's struct __sFILE). */
typedef struct __sFILE FILE;
/* The standard streams: the C library's objects _Stdin, _Stdout and _Stderr
 * (imports named by their NIDs), whose addresses its stdio.h gives as stdin,
 * stdout and stderr (FUN_00dbeb50 loads the addresses from their GOT slots). */
extern FILE _Stdin;
extern FILE _Stdout;
extern FILE _Stderr;
#define stdin (&_Stdin)
#define stdout (&_Stdout)
#define stderr (&_Stderr)
/* fseek's origins: the start and the end of the stream (FreeBSD's stdio.h). */
#define SEEK_SET 0
#define SEEK_END 2
/* Positive infinity as a float, as the C library's math.h spells it. */
#define HUGE_VALF __builtin_huge_valf()
/* Memory from the caller's frame, as the C library's stdlib.h spells it
 * (FreeBSD's `#define alloca(sz) __builtin_alloca(sz)`). */
#define alloca(size) __builtin_alloca(size)

/* A file's status as stat fills it: FreeBSD 9's amd64 layout, 0x78 bytes
 * (FUN_00e5c830's buffer), the mode a 16-bit word at +0x8. */
struct timespec {
    time_t tv_sec;
    long tv_nsec;
};

struct stat {
    unsigned int st_dev;
    unsigned int st_ino;
    unsigned short st_mode;
    unsigned short st_nlink;
    unsigned int st_uid;
    unsigned int st_gid;
    unsigned int st_rdev;
    struct timespec st_atim;
    struct timespec st_mtim;
    struct timespec st_ctim;
    long st_size;
    long st_blocks;
    unsigned int st_blksize;
    unsigned int st_flags;
    unsigned int st_gen;
    int st_lspare;
    struct timespec st_birthtim;
};

/* The mode's directory and regular-file bits (FreeBSD's sys/stat.h). */
#define S_IFDIR 0040000
#define S_IFREG 0100000
/* The owner's read and write bits (FreeBSD's sys/stat.h). */
#define S_IRUSR 0000400
#define S_IWUSR 0000200

/* The calling thread's error number (FreeBSD's errno.h: __error()), and the
 * value of a path that exists already. */
#define errno (*__error())
#define EEXIST 17

extern "C" {
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, size_t n);
int strcoll(const char *a, const char *b);
int strcasecmp(const char *a, const char *b);
int memcmp(const void *a, const void *b, size_t n);
void *memcpy(void *dst, const void *src, size_t n);
void *memmove(void *dst, const void *src, size_t n);
void qsort(void *base, size_t count, size_t size, int (*compare)(const void *, const void *));
void *bsearch(const void *key, const void *base, size_t count, size_t size,
              int (*compare)(const void *, const void *));
void *memset(void *dst, int c, size_t n);
char *strcpy(char *dst, const char *src);
char *strncpy(char *dst, const char *src, size_t n);
/* BSD's: copies at most size - 1 bytes and terminates */
size_t strlcpy(char *dst, const char *src, size_t size);
char *strcat(char *dst, const char *src);
size_t strlen(const char *s);
char *strchr(const char *s, int c);
char *strrchr(const char *s, int c);
char *strstr(const char *s, const char *find);
size_t strcspn(const char *s, const char *set);
char *strtok(char *s, const char *separators);
time_t time(time_t *t);

/* the C library's broken-down time: os.time's frame (FUN_00de65e0) keeps
 * tm_isdst 0x20 bytes into it and the whole of it in the 40 bytes between
 * rbp-0x58 and the guard at rbp-0x30, so nothing 8 bytes wide follows the
 * nine fields. 0x28 bytes. */
struct tm {
    int tm_sec;    /* +0x0 */
    int tm_min;    /* +0x4 */
    int tm_hour;   /* +0x8 */
    int tm_mday;   /* +0xc */
    int tm_mon;    /* +0x10 */
    int tm_year;   /* +0x14 */
    int tm_wday;   /* +0x18 */
    int tm_yday;   /* +0x1c */
    int tm_isdst;  /* +0x20 */
    int unknown24; /* +0x24 */
};

time_t mktime(struct tm *tm); /* NID verified as "mktime" */
double difftime(time_t end, time_t start);
clock_t clock(void);
int printf(const char *format, ...);
int sprintf(char *s, const char *format, ...);
int snprintf(char *s, size_t n, const char *format, ...);
int sscanf(const char *s, const char *format, ...);
int sscanf_s(const char *s, const char *format, ...);
int vsnprintf(char *s, size_t n, const char *format, va_list args);
int vsprintf(char *s, const char *format, va_list args);
int vsprintf_s(char *s, size_t n, const char *format,
               va_list args); /* NID verified as "vsprintf_s" */
int vfprintf(FILE *stream, const char *format, va_list args);
int vprintf(const char *format, va_list args); /* NID verified as "vprintf" */
void perror(const char *message);
int puts(const char *s);
int putchar(int c);
void srand(unsigned int seed);
/* NID verified as "rand"; its largest value is 0x3fffffff (the modulus and
 * the reciprocal 2^-30 of FUN_00dc0020) */
int rand(void);
#define RAND_MAX 0x3fffffff
char *fgets(char *s, int n, FILE *stream);
size_t fread(void *ptr, size_t size, size_t n, FILE *stream);
size_t fwrite(const void *ptr, size_t size, size_t n, FILE *stream);
int fseek(FILE *stream, long offset, int whence);
long ftell(FILE *stream);
int fflush(FILE *stream);
FILE *fopen(const char *path, const char *mode);
int fclose(FILE *stream);
/* NIDs verified as "feof", "fileno", "fstat", "mkdir" and "__error"
 * (LxcEU+ICu8U, Fm-dmyywH9Q, mqQMh1zPPT8, JGMio+21L4c, 9BcDykPmo1I). */
int feof(FILE *stream);
int fileno(FILE *stream);
int fstat(int fd, struct stat *status);
int mkdir(const char *path, unsigned short mode);
int *__error(void);
char *strerror(int error);                         /* NID verified as "strerror" */
char *setlocale(int category, const char *locale); /* NID verified as "setlocale" */
int remove(const char *path);                      /* NID verified as "remove" */
int rename(const char *from, const char *to);      /* NID verified as "rename" */
void clearerr(FILE *stream);                       /* NID verified as "clearerr" */

/* A stream position as fgetpos fills it: 0x18 bytes, the offset, then a
 * conversion state whose C++ constructor zeroes its 8-byte and its two 2-byte
 * fields (FUN_00de9b40's `fpos_t` local: the stores of 0 at +0x8 and +0x10,
 * none at +0x0; the layout of Dinkumware's fpos_t and _Mbstatet). derived
 * names. */
struct _Mbstatet {
    unsigned long _Wchar;
    unsigned short _Byte, _State;

    _Mbstatet() : _Wchar(0), _Byte(0), _State(0) {}
};

struct fpos_t {
    long _Off;
    _Mbstatet _Wstate;
};

int fgetpos(FILE *stream, fpos_t *position);                    /* NID verified as "fgetpos" */
int setvbuf(FILE *stream, char *buffer, int mode, size_t size); /* NID verified as "setvbuf" */
/* NID verified as "stat" (E6ao34wPw+U). */
int stat(const char *path, struct stat *status);
/* The C function stays a call to the end of the optimizer (lowered to a
 * mask only in instruction selection): FUN_00f85580 tests three magnitudes
 * and reloads the third component after them (0xf855ad, 0xf855c8). */
float fabsf(float x);

/* The C++ overload for a float, in line over the compiler's builtin (an
 * intrinsic from the front end, CGBuiltin.cpp:321 of 3.7.1), which the
 * optimizer may compute early: the ragdoll tasks take it once ahead of
 * their loops out of a conditional test (`vandps` at 0x13a5133). The SDK
 * header's own body is not read; derived from those bytes. */
inline float fabs(float x)
{
    return __builtin_fabsf(x);
}

/* Not an import: under the game's -ffast-math the compiler lowers it to the
 * reciprocal square root estimate and its Newton step (FUN_00f51880). */
float sqrtf(float x);
/* NIDs verified as "acosf", "asinf", "atanf", "tanf", "expf". */
float acosf(float x);
float asinf(float x);
float atanf(float x);
float tanf(float x);
float expf(float x);
/* NIDs verified as "atan2f", "fmodf", "powf", "tanhf" (FUN_00de6ee0,
 * FUN_00de7490, FUN_00de77a0, FUN_00de7c90). */
float atan2f(float y, float x);
float fmodf(float x, float y);
float powf(float x, float y);
float tanhf(float x);
/* Imports too, but under the game's -ffast-math the compiler lowers them to
 * the SSE4.1 round (`vroundss` modes 2 and 1, FUN_00de7030 and FUN_00de73b0). */
float ceilf(float x);
float floorf(float x);
double floor(double x);
/* NIDs verified as "fmin" and "fmax" (FUN_01327170): the base calls them,
 * and the game line's build keeps the calls (leaf_01327170.cpp). */
double fmin(double x, double y);
double fmax(double x, double y);
/* NIDs verified as "fminf" and "fmaxf" (config/imports.base.txt): the
 * pack conversions of the tables at 0x16c54b0 and 0x16c5500 (FUN_01327b60)
 * call them, and the game line's build keeps the calls. */
float fminf(float x, float y);
float fmaxf(float x, float y);
/* NID verified as "pow" (config/imports.base.txt; FUN_01328ca0). */
double pow(double x, double y);
/* NIDs verified as "frexpf", "ldexpf", "modff" (FUN_00dbf760, FUN_00dbf870,
 * FUN_00dbfe30). */
float frexpf(float x, int *exponent);
float ldexpf(float x, int exponent);
/* The import of NID JrwFIMzKNr0 is the NID of "ldexp" (tools/nid_names.py
 * --name ldexp; FUN_01329590 calls it with 1.0 and an int). */
double ldexp(double x, int exponent);
float modff(float x, float *whole);
/* Dinkumware's kernels behind the hyperbolic functions and the logarithms
 * (their NIDs verified as "_FCosh", "_FSinh" and "_FLog"): the hyperbolic
 * functions times y, the logarithm in base e for 0 and base 10 for 1. */
float _FCosh(float x, float y);
float _FSinh(float x, float y);
float _FLog(float x, int base);

inline float coshf(float x)
{
    return _FCosh(x, 1.0f);
}

inline float sinhf(float x)
{
    return _FSinh(x, 1.0f);
}

inline float logf(float x)
{
    return _FLog(x, 0);
}

inline float log10f(float x)
{
    return _FLog(x, 1);
}

/* The C library's float sine and cosine kernel (Dinkumware's; its NID
 * verified as "_FSin"): the sine for a quadrant offset of 0, the cosine for
 * 1; the third argument is 0 at every one of the executable's 1,709 calls. */
float _FSin(float x, unsigned int quadrantOffset, int unknown);

inline float sinf(float x)
{
    return _FSin(x, 0, 0);
}

inline float cosf(float x)
{
    return _FSin(x, 1, 0);
}

void *memalign(size_t alignment, size_t size);
/* NIDs verified as "realloc" and "reallocalign" (FUN_00ca25c0). */
void *realloc(void *p, size_t size);
void *reallocalign(void *p, size_t size, size_t alignment);
/* The C library's string-to-unsigned-long conversion (Dinkumware's, behind
 * strtoul; its NID verified as "_Stoul"). */
unsigned long _Stoul(const char *s, char **endptr, int base);
/* The C library's string-to-float conversion (Dinkumware's, behind strtof;
 * its NID verified as "_Stof"): the third argument 0 at its calls
 * (FUN_004ad530: `xor edx, edx`). */
float _Stof(const char *s, char **endptr, long exponent);

inline float strtof(const char *s, char **endptr)
{
    return _Stof(s, endptr, 0);
}

/* The C library's string-to-double conversion (Dinkumware's, behind strtod;
 * its NID verified as "_Stod"): the third argument 0 (FUN_00d9f310: `xor
 * edx, edx`). */
double _Stod(const char *s, char **endptr, long exponent);

inline double strtod(const char *s, char **endptr)
{
    return _Stod(s, endptr, 0);
}

/* atof: the same conversion with no end pointer (FUN_00b09040: `xor esi,
 * esi; xor edx, edx`). */
inline double atof(const char *s)
{
    return _Stod(s, 0, 0);
}

/* Sony's C library extension: the usable size of a block from any of its
 * spaces (its NID verified as "sceLibcMspaceMallocUsableSize"). */
size_t sceLibcMspaceMallocUsableSize(void *ptr);
/* Sony's C library spaces: an allocation from one space (the NIDs verified
 * as "sceLibcMspaceMalloc", "sceLibcMspaceCalloc", "sceLibcMspaceMemalign"). */
typedef void *SceLibcMspace;
void *sceLibcMspaceMalloc(SceLibcMspace space, size_t size);
void *sceLibcMspaceCalloc(SceLibcMspace space, size_t count, size_t size);
/* the one caller (user_malloc.cpp) passes a space and its own alignment
 * and size */
void *sceLibcMspaceMemalign(SceLibcMspace space, size_t alignment, size_t size);
/* Sony's C library spaces: a block returned to the space it came from (the
 * NID verified as "sceLibcMspaceFree"). */
void sceLibcMspaceFree(SceLibcMspace space, void *ptr);
/* An aligned block by posix_memalign's contract (the NID verified as
 * "sceLibcMspacePosixMemalign"); a space destroyed (verified as
 * "sceLibcMspaceDestroy"). */
int sceLibcMspacePosixMemalign(SceLibcMspace space, void **ptr, size_t alignment, size_t size);
int sceLibcMspaceDestroy(SceLibcMspace space);

/* Sony's C library spaces: the statistics of one space (the NIDs verified as
 * "sceLibcMspaceMallocStats" and "sceLibcMspaceMallocStatsFast"); the record
 * they fill is not read by the executable's callers traced so far. */
struct SceLibcMallocManagedSize {
    unsigned short size;    /* +0x0: the record's own size, 0x28 */
    unsigned short version; /* +0x2: 1 */
    unsigned reserved1;
    size_t maxSystemSize;     /* +0x8 */
    size_t currentSystemSize; /* +0x10 */
    size_t maxInuseSize;      /* +0x18 */
    size_t currentInuseSize;  /* +0x20 */
};

int sceLibcMspaceMallocStats(SceLibcMspace space, SceLibcMallocManagedSize *stats);
int sceLibcMspaceMallocStatsFast(SceLibcMspace space, SceLibcMallocManagedSize *stats);
/* the same of the process's own heap (the import of NID KuOuD58hqn4, which
 * tools/nid_names.py --name gives for "malloc_stats_fast"; FUN_00203850
 * prints the record's sizes in megabytes) */
int malloc_stats_fast(SceLibcMallocManagedSize *stats);
/* Dinkumware's case-mapping tables of the current locale, indexed by an
 * unsigned char (their NIDs verified as "_Getptolower" and "_Getptoupper";
 * the result is indexed directly, so the table itself, not a pointer to it). */
const short *_Getptolower(void);
const short *_Getptoupper(void);
/* Dinkumware's character class table of the current locale, indexed by an
 * unsigned char (its NID verified as "_Getpctype") */
const short *_Getpctype(void);
}

/* derived name: the C library's isspace as the units inline it: the class
 * table's entry tested against the space classes, the table fetched at each
 * test (FUN_00d9f310: `call _Getpctype; movzx eax, word [rax+rbx*2]; test
 * ax, 0x144`) */
inline int isspace(int c)
{
    return _Getpctype()[c] & 0x144;
}

/* derived name: the C library's tolower as the units inline it: EOF kept,
 * any other character the entry of the locale's table for it as an unsigned
 * char (0xe5db40 to 0xe5db54: `cmp r15, 0xff; je`, then `_Getptolower` and
 * the entry; FUN_00de2e60 is the same body out of line) */
inline int tolower(int c)
{
    if (c == -1)
        return -1;
    return _Getptolower()[static_cast<unsigned char>(c)];
}

/* The C++ library's float overloads of sin and cos (Dinkumware's <cmath>
 * calls the kernel from them directly). The compiler knows sinf and cosf as
 * pure library functions and drops a call whose result is unused; these
 * overloads are ordinary functions to it, and the calls stay (0x344450,
 * 0x3447b0). */
inline float sin(float x)
{
    return _FSin(x, 0, 0);
}

inline float cos(float x)
{
    return _FSin(x, 1, 0);
}

#endif
