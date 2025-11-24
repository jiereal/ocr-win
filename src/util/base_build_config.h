// This file adds defines about the platform we're currently building on.
// Operating System:
//     OS_WIN / OS_MACOSX / OS_IOS / OS_POSIX (MACOSX or LINUX or IOS)
// Compiler:
//     OMPILER_MSVC / COMPILER_GCC
// Processor:
//     ARCH_CPU_X86 / ARCH_CPU_X86_64 / ARCH_CPU_X86_FAMILY (X86 or X86_64)
//     ARCH_CPU_32_BITS / ARCH_CPU_64_BITS
// Byte_Order:
//     NETEASE_BIG_ENDIAN / NETEASE_LITTLE_ENDIAN

#ifndef BUILD_BUILD_CONFIG_H_
#define BUILD_BUILD_CONFIG_H_

// Define platform macro
#if defined(WIN32)
#define OS_WIN      1
#elif defined(__APPLE__) && (defined(__i386__) || defined(__ARMEL__))
#define OS_IOS      1
#elif defined(__APPLE__)
#define OS_MACOSX   1
#elif defined(__linux__)
#define OS_LINUX    1
#elif defined(__FreeBSD__)
#define OS_FREEBSD  1
#else
#error Please add support for your platform in build_config.h
#endif

#if defined(OS_MACOSX) || defined(OS_IOS) || defined(OS_LINUX) || defined(OS_FREEBSD)
#define OS_POSIX    1
#endif

#endif // BUILD_BUILD_CONFIG_H_