/*
 * bionic's pthread_cleanup_push/pop, on glibc's cleanup buffers.
 *
 * The pthread_cleanup_push/pop macros of bionic's <pthread.h> call these with a
 * __pthread_cleanup_t the caller keeps on its stack. Its fields are private to
 * libc, and it is smaller than glibc's struct _pthread_cleanup_buffer, so the
 * glibc buffer is allocated here and the bionic record only points to it. glibc
 * then runs the handlers at pthread_exit and cancellation, as bionic would.
 */

#include <pthread.h>
#include <stdlib.h>

/* Exported by glibc (GLIBC_2.2.5, GLIBC_2.34); <pthread.h> only declares them for the
 * pthread_cleanup_* macros it builds without unwinding. */
extern void _pthread_cleanup_push(struct _pthread_cleanup_buffer *buffer, void (*routine)(void *), void *arg);
extern void _pthread_cleanup_pop(struct _pthread_cleanup_buffer *buffer, int execute);

/* bionic's layout, from its <pthread.h> */
typedef struct bionic_pthread_cleanup_t {
	struct bionic_pthread_cleanup_t *prev; /* used here for the glibc buffer */
	void (*routine)(void *);
	void *arg;
} bionic_pthread_cleanup_t;

void bionic___pthread_cleanup_push(bionic_pthread_cleanup_t *c, void (*routine)(void *), void *arg)
{
	struct _pthread_cleanup_buffer *buffer = malloc(sizeof(*buffer));

	if (!buffer)
		abort(); /* bionic's push cannot fail: no handler would be a silent leak or worse */
	c->routine = routine;
	c->arg = arg;
	c->prev = (bionic_pthread_cleanup_t *)buffer;
	_pthread_cleanup_push(buffer, routine, arg);
}

void bionic___pthread_cleanup_pop(bionic_pthread_cleanup_t *c, int execute)
{
	struct _pthread_cleanup_buffer *buffer = (struct _pthread_cleanup_buffer *)c->prev;

	_pthread_cleanup_pop(buffer, execute);
	free(buffer);
}
