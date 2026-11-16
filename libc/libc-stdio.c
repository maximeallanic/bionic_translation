#include <mntent.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdio_ext.h>
#include <wchar.h>

#include "libc-stdio.h"

// Bionic standard stream support pre-M Android
// Post-M it's saner and they point to stdin/stdout/stderr symbols instead
const struct bionic___sFILE bionic___sF[3] = {
    {{'s', 't', 'd', 'i', 'n'}},
    {{'s', 't', 'd', 'o', 'u', 't'}},
    {{'s', 't', 'd', 'e', 'r', 'r'}}};

// these only exist in bionic AFAICT

int __srget(FILE *fp)
{
	return fgetc(bionic_file_to_glibc_file(fp));
}

int __swbuf(int c, FILE *fp)
{
	return fputc(c, bionic_file_to_glibc_file(fp));
}

// libstdc++ uses these directly for standard streams, thus we need to wrap em
// and IO_file wraps aren't enough.

int bionic_fflush(FILE *f)
{
	return fflush(bionic_file_to_glibc_file(f));
}

size_t
bionic_fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream)
{
	return fwrite(ptr, size, nmemb, bionic_file_to_glibc_file(stream));
}

int bionic_putc(int ch, FILE *f)
{
	return putc(ch, bionic_file_to_glibc_file(f));
}

// Every other function that takes a FILE * must translate bionic's pre-M
// standard streams too: glibc dereferences the FILE (and validates its vtable
// since 2.24), so passing &__sF[2] straight through aborts the process.

ssize_t bionic_getline(char **lineptr, size_t *n, FILE *stream)
{
	return getline(lineptr, n, bionic_file_to_glibc_file(stream));
}

ssize_t bionic_getdelim(char **lineptr, size_t *n, int delimiter, FILE *stream)
{
	return getdelim(lineptr, n, delimiter, bionic_file_to_glibc_file(stream));
}

char * bionic_fgets(char *s, int count, FILE *stream)
{
	return fgets(s, count, bionic_file_to_glibc_file(stream));
}

wchar_t * bionic_fgetws(wchar_t *ws, int count, FILE *stream)
{
	return fgetws(ws, count, bionic_file_to_glibc_file(stream));
}

char * bionic_fgets_unlocked(char *s, int count, FILE *stream)
{
	return fgets_unlocked(s, count, bionic_file_to_glibc_file(stream));
}

wchar_t * bionic_fgetws_unlocked(wchar_t *ws, int count, FILE *stream)
{
	return fgetws_unlocked(ws, count, bionic_file_to_glibc_file(stream));
}

int bionic_endmntent(FILE *stream)
{
	return endmntent(bionic_file_to_glibc_file(stream));
}

struct mntent * bionic_getmntent(FILE *stream)
{
	return getmntent(bionic_file_to_glibc_file(stream));
}

struct mntent * bionic_getmntent_r(FILE *stream, struct mntent *result, char *buffer, int bufsize)
{
	return getmntent_r(bionic_file_to_glibc_file(stream), result, buffer, bufsize);
}

int bionic_addmntent(FILE *stream, const struct mntent *mnt)
{
	return addmntent(bionic_file_to_glibc_file(stream), mnt);
}

int bionic_setvbuf(FILE *stream, char *buf, int mode, size_t size)
{
	return setvbuf(bionic_file_to_glibc_file(stream), buf, mode, size);
}

void bionic_setbuf(FILE *stream, char *buf)
{
	setbuf(bionic_file_to_glibc_file(stream), buf);
}

void bionic_setbuffer(FILE *stream, char *buf, size_t size)
{
	setbuffer(bionic_file_to_glibc_file(stream), buf, size);
}

void bionic_setlinebuf(FILE *stream)
{
	setlinebuf(bionic_file_to_glibc_file(stream));
}

int bionic___flbf(FILE *stream)
{
	return __flbf(bionic_file_to_glibc_file(stream));
}

size_t bionic___fbufsize(FILE *stream)
{
	return __fbufsize(bionic_file_to_glibc_file(stream));
}

size_t bionic___fpending(FILE *stream)
{
	return __fpending(bionic_file_to_glibc_file(stream));
}

int bionic_fclose(FILE *stream)
{
	return fclose(bionic_file_to_glibc_file(stream));
}

