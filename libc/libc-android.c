/*
 * Bionic functions with no glibc/musl counterpart that Android system code (a native bridge such
 * as Berberis, for one) calls. Each one keeps bionic's contract for the case the host can't
 * reproduce, which is stated next to it.
 */

#include <errno.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/* fdsan: bionic tracks which object owns each file descriptor and reports mismatched closes. The
 * host libc has no such table, so ownership is never recorded and nothing is reported: this is
 * bionic with fdsan disabled (ANDROID_FDSAN_ERROR_LEVEL_DISABLED), and closes stay plain closes. */

enum android_fdsan_error_level {
	ANDROID_FDSAN_ERROR_LEVEL_DISABLED,
	ANDROID_FDSAN_ERROR_LEVEL_WARN_ONCE,
	ANDROID_FDSAN_ERROR_LEVEL_WARN_ALWAYS,
	ANDROID_FDSAN_ERROR_LEVEL_FATAL,
};

static _Atomic enum android_fdsan_error_level fdsan_error_level = ANDROID_FDSAN_ERROR_LEVEL_DISABLED;

uint64_t android_fdsan_create_owner_tag(int type, uint64_t tag)
{
	if (tag == 0)
		return 0;
	// same layout as bionic: the type in the top byte, the tag's low 56 bits below it
	return ((uint64_t)(type & 0xff) << 56) | (tag & ((UINT64_C(1) << 56) - 1));
}

void android_fdsan_exchange_owner_tag(int fd, uint64_t expected_tag, uint64_t new_tag)
{
}

uint64_t android_fdsan_get_owner_tag(int fd)
{
	return 0;
}

int android_fdsan_close_with_tag(int fd, uint64_t tag)
{
	return close(fd);
}

enum android_fdsan_error_level android_fdsan_get_error_level(void)
{
	return fdsan_error_level;
}

enum android_fdsan_error_level android_fdsan_set_error_level(enum android_fdsan_error_level new_level)
{
	return atomic_exchange(&fdsan_error_level, new_level);
}

/* The app's targetSdkVersion, which the runtime sets; until then bionic answers the platform's
 * own API level, which is what ro.build.version.sdk says here. */

int __system_property_get(const char *name, char *value);

static _Atomic int target_sdk_version = 0;

void android_set_application_target_sdk_version(int target)
{
	target_sdk_version = target;
}

int android_get_application_target_sdk_version(void)
{
	char value[92];

	if (target_sdk_version > 0)
		return target_sdk_version;
	if (__system_property_get("ro.build.version.sdk", value) > 0)
		return atoi(value);
	return 0;
}

/* glibc fortifies pread but not pwrite, so this one has no host counterpart */
ssize_t bionic___pwrite_chk(int fd, const void *buf, size_t count, off_t offset, size_t buf_size)
{
	if (__builtin_expect(count > buf_size, 0)) {
		fprintf(stderr, "pwrite: prevented read past end of buffer\n");
		abort();
	}
	return pwrite(fd, buf, count, offset);
}

const char *bionic_getprogname(void)
{
	return program_invocation_short_name;
}
