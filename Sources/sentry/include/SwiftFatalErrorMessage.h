// SPDX-License-Identifier: BSD-3-Clause

#ifndef sentry_native_include_Sentry_SwiftFatalErrorMessage_hh
#define sentry_native_include_Sentry_SwiftFatalErrorMessage_hh

#include <sentry.h>

#ifdef _WIN32

// These two functions are C as well as C++ for Clang, which is what imports
// this header into Swift, so that a Swift module which imports it (every
// module which imports SwiftSentry does) need not enable C++ interoperability
// for it.

static inline void *getFatalErrorMessageHandle(void) {
  // Docs: "The GetModuleHandle function returns a handle to a mapped module without incrementing its reference count"
  // So we don't need to close it.
  HMODULE hSwiftCore = GetModuleHandleA("swiftCore.dll");
  if (!hSwiftCore) { return 0; }
  // swift_getFatalErrorMessageBuffer returns a std::atomic<const char *> *.
  void *(*pGetBuf)(void) = (void *(*)(void))GetProcAddress(
      hSwiftCore, "swift_getFatalErrorMessageBuffer");
  // Note swift_getFatalErrorMessageBuffer isn't exported in older
  // versions of the Swift toolchain. So it may not exist.
  if (!pGetBuf) { return 0; }
  return pGetBuf();
}

static inline const char *loadFatalErrorMessageBuffer(void *handle) {
  if (!handle) { return 0; }
  // std::atomic<const char *>::load(), which a C header cannot name: an
  // atomic pointer is the pointer, and this builtin of Clang's and GCC's is
  // the same sequentially consistent read.
  return __atomic_load_n((const char *const *)handle, __ATOMIC_SEQ_CST);
}

#endif // _WIN32

#endif
