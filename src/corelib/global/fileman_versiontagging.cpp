#include <QtCore/qglobal.h>

#include <fileman_versiontagging.hpp>

extern "C" {
#define SYM  fileman_version_tag
#define SSYM QT_STRINGIFY(SYM)

// With compilers that have the "alias" attribute, the macro creates a global variable
// "fileman_version_tag_M_m" (M: major, m: minor) as an alias to either fileman_version_tag or
// _fileman_version_tag. Everywhere else, we simply create a new global variable
// fileman_version_tag_M_m without aliasing to a single variable.
//
// Additionally, on systems using ELF binaries (Linux, FreeBSD, etc.), we create ELF versions by way
// of the .symver assembly directive[1].
//
// Unfortunately, Clang on Darwin systems says it supports the "alias" attribute, but fails when
// used. That's a Clang bug (as of XCode 12).
//
// [1] https://sourceware.org/binutils/docs/as/Symver.html

#if defined(Q_CC_GNU) && defined(Q_OF_ELF) && !defined(FM_STATIC)
#  define make_versioned_symbol2(sym, m, n, separator)                                            \
      FM_EXPORT extern __attribute__((alias("_" SSYM))) const char sym##_##m##_##n;               \
      asm(".symver " QT_STRINGIFY(sym) "_" QT_STRINGIFY(m) "_" QT_STRINGIFY(n) ", " QT_STRINGIFY( \
              sym) separator "FileMan_" QT_STRINGIFY(m) "." QT_STRINGIFY(n))

extern const char _fileman_version_tag = 0;
#elif __has_attribute(alias) && !defined(Q_OS_DARWIN)
#  define make_versioned_symbol2(sym, m, n, separator) \
      FM_EXPORT extern __attribute__((alias(SSYM))) const char sym##_##m##_##n
extern const char SYM = 0;
#else
#  define make_versioned_symbol2(sym, m, n, separator) \
      FM_EXPORT extern const char sym##_##m##_##n = 0;
#endif

// NOLINTNEXTLINE(*macro-usage)
#define make_versioned_symbol(sym, m, n, separator) make_versioned_symbol2(sym, m, n, separator)

#if FM_VERSION_MINOR > 0
make_versioned_symbol(SYM, FM_VERSION_MAJOR, 0, "@");
#endif
#if FM_VERSION_MINOR > 1
make_versioned_symbol(SYM, FM_VERSION_MAJOR, 1, "@");
#endif
#if FM_VERSION_MINOR > 2
make_versioned_symbol(SYM, FM_VERSION_MAJOR, 2, "@");
#endif
#if FM_VERSION_MINOR > 3
make_versioned_symbol(SYM, FM_VERSION_MAJOR, 3, "@");
#endif
#if FM_VERSION_MINOR > 4
make_versioned_symbol(SYM, FM_VERSION_MAJOR, 4, "@");
#endif
#if FM_VERSION_MINOR > 5
make_versioned_symbol(SYM, FM_VERSION_MAJOR, 5, "@");
#endif
#if FM_VERSION_MINOR > 6
make_versioned_symbol(SYM, FM_VERSION_MAJOR, 6, "@");
#endif
#if FM_VERSION_MINOR > 7
make_versioned_symbol(SYM, FM_VERSION_MAJOR, 7, "@");
#endif
#if FM_VERSION_MINOR > 8
make_versioned_symbol(SYM, FM_VERSION_MAJOR, 8, "@");
#endif
#if FM_VERSION_MINOR > 9
make_versioned_symbol(SYM, FM_VERSION_MAJOR, 9, "@");
#endif
#if FM_VERSION_MINOR > 10
#  error "Please update this file with more FileMan versions."
#endif

// the default version:
// NOLINTNEXTLINE(*no-assembler)
make_versioned_symbol(SYM, FM_VERSION_MAJOR, FM_VERSION_MINOR, "@@");
}

static_assert(std::is_trivially_destructible_v<FileManTaggingPrivate::VersionTag>);