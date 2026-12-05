#include <errno.h>
#include <stdint.h>
#include <locale.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

// this seems to not be a stable ABI, so hopefully nobody treats it as such
// FIXME: move this out into it's own file whenever we get to implementing it more properly
struct prop_info {
	const char *name;
};

#define PROP_NAME_MAX  32
#define PROP_VALUE_MAX 92

int __system_property_get(const char *name, char *value);

/* The value of the property @name, or -1 for a property that is not set. */
static int property_value(const char *name, char *value)
{
	int length = __system_property_get(name, value);

	if (length > 0)
		return length;
	if (!strcmp(name, "ro.build.fingerprint")) {
		*value = '\0'; // there is no good reason that apps should need this, so just return an empty string
		return 0;
	}
	return -1;
}

/* NULL for a property that is not set, as on Android: a caller tells "unset" from "empty" by it */
const struct prop_info *bionic___system_property_find(const char *name)
{
	char value[PROP_VALUE_MAX];
	struct prop_info *ret;

	if (property_value(name, value) < 0)
		return NULL;
	ret = malloc(sizeof(struct prop_info));
	ret->name = name;
	return ret;
}

int bionic___system_property_read(const struct prop_info *prop_info, char *name, char *value)
{
	char buffer[PROP_VALUE_MAX];
	int length;

	if (name)
		strncpy(name, prop_info->name, PROP_NAME_MAX);
	length = property_value(prop_info->name, value ? value : buffer);
	return length < 0 ? 0 : length;
}

void bionic___system_property_read_callback(const struct prop_info *prop_info,
                                            void (*callback)(void *cookie, const char *name, const char *value, uint32_t serial),
                                            void *cookie)
{
	char value[PROP_VALUE_MAX];

	bionic___system_property_read(prop_info, NULL, value);
	callback(cookie, prop_info->name, value, 0); // values never change: serial 0
}

/* there is no property area to enumerate: every lookup goes through bionic___system_property_find */
int bionic___system_property_foreach(void (*propfn)(const struct prop_info *prop_info, void *cookie), void *cookie)
{
	return 0;
}

const struct prop_info *bionic___system_property_find_nth(unsigned n)
{
	return NULL;
}

/*
 * The properties are fixed for the life of the process and nothing serves them: there is no
 * property area to map or write, and no property service to ask for a change. So every serial is
 * 0, a change is never seen, and writers fail as they do on Android when the service is gone.
 */

int bionic___system_properties_init(void)
{
	return 0;
}

int bionic___system_property_set_filename(const char *filename)
{
	return -1;
}

int bionic___system_property_area_init(void)
{
	return -1;
}

uint32_t bionic___system_property_area_serial(void)
{
	return 0;
}

uint32_t bionic___system_property_serial(const struct prop_info *prop_info)
{
	return 0;
}

int bionic___system_property_add(const char *name, unsigned name_length, const char *value, unsigned value_length)
{
	return -1;
}

int bionic___system_property_update(struct prop_info *prop_info, const char *value, unsigned value_length)
{
	return -1;
}

int bionic___system_property_set(const char *name, const char *value)
{
	return -1;
}

/* Waits like bionic for a serial other than @old_serial; with serials fixed at 0, that is only
 * ever true at once (a caller holding a stale serial) or never (until the timeout). */
static bool wait_for_serial_change(uint32_t old_serial, uint32_t *new_serial, const struct timespec *timeout)
{
	if (old_serial != 0) {
		if (new_serial)
			*new_serial = 0;
		return true;
	}
	if (!timeout) {
		for (;;)
			pause();
	}
	struct timespec remaining = *timeout;
	while (nanosleep(&remaining, &remaining) == -1 && errno == EINTR)
		;
	return false;
}

bool bionic___system_property_wait(const struct prop_info *prop_info, uint32_t old_serial, uint32_t *new_serial,
                                   const struct timespec *timeout)
{
	return wait_for_serial_change(old_serial, new_serial, timeout);
}

uint32_t bionic___system_property_wait_any(uint32_t old_serial)
{
	uint32_t new_serial = 0;

	wait_for_serial_change(old_serial, &new_serial, NULL);
	return new_serial;
}

// actually misc stuff

void android_set_abort_message(const char *msg)
{
	printf("android_set_abort_message called: '%s'\n", msg);
	//	exit(1);
}

// setlocale is a bit special on bionic, try to mimic the behavior
char *bionic_setlocale(int category, const char *locale)
{
	if(!locale)
		return setlocale(category, NULL);

	// list of allowed locales from bionic
	if (!strcmp(locale, "") ||
	    !strcmp(locale, "C.UTF-8") ||
	    !strcmp(locale, "en_US.UTF-8")) {
		return setlocale(category, "C.UTF-8");
	} else if (!strcmp(locale, "C") ||
		   !strcmp(locale, "POSIX")) {
		return setlocale(category, "C");
	} else {
		errno = ENOENT;
		return NULL;
	}
}

/* Android has no HOME. The host's HOME stays hidden from apps, but a HOME that the app set itself
 * (SuperTuxKart does: setenv("HOME", <data dir>/home)) must be returned, or the app dereferences NULL. */
static char *host_home;

__attribute__((constructor)) static void remember_host_home(void) {
	const char *home = getenv("HOME");
	if(home)
		host_home = strdup(home);
}

char *bionic_getenv(const char *name) {
	if(!name) {
		printf("!!! NULL passed to %s\n", __func__);
		return NULL;
	}

	if(!strcmp(name, "HOME")) {
		char *home = getenv("HOME");
		if(home && host_home && !strcmp(home, host_home))
			return NULL;
		return home;
	}

	/* no point returning anything else, apps mix this with using hardcoded paths */
	if(!strcmp(name, "ANDROID_ROOT"))
		return "/system";

	return getenv(name);
}

/* __gnu_strerror_r emulates glibc's strerror_r.
 * to make sure we get that, we define _GNU_SOURCE.
 * musl doesn't have any way to get the glibc behavior. */

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

char* bionic___gnu_strerror_r(int error_number, char* buf, size_t buf_len) {
#ifdef __GLIBC__
	return strerror_r(error_number, buf, buf_len);
#else // musl, or something else POSIX compliant
	int saved_errno = errno;
	strerror_r(error_number, buf, buf_len);
	errno = saved_errno;
	return buf;
#endif
}
