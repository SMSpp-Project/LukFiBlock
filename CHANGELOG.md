# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Changed

- the Doxygen of `LukFiBlock` gives each of the 26 test functions with its
  formula in LaTeX, its number of variables, its convexity and its optimal
  value, cites the report of Luksan and Vlcek and the paper of Astorino,
  Frangioni, Gaudioso and Gorgone (SIAM J. Optim. 2011), and documents
  `intNrCmp` [1] and `intseed` [0] of `LukFiFunction`, the number of pieces
  of MaxQR and the seed of its data, and that `is_convex()` returns true for
  every function

- the Doxygen of `LukFiFunction::set_par()` says that `intGPMaxSz` is kept
  and given back, as `BundleSolver` asks for a global pool of at least its
  size, but that the pool stores nothing

- the makefiles give the shared library of the module by default, a DLL on
  Windows, as CMake does, and its objects with `SMSppSTATIC` [see
  `lib/makefile-shared` of SMS++]

- the library is kept in whoever links it by a source that calls its
  `SMSpp_force_load_` function, the tests and the tools take the static
  libraries whole by the `WHOLE_ARCHIVE` feature of CMake and copy the DLLs
  next to them only where there are any, and the installed run-time path is
  the one of `smspp_install_rpath()`, with no test on the system or on the
  compiler [see `SMSppModule.cmake` of SMS++]; CMake 3.24 or later is needed

### Fixed

- `LukFiFunction::is_convex()` returned true for all the functions, the
  seven nonconvex ones included (Rosenbrock, Crescent, Mifflin2, Colville1,
  HS78, Gill and Lewis): it returns false for these


- `LukFiBlock::LukFiFunction` keeps in view all the `set_par()` and
  `get_*_par()` of its base, by index and by name, which those it redefines
  hid when it is the static type of the call (e.g.,
  `set_par( "intMaxIter" , 5 )` did not compile); a double given to it by
  index, since it only redefines the int version, was converted to int

- the Doxygen of `LukFiBlock::load()` gives the format that it reads, the
  number of the function, the number of variables and a `ComputeConfig`,
  instead of the number of variables, the function, the number of
  components and the seed

## [0.7.0] - 2026-11-16


### Fixed

- the installed module `smspp.lukfiblock` could not be imported, since its
  package gave the interface of the module the target of the library by its
  name in the build tree, which an installed package does not have

## [0.6.0] - 2026-11-03

### Added

- the makefiles build the C++20 module `smspp.lukfiblock` when `SMSppMOD`
  is not empty (e.g., `make SMSppMOD=1`), with clang++ 16 or later [see
  `lib/makefile-mod` of SMS++]

- the C++20 module `smspp.lukfiblock` (`src/LukFiBlock.cppm`), which exports
  every name that the headers declare at namespace scope and re-exports
  `smspp`, so that a source file can write `import smspp.lukfiblock;` in
  place of the `#include` of the headers; it is built with the CMake option
  `SMSpp_BUILD_MODULE`, as the target `SMS++::LukFiBlock_module`

### Changed

- the README leaves the channels that distribute SMS++ to the
  installation guide of the wiki (Installing-SMS++), keeping the names
  of the packages of the module

- the pipeline builds the module also with its makefiles, after CMake, and
  runs on a change of the makefiles too [see `ci/makefile` of the umbrella]

- `SMSpp_BUILD_MODULE` no longer stops the configuration when the C++20
  module cannot be built, i.e., with a CMake older than 3.28, a generator
  other than Ninja or Visual Studio, a compiler other than Clang 16 (with
  `clang-scan-deps`) or MSVC 19.34, or a module it imports that is not
  there: the option is turned off with a warning that says why, and the
  build goes on with the headers [see `cmake/CheckModule.cmake` of SMS++]

### Fixed

- on Windows, the executables that copy their DLLs next to themselves
  are linked one at a time (a job pool of Ninja), since two copies of the
  same DLL into one directory collided (e.g., with the clang++ of MSYS2)

- with the compilers of MinGW (MSYS2) the target asks whoever links it
  for the symbol that forces the module in, as with MSVC and on macOS:
  the linker imports a DLL only for the symbols asked for, so that a
  program that used none had the module left out and its classes
  missing from the factory

- the makefiles of the tests and of the tools build also with g++: they
  take the option that stops at the first error and the one of the
  debugging information, which clang++ and g++ spell differently
  (`-ferror-limit=1` and `-glldb` against `-fmax-errors=1` and `-ggdb`),
  from `SMSppSWERR` and `SMSppSWDBG` of `lib/makefile-OS` of SMS++

## [0.5.0] - 2026-10-09

### Added

