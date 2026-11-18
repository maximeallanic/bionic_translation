/*
 * Android-only libc entry points with nothing behind them on a desktop host:
 * malloc tuning and heap walking, crash details for tombstones, and per-network name lookup.
 * Each keeps bionic's contract, so a caller that checks results gets the
 * answer it would get on Android when the facility is unavailable.
 */

#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

/* The options are bionic allocator internals (limits, heap tagging, GWP-ASan, ...),
 * which glibc's allocator does not have: every one is unsupported, as bionic
 * reports an opcode it does not know. */
bool android_mallopt(int opcode, void *arg, size_t arg_size)
{
	errno = ENOTSUP;
	return false;
}

/*
 * Heap walking (libmemunreachable and the like): glibc's allocator cannot enumerate its chunks, so
 * malloc_iterate fails as bionic's does without allocator support. malloc_disable/malloc_enable
 * exist to keep the heap still while it is walked; with no walk possible, holding allocations off
 * would only risk deadlocking the caller, so they do nothing.
 */
int malloc_iterate(uintptr_t base, size_t size, void (*callback)(uintptr_t base, size_t size, void *arg), void *arg)
{
	errno = ENOTSUP;
	return -1;
}

void malloc_disable(void)
{
}

void malloc_enable(void)
{
}

/*
 * Crash details are name/data pairs debuggerd copies into a tombstone. There is
 * no debuggerd here, but the registry still behaves as bionic's: each detail is
 * a handle the caller updates and unregisters.
 */
typedef struct crash_detail_t {
	const void *name;
	size_t name_size;
	const void *data;
	size_t data_size;
} crash_detail_t;

crash_detail_t *android_crash_detail_register(const void *name, size_t name_size, const void *data, size_t data_size)
{
	crash_detail_t *detail = malloc(sizeof(*detail));

	if (!detail)
		return NULL;
	*detail = (crash_detail_t){.name = name, .name_size = name_size, .data = data, .data_size = data_size};
	return detail;
}

void android_crash_detail_unregister(crash_detail_t *detail)
{
	free(detail);
}

void android_crash_detail_replace_data(crash_detail_t *detail, const void *data, size_t data_size)
{
	detail->data = data;
	detail->data_size = data_size;
}

void android_crash_detail_replace_name(crash_detail_t *detail, const void *name, size_t name_size)
{
	detail->name = name;
	detail->name_size = name_size;
}

/*
 * Lookups on a given Android network (netid, socket mark, or a whole network
 * context). The host has a single resolver configuration, so they are the
 * plain lookup, with bionic's addrinfo layout (see bionic_getaddrinfo).
 */
struct bionic_addrinfo;
struct android_net_context;

int bionic_getaddrinfo(const char *hostname, const char *servname, const struct bionic_addrinfo *hints,
                       struct bionic_addrinfo **res);

int android_getaddrinfofornet(const char *hostname, const char *servname, const struct bionic_addrinfo *hints,
                              unsigned netid, unsigned mark, struct bionic_addrinfo **res)
{
	return bionic_getaddrinfo(hostname, servname, hints, res);
}

int android_getaddrinfofornetcontext(const char *hostname, const char *servname, const struct bionic_addrinfo *hints,
                                     const struct android_net_context *netcontext, struct bionic_addrinfo **res)
{
	return bionic_getaddrinfo(hostname, servname, hints, res);
}