int bionic_fprintf(FILE *restrict f, const char *restrict fmt, ...)
{
	int ret;
	va_list ap;
	va_start(ap, fmt);
	ret = vfprintf(bionic_file_to_glibc_file(f), fmt, ap);
	va_end(ap);
	return ret;
}

int bionic_vfprintf(FILE *stream, const char *template, va_list ap)
{
	return vfprintf(bionic_file_to_glibc_file(stream), template, ap);
}

int bionic_vfwprintf(FILE *stream, const wchar_t *template, va_list ap)
{
	return vfwprintf(bionic_file_to_glibc_file(stream), template, ap);
}

int bionic_fgetc(FILE *stream)
{
	return fgetc(bionic_file_to_glibc_file(stream));
}

wint_t bionic_fgetwc(FILE *stream)
{
	return fgetwc(bionic_file_to_glibc_file(stream));
}

int bionic_fgetc_unlocked(FILE *stream)
{
	return fgetc_unlocked(bionic_file_to_glibc_file(stream));
}

wint_t bionic_fgetwc_unlocked(FILE *stream)
{
	return fgetwc_unlocked(bionic_file_to_glibc_file(stream));
}

int bionic_getc(FILE *stream)
{
	return getc(bionic_file_to_glibc_file(stream));
}

wint_t bionic_getwc(FILE *stream)
{
	return getwc(bionic_file_to_glibc_file(stream));
}

int bionic_getc_unlocked(FILE *stream)
{
	return getc_unlocked(bionic_file_to_glibc_file(stream));
}

wint_t bionic_getwc_unlocked(FILE *stream)
{
	return getwc_unlocked(bionic_file_to_glibc_file(stream));
}

int bionic_getw(FILE *stream)
{
	return getw(bionic_file_to_glibc_file(stream));
}

void bionic_flockfile(FILE *stream)
{
	flockfile(bionic_file_to_glibc_file(stream));
}

int bionic_ftrylockfile(FILE *stream)
{
	return ftrylockfile(bionic_file_to_glibc_file(stream));
}

void bionic_funlockfile(FILE *stream)
{
	funlockfile(bionic_file_to_glibc_file(stream));
}

int bionic___fsetlocking(FILE *stream, int type)
{
	return __fsetlocking(bionic_file_to_glibc_file(stream), type);
}

void bionic_clearerr(FILE *stream)
{
	clearerr(bionic_file_to_glibc_file(stream));
}

void bionic_clearerr_unlocked(FILE *stream)
{
	clearerr_unlocked(bionic_file_to_glibc_file(stream));
}

int bionic_fflush_unlocked(FILE *stream)
{
	return fflush_unlocked(bionic_file_to_glibc_file(stream));
}

void bionic___fpurge(FILE *stream)
{
	__fpurge(bionic_file_to_glibc_file(stream));
}

int bionic_feof(FILE *stream)
{
	return feof(bionic_file_to_glibc_file(stream));
}

int bionic_feof_unlocked(FILE *stream)
{
	return feof_unlocked(bionic_file_to_glibc_file(stream));
}

int bionic_ferror(FILE *stream)
{
	return ferror(bionic_file_to_glibc_file(stream));
}

int bionic_ferror_unlocked(FILE *stream)
{
	return ferror_unlocked(bionic_file_to_glibc_file(stream));
}

int bionic_fputc(int c, FILE *stream)
{
	return fputc(c, bionic_file_to_glibc_file(stream));
}

wint_t bionic_fputwc(wchar_t wc, FILE *stream)
{
	return fputwc(wc, bionic_file_to_glibc_file(stream));
}

int bionic_fputc_unlocked(int c, FILE *stream)
{
	return fputc_unlocked(c, bionic_file_to_glibc_file(stream));
}

wint_t bionic_fputwc_unlocked(wchar_t wc, FILE *stream)
{
	return fputwc_unlocked(wc, bionic_file_to_glibc_file(stream));
}

wint_t bionic_putwc(wchar_t wc, FILE *stream)
{
	return putwc(wc, bionic_file_to_glibc_file(stream));
}

int bionic_putc_unlocked(int c, FILE *stream)
{
	return putc_unlocked(c, bionic_file_to_glibc_file(stream));
}

wint_t bionic_putwc_unlocked(wchar_t wc, FILE *stream)
{
	return putwc_unlocked(wc, bionic_file_to_glibc_file(stream));
}

int bionic_fputs(const char *s, FILE *stream)
{
	return fputs(s, bionic_file_to_glibc_file(stream));
}

