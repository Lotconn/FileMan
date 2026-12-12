# Contributing

## AI Contribution Policy

We aim to be transparent about contributions from AI agents, LLMs, and bots. AI-assisted
contributions by humans are welcome. Any other autonomous AI contributions — including merge/pull
requests, issues, and comments — will be rejected. This includes any "Signed-off-by:
`<agent's operator>`" variants, i.e. human-operated agentic submissions. Human contributors are may
include an "Assisted by: " footer in any contribution that involved AI or LLM assistance but are not
required to.

## Project Structure

```sh
./
├── cmake-configs/              # Split cmake configs
├── cmake-templates/            # Various cmake template files
├── examples/                   # Example applications utilizing FileMan
├── images/                     # Container image context folders with builder files
├── private/
│   ├── fileman_p.cpp           # FileManPrivate class implementation
│   └── fileman_p.hpp           # FileManPrivate header
├── tests/                      # Project tests
├── toolchain-templates/        # Cmake toolchain templates
├── .gitlab-ci.yml              # GitLab CI config
├── .*                          # Various git, formatting, linting and IDE configs
├── CMakeLists.txt              # Main cmake file
├── FileMan                     # FileMan routing header
├── fileman.hpp                 # FileMan header
├── fileman_configmacros.hpp      # Useful macros declarations
├── fileman_versiontagging.hpp    # Version tagging header
├── fileman.cpp                 # FileMan class implementation
├── generate_initial_map.sh     # Initial symbol version-map generator script
├── *.cpp                       # FileMan public API & header implementations
├── LICENSE                     # Project license
├── CLAUDE.md                   # Agent instructions file
├── CHANGELOG.md                # Project changelog
├── CONTRIBUTING.md             # Building, contributing and coding guidelines (this file)
├── MIGRATING.md                # Migrating guide from old version
└── README.md                   # Read this first!!!
```

This project uses CMake as the build environment. Minimum required is 3.24 with highest policy set
to 4.5. clang with LLVM is the recommended compiler used for the project.

## Supported Platforms

