#ifndef FILEMAN_VERSIONTAGGING_HPP
#define FILEMAN_VERSIONTAGGING_HPP

#include <QtCore/qcompilerdetection.h>
#include <QtCore/qtypes.h>

#include <fileman_configmacros.hpp>

/*
 * Explanation
 *
 * This file causes all libraries, plugins, and applications that #include this file to
 * automatically pull in a symbol found in FileMan that encodes the current FileMan version number
 * at the time of compilation. The relocation is designed so that it's impossible for the dynamic
 * linker to perform lazy binding. Instead, it must resolve at load time or fail. That way,
 * attempting to load such a library or plugin while an older FileMan is loaded will fail.
 * Similarly, if an older FileMan is found when launching an application, the application will fail
 * to launch.
 *
 * It's also possible to inspect which version is required by decoding the .fileman_version section.
 * The second pointer-sized variable is the required version, for example, for FileMan 3.2.1:
 *
 *      Hex dump of section [18] '.fileman_version', 16 bytes at offset 0x1ee48:
 *        0x00000000 b0ffffff ffffffff 01020300 00000000 ................
 *                                     ^^^^^^^^ ^^^^^^^^
 *
 * There will only be one copy of the section in the output library or application.
 *
 * This functionality can be disabled by defining FM_NO_VERSION_TAGGING. It's disabled if FileMan
 * was built statically.
 *
 * Windows notes:
 *
 *  On Windows, the address of a __declspec(dllimport) variable is not a  constant expression,
 * unlike Unix systems. So we instead use the address of the import variable, which is created by
 * prefixing the external name with  "__imp_". Using that variable causes an import of the
 * corresponding symbol from FileMan DLL.
 *
 *  With MinGW (GCC and Clang), we use a C++17 inline variable, so the compiler and linker
 * automatically merge the variables. The "used" __attribute__ tells the compiler to always emit
 * that variable, whether it's used or not.
 *
 *  MSVC has no equivalent to that attribute, so instead we create an extern const variable and tell
 * the linker to merge them all via
 *  __declspec(selectany).
 *
 * Unix notes:
 *
 *  On Unix, we use the same C++17 inline variable solution as MinGW, but we don't need the "__imp_"
 * trick.
 *
 *  Additionally, on ELF systems like Linux and FreeBSD, the symbol in question is simply
 * "fileman_version_tag" in both FileMan and in this ELF module, but it has an ELF version attached
 * to it (see fileman_versiontagging.cpp). That way, the error message from the dynamic linker will
 * say it can't find version "FileMan_3.x".
 */

#if !defined(FM_NO_VERSION_TAGGING) && (defined(FM_BUILD_LIB) || defined(FM_STATIC))
#  define FM_NO_VERSION_TAGGING
#endif

namespace FileManTaggingPrivate {
struct alignas(16) VersionTag // NOLINT(*magic-numbers)
{
    const void *symbol;
    quintptr    version;
    constexpr explicit VersionTag(const void *sym, int currentVersion = FM_VERSION)
        : symbol(sym), version(currentVersion)
    {
    }
};
} // namespace FileManTaggingPrivate

#if defined(Q_OS_WIN)
#  ifdef Q_PROCESSOR_X86_32
//   32-bit x86 convention does prepend a _
#    define FM_MANGLE_IMPORT_PREFIX _imp__
#  else
//   Calling convention on other architectures does not prepend a _
#    define FM_MANGLE_IMPORT_PREFIX __imp_
#  endif
#  if defined(Q_CC_MSVC_ONLY)
#    pragma section(".fileman_version", read, shared)
#    define FM_VERSION_TAG_SECTION   __declspec(allocate(".fileman_version"))
#    define FM_VERSION_TAG_ATTRIBUTE __declspec(selectany) extern const
#  else
#    define FM_VERSION_TAG_ATTRIBUTE __attribute__((used)) constexpr inline
#  endif
#  define FM_VERSION_TAG2(sym, imp)                   \
      extern "C" const char *const imp;               \
      FM_VERSION_TAG_ATTRIBUTE FM_VERSION_TAG_SECTION \
              FileManTaggingPrivate::VersionTag sym##_used(&imp)
#  define FM_VERSION_TAG(sym, imp) FM_VERSION_TAG2(sym, imp)
#elif defined(Q_CC_GNU) && __has_attribute(used)
#  ifdef Q_OS_DARWIN
#    define FM_VERSION_TAG_SECTION __attribute__((section("__DATA,.fileman_version")))
#  endif
#  define FM_VERSION_TAG_ATTRIBUTE __attribute__((visibility("hidden"), used))
// NOLINTBEGIN(*macro-parentheses)
#  define FM_VERSION_TAG(sym, imp)             \
      extern "C" Q_DECL_IMPORT const char sym; \
      FM_VERSION_TAG_ATTRIBUTE                 \
      FM_VERSION_TAG_SECTION constexpr inline FileManTaggingPrivate::VersionTag sym##_use(&(sym))
// NOLINTEND(*macro-parentheses)
#endif

// NOLINTBEGIN(*macro-usage)
#ifdef Q_OF_ELF
#  define FM_VERSION_TAG_SYMBOL(prefix, sym, m, n) sym
#else
#  define FM_VERSION_TAG_SYMBOL2(prefix, sym, m, n) prefix##sym##_##m##_##n
#  define FM_VERSION_TAG_SYMBOL(prefix, sym, m, n)  FM_VERSION_TAG_SYMBOL2(prefix, sym, m, n)
#endif
// NOLINTEND(*macro-usage)

#if defined(FM_VERSION_TAG) && !defined(FM_NO_VERSION_TAGGING)
#  ifndef FM_VERSION_TAG_SECTION
#    define FM_VERSION_TAG_SECTION __attribute__((section(".fileman_version")))
#  endif
#  define FM_MANGLED_VERSION_TAG_IMPORT                                                     \
      FM_VERSION_TAG_SYMBOL(FM_MANGLE_IMPORT_PREFIX, fileman_version_tag, FM_VERSION_MAJOR, \
                            FM_VERSION_MINOR)
#  define FM_MANGLED_VERSION_TAG \
      FM_VERSION_TAG_SYMBOL(, fileman_version_tag, FM_VERSION_MAJOR, FM_VERSION_MINOR)

FM_VERSION_TAG(FM_MANGLED_VERSION_TAG, FM_MANGLED_VERSION_TAG_IMPORT);

#  undef FM_MANGLED_VERSION_TAG
#  undef FM_MANGLED_VERSION_TAG_IMPORT
#  undef FM_VERSION_TAG_SECTION
#endif

#endif /* FILEMAN_VERSIONTAGGING_HPP */