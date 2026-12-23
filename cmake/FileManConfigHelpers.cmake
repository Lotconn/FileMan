include(CheckCompilerFlag)

macro(fm_internal_enable_cf_protection __CF_PROTECTION_FLAG __CF_PROTECTION_FLAG_MSVC)
  if(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|amd64")
    message(STATUS "Enabling Intel CET for x86_64/amd64")
    set(${__CF_PROTECTION_FLAG} -fcf-protection)
    set(${__CF_PROTECTION_FLAG_MSVC} /guard:cf)
  else()
    set(${__CF_PROTECTION_FLAG} -fcf-protection=none)
  endif()
endmacro()

macro(fm_internal_generate_flags __COMPILE_FLAGS __LINK_FLAGS)
  unset(coverage_enabled CACHE)
  check_compiler_flag(CXX --coverage coverage_enabled)
  fm_internal_enable_cf_protection(cf_protection_flag cf_protection_flag_msvc)

  if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL MSVC OR CMAKE_CXX_COMPILER_ID STREQUAL MSVC)
    set(compiler_msvc TRUE)
    set(${__COMPILE_FLAGS} /EHsc /GS /Oy- /W3 "${__CF_PROTECTION_FLAG_MSVC}")
    # MSVC / clang-cl linker hardening
    set(${__LINK_FLAGS} "${cf_protection_flag_msvc}")

  elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang)$")
    set(${__COMPILE_FLAGS}
        -Wall
        -Wextra
        -pedantic
        -Wp,-D_FORTIFY_SOURCE=3
        -Wp,-D_GLIBCXX_ASSERTIONS
        -fexceptions
        -fstack-protector-strong
        -fasynchronous-unwind-tables
        -fstack-clash-protection
        "${cf_protection_flag}"
        -mno-omit-leaf-frame-pointer
        -pipe)

    # necessary because ld fails to link on clang+llvm
    if(CMAKE_CXX_COMPILER_ID STREQUAL Clang)
      set(compiler_clang TRUE)
      set(${__LINK_FLAGS} -fuse-ld=lld)
    else()
      set(compiler_gcc TRUE)
    endif()

    if(CMAKE_BUILD_TYPE MATCHES "^(Debug|RelWithDebInfo)$")
      list(APPEND ${__COMPILE_FLAGS} -grecord-gcc-switches)

      if(CMAKE_BUILD_TYPE STREQUAL Debug)
        if(coverage_enabled)
          list(APPEND ${__COMPILE_FLAGS} -O0)
        else()
          list(APPEND ${__COMPILE_FLAGS} -O)
        endif()
      endif()
    else()
      # ELF-specific linker hardening
      list(APPEND ${__LINK_FLAGS} LINKER:-z,relro,-z,now LINKER:--as-needed
           LINKER:-Map=$<TARGET_PROPERTY:NAME>.map)
    endif()
  endif()
endmacro()