- a tester of the module, `test/`, that needs the core alone: each of the 26
  functions is loaded from a stream and checked for its dimension, its value
  at the starting point and at the optimum of the literature, and its
  linearization at random points, against finite differences, against the
  function itself when it is convex, and between the `Range` and the
  `Subset` forms, together with the arguments `load()` refuses, the kinks, a
  change of the variables and of the parameters seen by `compute()`, and the
  netCDF round trip. The pipeline of the module builds the module alone and
  runs this tester, the suite that minimizes the functions with the
  BundleSolver running where that module is

### Changed

- whoever links the module keeps it: the classes of a module register
  themselves in the factory from a static initialiser, and a linker that
  drops what looks unused takes the registration away with it, so the target
  now tells whoever links it to keep the symbol that forces the module in,
  and on ELF, where naming the symbol is not enough, the library as a whole

### Fixed

- the subgradients of three functions are those of the function computed:
  Wolfe has 9 and not 9 x_0 as the derivative in x_0 of 9 x_0 + 16 |x_1|,
  and at the origin gives ( 15 , 0 ) rather than ( 0 , 0 ), which is no
  subgradient there, or 0 / 0 in the `Subset` form; Colville1 subtracts the
  rows of A of its penalty 50 max( 0 , b - A x ) instead of adding them; Gill
  has the derivative of ( x_i^2 - 0.25 )^2 in its first piece, the sum over
  the 29 points of the chain rule in its second one, and in its third one no
  longer reads past the last variable

- the subgradient of MaxQR is b_j ( x - c_j ) / || x - c_j || of the active
  piece b_j || x - c_j || + a_j, and 0 at x = c_j, instead of 2 b_j ( x - c_j ),
  the gradient of the square of the norm; its data in ( - 0.5 , 0.5 ] are
  drawn as 0.5 - u, which gives the same numbers as before without the
  distribution with the bounds swapped, whose behaviour is undefined

- `LukFiFunction::get_int_par()` returns the current value of a parameter of
  the base class, not its default

- the documentation of Lewis says what the function is: nonconvex and
  unbounded below, the origin being a stationary point and not a minimum

- `load()` refuses a function beyond the 26 there are, which it accepted up
  to 29 as a function valued 0

- the netCDF round trip of a `LukFiBlock` works: `serialize()` writes the
  function, which `deserialize()` looks for, and writes no ComputeConfig when
  all the parameters are at their default, where it dereferenced a null
  pointer, while `deserialize()` builds the Variable and the Objective of the
  Block as `load()` does

- `makefile-c` includes the makefile of the core from where it is

- on macOS a program linking the module lost the classes the module
  registers in the factories when the linker dropped the library, as it
  does under `-dead_strip_dylibs`, which conda sets: the target now asks the
  linker for the symbol that forces the module in (`-u`), which ld64,
  unlike the ELF linker, counts as a use of the library

- the starting point of `Maxq` and `Maxl` has `x_i = - i - 1` computed in
  double, the subtraction of an unsigned index from zero having given a very
  large number instead of a negative one

- `LukFiFunction::compute()` returns a status, as the interface asks, and not
  the value of the function, which is read with `get_value()` as everywhere
  else
## [0.4.0] - 2026-09-12

### Changed

- the version of the module is the git tag of its repository, or the
  VERSION.txt of a release tarball, and the shared library carries it: its
  SONAME is major.minor while the major is 0, and it is installed with an
  RPATH relative to itself, so that an installed tree keeps working wherever
  it is moved

### Fixed

- the global structures of the test functions are static, so that the library
  links on macOS with no duplicate symbol

## [0.3.2] - 2024-02-28

### Changed

- adapted to new CMake / makefile organisation

## [0.3.1] - 2023-05-23

### Changed

- adapted to new load/print interface

### Fixed

- updated long-neglected code to current testing and interface
  standards

## [0.3.0] - 2021-02-05

### Added

- Maintenance release.

## [0.2.0] - 2020-03-06

### Added

- Changelog.

## [0.1.0] - 2019-11-29

### Added

- First test release.

[Unreleased]: https://gitlab.com/smspp/lukfiblock/-/compare/0.7.0...develop
[0.7.0]: https://gitlab.com/smspp/lukfiblock/-/compare/0.6.0...0.7.0
[0.6.0]: https://gitlab.com/smspp/lukfiblock/-/compare/0.5.0...0.6.0
[0.5.0]: https://gitlab.com/smspp/lukfiblock/-/compare/0.4.0...0.5.0
[0.4.0]: https://gitlab.com/smspp/lukfiblock/-/compare/0.3.2...0.4.0
[0.3.2]: https://gitlab.com/smspp/lukfiblock/-/compare/0.3.1...0.3.2
[0.3.1]: https://gitlab.com/smspp/lukfiblock/-/compare/0.3.0...0.3.1
[0.3.0]: https://gitlab.com/smspp/lukfiblock/-/compare/0.2.0...0.3.0
[0.2.0]: https://gitlab.com/smspp/lukfiblock/-/compare/0.1.0...0.2.0
[0.1.0]: https://gitlab.com/smspp/lukfiblock/-/tags/0.1.0
