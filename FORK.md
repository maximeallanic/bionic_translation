# This fork (branch `atl-m3e`)

bionic_translation translates the Android (bionic) libc and linker for a glibc/musl host. This branch adds:

* **Host side of an Android native bridge** (entry points the Berberis libc proxy binds, libm mapping, heap-walk entry points).
* `libc`: standard streams `&__sF[n]` translated in every `FILE` function on glibc; handlers installed through libsigchain when loaded; `getenv` returning a `HOME` the app set; `dlsym(RTLD_DEFAULT)` and `dlopen(NULL)` fall back to the host (Dart ffi).
* `pthread`: `pthread_attr_setstack` was exported under a misspelled name (`bionic_pthread_attr_settstack`); guardsize, inheritsched, scope wrappers; `sem_getvalue` reads the real semaphore.
* `linker`: also reads the `cfg.d` installed with the linker.

## Status

* Beta. Written and tested on one machine (HP Dragonfly Chromebook "Redrix", Debian, GNOME) by Maxime Allanic with an AI assistant (Claude, Anthropic); every change was reviewed and tested by the author. Not tested on other hardware or distributions.
* The branch `atl-m3e` is upstream `master` (merged at 6253dec, 2026-12-06) plus our commits. `master` of this repository mirrors upstream untouched. Upstream is https://gitlab.com/android_translation_layer/bionic_translation : bugs in code that is not listed above belong there.
* Where upstream implemented the same thing (android.preference framework, AlertDialog.setView, the j.l.Object invoke-interface fix, wolfssljni sessions) the upstream version wins; where ours adds to it, ours is kept on top.
* Licence: unchanged from upstream (see LICENSE files in the tree).

## How this branch is kept

`atl-m3e` is rebuilt by merging upstream `master` into our work; history of our commits is preserved (author: the noreply address of the GitHub account).
