#pragma once
#ifndef PATH_MAX
#define PATH_MAX 1024
#endif
#ifndef _WIN32
#define __forceinline inline __attribute__((always_inline))
#endif
#if defined(_MSC_VER) && !defined(__clang__)
#include <intrin.h>
#define __builtin_trap() __debugbreak()
#endif