int bionic_fputws(const wchar_t *ws, FILE *stream)
{
	return fputws(ws, bionic_file_to_glibc_file(stream));
}

int bionic_fputs_unlocked(const char *s, FILE *stream)
{
	return fputs_unlocked(s, bionic_file_to_glibc_file(stream));
}

int bionic_fputws_unlocked(const wchar_t *ws, FILE *stream)
{
	return fputws_unlocked(ws, bionic_file_to_glibc_file(stream));
}

int bionic_putw(int w, FILE *stream)
{
	return putw(w, bionic_file_to_glibc_file(stream));
}

int bionic_ungetc(int c, FILE *stream)
{
	return ungetc(c, bionic_file_to_glibc_file(stream));
}

wint_t bionic_ungetwc(wint_t wc, FILE *stream)
{
	return ungetwc(wc, bionic_file_to_glibc_file(stream));
}

int bionic_pclose(FILE *stream)
{
	return pclose(bionic_file_to_glibc_file(stream));
}

long int bionic_ftell(FILE *stream)
{
	return ftell(bionic_file_to_glibc_file(stream));
}

int bionic_fseek(FILE *stream, long int offset, int whence)
{
	return fseek(bionic_file_to_glibc_file(stream), offset, whence);
}

void bionic_rewind(FILE *stream)
{
	rewind(bionic_file_to_glibc_file(stream));
}

FILE * bionic_freopen(const char *filename, const char *opentype, FILE *stream)
{
	return freopen(filename, opentype, bionic_file_to_glibc_file(stream));
}

int bionic___freadable(FILE *stream)
{
	return __freadable(bionic_file_to_glibc_file(stream));
}

int bionic___fwritable(FILE *stream)
{
	return __fwritable(bionic_file_to_glibc_file(stream));
}

int bionic___freading(FILE *stream)
{
	return __freading(bionic_file_to_glibc_file(stream));
}

int bionic___fwriting(FILE *stream)
{
	return __fwriting(bionic_file_to_glibc_file(stream));
}

int bionic_fileno(FILE *stream)
{
	return fileno(bionic_file_to_glibc_file(stream));
}

int bionic_fileno_unlocked(FILE *stream)
{
	return fileno_unlocked(bionic_file_to_glibc_file(stream));
}

size_t bionic_fread(void *data, size_t size, size_t count, FILE *stream)
{
	return fread(data, size, count, bionic_file_to_glibc_file(stream));
}

size_t bionic_fread_unlocked(void *data, size_t size, size_t count, FILE *stream)
{
	return fread_unlocked(data, size, count, bionic_file_to_glibc_file(stream));
}

size_t bionic_fwrite_unlocked(const void *data, size_t size, size_t count, FILE *stream)
{
	return fwrite_unlocked(data, size, count, bionic_file_to_glibc_file(stream));
}

int bionic_fgetpos(FILE *stream, fpos_t *position)
{
	return fgetpos(bionic_file_to_glibc_file(stream), position);
}

int bionic_fsetpos(FILE *stream, const fpos_t *position)
{
	return fsetpos(bionic_file_to_glibc_file(stream), position);
}

int bionic_fscanf(FILE *restrict stream, const char *restrict format, ...)
{
	int ret;
	va_list ap;
	va_start(ap, format);
	ret = vfscanf(bionic_file_to_glibc_file(stream), format, ap);
	va_end(ap);
	return ret;
}

int bionic_vfscanf(FILE *stream, const char *template, va_list ap)
{
	return vfscanf(bionic_file_to_glibc_file(stream), template, ap);
}

int bionic_vfwscanf(FILE *stream, const wchar_t *template, va_list ap)
{
	return vfwscanf(bionic_file_to_glibc_file(stream), template, ap);
}

int bionic_fwide(FILE *stream, int mode)
{
	return fwide(bionic_file_to_glibc_file(stream), mode);
}

#ifdef __GLIBC__

// Wrapping internal glibc VTABLE functions to handle bionic's pre-M crap
// We define __real_IO_file_xsputn in libc.c so linker will link our library,
// it's not used however for anything.

// no such luck with bionic, we need to wrap every single function that gets passed a FILE *

extern size_t __real_IO_file_xsputn(FILE *f, const void *buf, size_t n);

size_t __wrap_IO_file_xsputn(FILE *f, const void *buf, size_t n)
{
	return __real_IO_file_xsputn(bionic_file_to_glibc_file(f), buf, n);
}

#endif
