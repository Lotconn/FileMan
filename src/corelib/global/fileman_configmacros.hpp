#ifndef FILEMAN_CONFIGMACROS_HPP
#define FILEMAN_CONFIGMACROS_HPP

#include <cassert>

#include <fileman_config.hpp>

#define FM_VERSION FM_VERSION_CHECK(FM_VERSION_MAJOR, FM_VERSION_MINOR, FM_VERSION_PATCH)
/*
   can be used like #if (FM_VERSION >= FM_VERSION_CHECK(3, 1, 0))
*/
#define FM_VERSION_CHECK(major, minor, patch) ((major << 16) | (minor << 8) | (patch))

#if defined(FM_SHARED) || !defined(FM_STATIC)
#  ifdef FM_STATIC
#    error "Both FM_SHARED and FM_STATIC defined, please make up your mind"
#  endif
#  ifndef FM_SHARED
#    define FM_SHARED
#  endif
#endif

#if defined(FM_STATIC)
#  define FM_EXPORT
#elif defined(FM_BUILD_LIB)
#  define FM_EXPORT Q_DECL_EXPORT
#else
#  define FM_EXPORT Q_DECL_IMPORT
#endif

/*
    The FM_CONFIG macro implements a safe compile time check for features of FileMan.
    Features can be in three states:
        0 or undefined: This will lead to a compile error when testing for it
        -1: The feature is not available
        1: The feature is available
*/
#define FM_CONFIG(feature) (1 / FM_FEATURE_##feature == 1)
#define FM_REQUIRE_CONFIG(feature)           \
    static_assert(FM_FEATURE_##feature == 1, \
                  "Required feature " #feature " for file " __FILE__ " not available.")

#endif /* FILEMAN_CONFIGMACROS_HPP */