This project uses CMake as the build-system with Ninja Multi-Config as the preferred generator.
Every platform and toolchain that [Qt supports](https://doc.qt.io/qt-6.12/supported-platforms.html)
are also supported here, owing to extensive use of Qt-idiomatic codes. However, FileMan hasn't been
extensively tested against all platforms and architectures yet. The following are the minimum
working versions for FileMan to be source compatible and compilable:

- **Architectures:** x86_64, arm64
- **Qt:** >= 6.12
- **C++ Standard:** >= 20
- **CMake:** >= 3.24

### Linux

- **glib:** 2.8.3
- **pthread:** 2.3.5
- **GCC:** 9

### Windows

- **MSVC:** 2022 (Windows 10 & 11 only)
- **Mingw-w64:** 13.1

> [!Note]
>
> Cross-compiling for Windows from Linux on the same architecture is supported

Using a Qt installation under a custom prefix is preferred over system-installed versions. Refer to
[Qt documentations](https://doc.qt.io/qt-6/get-and-install-qt.html) on how to (easily) install Qt in
your system or use [aqtinstall](https://github.com/miurahr/aqtinstall) if you'd rather prefer
avoiding opening a Qt account.

## Available Build Flags

These flags control various behaviors of the build configuration. Prepend the following
options/flags with `-D` to set them or `-U` to unset them when configuring cmake:

| Flag                   |   Defaults   |  Available Values  | Description                                                                                                                                                                                 |
| :--------------------- | :----------: | :----------------: | :------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `FM_BUILD_AS`          |   `SHARED`   | `STATIC`, `SHARED` | Sets the build type of the library. If not set, the default is to build shared libraries.                                                                                                   |
| `FM_BUILD_EXAMPLES`    |    `OFF`     |    `ON`, `OFF`     | Enable building example binaries in-tree along with the project. If not set, example binaries are skipped.                                                                                  |
| `FM_BUILD_TESTS`       |    `OFF`     |    `ON`, `OFF`     | Enable building project tests. Testing can be done using CTest. If not set, tests building are skipped. Coupled with `BUILD_TESTING` only if this is the root project                       |
| `CMAKE_INSTALL_PREFIX` | `/usr/local` | \<any valid path\> | Configures prefix directory to install under. Recommended to be one from `$PATH` variable. Some systems may default to `/usr`. For CMake >= 3.23, `cmake --prefix <path>` can also be used. |

Repository structure follows flat layout as recommended by
[`qt_add_qml_module()`](https://doc.qt.io/qt-6/qt-add-qml-module.html#target-structure).
Out-of-source building is the preferred way, although in-source building is possible.

## Building

### Environment setup

Using an IDE is recommended over plugin-loaded text-editors (TUI or not). The repository already
contains some essential auto-formatting and linting configurations for improving development
experience (DX). VSCode, VSCodium and Qt Creator are highly recommended, although you're free to
choose your preferred program.

#### Install instructions for recommended IDEs

- [VSCodium](https://vscodium.com/install)
- [Qt Creator](https://doc.qt.io/qtcreator/creator-how-to-install.html)
- [VSCode](https://code.visualstudio.com/download)

#### Highly Recommended Linters and Formatters

- [clang-tidy](https://clang.llvm.org/extra/clang-tidy/)
- [clangd](https://clangd.llvm.org/installation)
- [Clazy](https://github.com/KDE/clazy)
- [cmakefmt](https://github.com/cmakefmt/cmakefmt)
- [markdownlint](https://github.com/DavidAnson/vscode-markdownlint)
- [Prettier](https://prettier.io/docs/install)
- [qmlls](https://doc.qt.io/qt-6/qtqml-tooling-qmlls.html)

Choose either from the following two options:

#### 1. Using the Builder Image

The [repository registry](https://gitlab.com/lotconn/fileman/container_registry) hosts an x86_64
builder image bundled with Qt for development tasks tailored for FileMan.

> [!Note]
>
> Libraries built within the dev-container are linked against `glibc-2.39`, `binutils-2.41` &
> `glib2-2.80.4` using compilers `gcc-14` or `clang-21`. GLIBC 2.14 and GCC 14+ libstdc++ (CXXABI
> 1.3.15) are the ABI base for the built libraries. Make sure your implementation supports newer or
> same versions of the toolchain.

First, from project root, create a container with the builder image and enter :

```bash
podman run --rm -it -v $(pwd):/src:z registry.gitlab.com/lotconn/fileman/builder:latest
```

If using docker:

```bash
docker run --rm -it -v $(pwd):/src:z,shared registry.gitlab.com/lotconn/fileman/builder:latest
```

<details><summary>Further developer notes: Click to expand</summary>

---

To build the image yourself, from project root do:

```bash
podman build -t localhost/fileman-builder:latest images/

# replace with docker if using docker
```

Then create the container and enter:

```bash
podman run --rm -it -v $(pwd):/src:z localhost/fileman-builder
```

If using docker:

```bash
docker run --rm -it -v $(pwd):/src:z,shared localhost/fileman-builder
```

</details>

#### 2. Using the Host

If you want to set up the environment directly on your host or reuse an existing one of yours,
building FileMan requires

- `qtcore-devel`
- `qtdeclarative-devel`
- `ccache`
- `cmake`
- `clang`, `lld`, `llvm` _OR_ `gcc`, `gcc-c++`
- `nasm`
- `ninja-build`.

<!-- markdownlint-disable no-blanks-blockquote -->

> [!Note]
>
> Packages refer to development packages where applicable. Generic package names are provided. These
> may not match on all distributions. Consult your distribution's package repository for accurate
> package names.

> [!Warning]
>
> Qt versions older than 6.12 are not compatible. Build with project's latest tracking Qt version
> before filing bugs.

<!-- markdownlint-enable no-blanks-blockquote -->

##### For standalone Qt

Installing any Qt devel packages on your system is not needed for using an installed Qt instance at
custom prefix, but letting the IDE and cmake know where to find the prefix and setting up additional
environment variables is required. A _cmake tools-kit_ facilitates such setup in one callable name.
Here is an example kit using Qt 6.12 + GCC for building under Linux. Replace `/path/to/qt` with the
actual Qt prefix and put it in `~/.local/share/CMakeTools/cmake-tools-kits.json`

```json
[
  {
    "name": "Qt-6.12-linux-g++-x86_64_custom",
    "isTrusted": true,
    "preferredGenerator": {
      "name": "Ninja Multi-Config"
    },
    "cmakeSettings": {
      "CMAKE_CXX_FLAGS_DEBUG_INIT": "-DQT_QML_DEBUG -DQT_DECLARATIVE_DEBUG",
      "CMAKE_CXX_FLAGS_RELWITHDEBINFO_INIT": "-DQT_QML_DEBUG -DQT_DECLARATIVE_DEBUG"
    },
    "toolchainFile": "/path/to/qt/6.12.1/gcc_64/lib/cmake/Qt6/qt.toolchain.cmake",
    "environmentVariables": {
      "VSCODE_QT_QTPATHS_EXE": "/path/to/qt/6.12.1/gcc_64/bin/qmake",
      "PATH": "/path/to/qt/:/path/to/qt/6.12.1/gcc_64/lib:/path/to/qt/6.12.1/gcc_64/share/qt6:/path/to/qt/6.12.1/gcc_64/doc:/path/to/qt/6.12.1/gcc_64/include:/usr/lib64:/path/to/qt/6.12.1/gcc_64/libexec:/usr/bin:/usr/tests:/path/to/qt/6.12.1/gcc_64/plugins:/path/to/qt/6.12.1/gcc_64/qml:/path/to/qt/6.12.1/gcc_64/translations:/path/to/qt/Examples/Qt-6.12.1:x86_64:${env:PATH}"
    }
  }
]
```

---

After setting up the environment execute:

```bash
cmake -S . -B build/ --fresh -G'Ninja Multi-Config' && cmake --build build/ --parallel --config RelWithDebInfo
```

The built libraries can then be installed to the default prefix

```bash
# append --prefix path/to/prefix for custom location
cmake --install build/
```

Separate component-wise installation is supported too. Three components are available: `runtime`,
`devel` and `priv-devel` (which only installs files associated with the private interface library).
To install, for example, the development-related files only, specify `--component devel` with the
previous invocation:

```bash
cmake --install build/ --component devel
```

To install the private headers after a regular install do:

```bash
cmake --install build/ --component priv-devel
```

The repository contains example apps that can be opted in for building during configuration with
`-DFM_BUILD_EXAMPLES=ON`. The built binaries will be available under their respective folders
`examples/<example-name>` and will not be exported or installed. They can also be built standalone
without the need for configuring the root project provided the library has already been installed to
running system and available in searchable paths. After ensuring the requirements, change working
directory to the `examples/` folder, configure and build the binary:

```bash
cd examples/
cmake -S . -B build/ --fresh -G'Ninja Multi-Config' && cmake --build build/ --parallel --config RelWithDebInfo
```

The built binary should be available under `build/`. Try executing the binary:

```bash
QT_LOGGING_RULES="*.debug=true;qt.*.info=true;qt.qml.import=true" build/<app>
```

The `QT_LOGGING_RULES` environment variable helps to see detailed logs and useful debugging
information. If it's still too verbose for the purpose, omit `qt.qml.import=true` from the line. For
executing outside the container where FileMan isn't installed, you may need to modify
`LD_LIBRARY_PATH`, and more especially
[`QML_IMPORT_PATH`](https://doc.qt.io/qt-6/qtqml-syntax-imports.html#qml-import-path) environment
variables pointing to the appropriate directory holding the FileMan library and the QML module. If
built statically however, this is not necessary.

## Testing

Testing is still immature in this project. To test FileMan with CTest, add `-DFM_BUILD_TESTS=ON`
flag during cmake configure:

```bash
cmake -S . -B build/ --fresh -G'Ninja Multi-Config' -DFM_BUILD_TESTS=ON
```

Or add the flag after a configure:

```bash
cmake -B build/ -DFM_BUILD_TESTS=ON
```

Execute CTest with appropriate build directory:

```bash
ctest --test-dir build/ --output-on-failure
```

Subsequent test runs need to be manually preceeded by these app-directory removals in order for them
to be successful:

- `<AppLocalDataLocation>/FileManTests`
- `<AppLocalDataLocation>/FileManModuleTests`
- `<AppLocalDataLocation>/FileManRootCtxTests`

On Linux, this can be conveniently done with a simple command:

```bash
rm -rfv ~/.local/share/FileMan{,Module,RootCtx}Tests
```

## Guidelines

### Versioning

Version format is semantic, prefixed with a 'v'; `vM.mm.pp` where 'M' is major version possibly
containing backward incompatible and ABI breaking changes, 'mm' is minor version backward compatible
with older version within same 'M' version, and 'pp' is patch version providing hotfixes or bugfixes
of the previous `vM.mm` version.

### Code Guidelines

The codebase follows a preferred coding and formatting style closely following Qt's style. Usage of
clang-tidy is highly recommended. Please try following these guidelines for easier merge and
fathomable diffs. Too much deviation in code-style may cause PRs/MRs/contributions to be dropped.

- Prefer readability over clever code-gymnastics when space-time cost is unaffected
- Use inline comments to briefly explain or keep note of the following block
- Use out-of-line definitions of methods. Put private members in the private `FileManPrivate` class
  instead.
- For static const member variables, prefer using static const reference accessor methods with
  function-local static variables instead
- Prepend all class members with `this->`, e.g. `this->m_var`, `this->myFunc()` and refer to the
  PIMPL members using `d` pointer defined by `Q_D()`. For static members use full qualification,
  e.g. `MyClass::m_var`, `MyClass::myFunc()`.
- Fully state return types, do not keep them implied, even in lambdas. This equally applies to using
  `auto` in variables init except where applicable (e.g. redundant type specifications)
- Prefer trailing return-type function declaration/definition format
- Prefer using braces `{}` over `()` for variable initiation
- Use "camelCase" for method and function names and "PascalCase" for enums and class names
- Use Hungarian prefix notations and "snake_case" for class member variable names:
  - `m_`: member/mutable
  - `c_`: const
  - `s_`: static
  - `i_`: iterator
- When using pointers, use bare pointers for Qt-managed objects, QPointer for non-owned objects, and
  `std::unique_ptr<T>` for owned objects not managed by Qt
- `NOLINT` (and siblngs) or other lint-disabler comment maybe used only if you know what you're
  doing. Highly recommended NOT to otherwise
- Use Qt string literal operators `u""_s` for owning types (e.g. assignments, init, comparisons,
  table keys, returns) and `""_L1` for non-owning types or views (e.g. passing to parameters,
  non-persistent uses). Equally applies to using `QString` and `Q*StringViews`
- Run a pass with clazy upto level2 checks
- Consider warnings generated at build-time to be fatal
- ABI stability is required. This is an extended topic but
  [here's a good read for getting started](https://community.kde.org/Policies/Binary_Compatibility_Issues_With_C%2B%2B).

### Build Guide

In-source building is supported, but highly discouraged. Always prefer out-of-source building

### GitOps

- Always use the up-to-date _main_ branch as the base. Merge/Pull requests are not accepted if it
  can't be automatically merged. Please ensure your MR/PR is up-to-date and rebased on `main` latest
  before finalizing drafts.

- Try providing a summary highlight of your MR/PR without going into too much details. Multiple
  commits on an opened MR/PR-ed branch is allowed, but need to be frozen, validated and pass all
  tests before final merge/pull.

- Prefer incremental commits over larger ones for easier reverts and debugging. Split
  commits/PRs/MRs if it extends beyond about 100 lines of code.
