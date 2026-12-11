# SPDX-FileCopyrightText: 2022 - 2023 Peter Urban, Ghent University
#
# SPDX-License-Identifier: CC0-1.0

# --- Project ---
# Define project meta data
project(
  'themachinethatgoesping_tools',
  'cpp',
  license: 'MPL-2.0',

  version: '0.34.2',
  default_options: ['warning_level=0', 'buildtype=release', 'cpp_std=c++26', 'b_lto=true', 'b_lto_mode=thin'],
  meson_version: '>=1.8.1' #there is a problem with meson 1.8.0 so just use a higher version,
)

projectnamespace = 'themachinethatgoesping'

# --- Link-time optimization (LTO) -------------------------------------------
# See the top-level themachinethatgoesping meson.build for the full rationale.
# LTO is ON by default via meson's b_lto / b_lto_mode=thin (ThinLTO for
# clang/clang-cl, -flto=auto for gcc, correct LTO archiver, threads via
# b_lto_threads) set in default_options above.
#   * use_lto   - master switch; `-Duse_lto=false` disables LTO entirely.
#   * lto_cache - keep a persistent incremental LTO cache next to the build dir
#                 (default true); `-Dlto_cache=false` keeps LTO but skips the
#                 cache (what CI uses).
# Only the top-level project may set global arguments, so this block is a no-op
# when this project is built as a subproject (the parent already applies these).
if not meson.is_subproject()
  if get_option('use_lto')
    if get_option('b_lto') and get_option('lto_cache')
      _lto_cc = meson.get_compiler('cpp').get_id()
      _lto_threads = get_option('b_lto_threads')
      _lto_cache_dir = import('fs').parent(meson.global_build_root()) / 'lto_cache'
      _lto_link = []
      if _lto_cc == 'gcc'
        run_command('mkdir', '-p', _lto_cache_dir, check: true)
        _lto_link += '-flto-incremental=' + _lto_cache_dir
      elif _lto_cc == 'clang'
        if host_machine.system() == 'darwin'
          _lto_link += '-Wl,-cache_path_lto,' + _lto_cache_dir
        else
          _lto_link += '-Wl,--thinlto-cache-dir=' + _lto_cache_dir
          if _lto_threads > 0
            _lto_link += '-Wl,--thinlto-jobs=' + _lto_threads.to_string()
          endif
        endif
      elif _lto_cc == 'clang-cl'
        _lto_link += ['-Xlinker', '/lldltocache:' + _lto_cache_dir]
        if _lto_threads > 0
          _lto_link += ['-Xlinker', '/opt:lldltojobs=' + _lto_threads.to_string()]
        endif
      endif
      if _lto_link.length() > 0
        add_global_link_arguments(_lto_link, language: 'cpp')
      endif
    endif
  else
    add_global_arguments('-fno-lto', language: 'cpp')
    add_global_link_arguments('-fno-lto', language: 'cpp')
  endif
endif
# ----------------------------------------------------------------------------


# --- dependencies ---

# openmp (not used in clang-cl / windows)
omp_dep = declare_dependency()
if meson.get_compiler('cpp').get_id() != 'clang-cl' or get_option('force_openmp').enabled()
  omp_dep = dependency('openmp')
endif

# extra compiler args for the tools target
# Safe performance flags (preserve NaN/Inf — no -ffinite-math-only or -ffast-math)
tools_compile_args = [
  '-D_USE_MATH_DEFINES',
  '-fno-math-errno',      # don't set errno on math calls (allows inlining sqrt, exp, etc.)
  '-fno-trapping-math',   # assume no FP traps (already default in Clang, not GCC)
  '-fno-signed-zeros',    # treat -0.0 == +0.0
  #'-funroll-loops',        # more aggressive loop unrolling (helps SIMD pipe saturation)
  #'-ffp-contract=fast',   # allow a*b+c → single FMA instruction across expressions can change results
  #'-fassociative-math',   # can change results
  #'-freciprocal-math',   # can change results
]

if meson.get_compiler('cpp').get_id() == 'gcc'
  # require minimum gcc version 14
  gcc_version = meson.get_compiler('cpp').version()
  if not gcc_version.version_compare('>=15.0')
    error(
      'GCC version 15.0 or newer is required for building the tools module. Found version '
      + gcc_version,
    )
  endif

  # TODO: find a way to include these warnings again
  # these are generated in xtensor and I don't know how to deal with them ...
  tools_compile_args += '-Wno-array-bounds'
  tools_compile_args += '-Wno-maybe-uninitialized'
  tools_compile_args += '-Wno-stringop-overflow'
  tools_compile_args += '-Wno-stringop-overread'
  # Suppress unused function warnings from third-party libraries like Catch2
  tools_compile_args += '-Wno-unused-function'
  
elif meson.get_compiler('cpp').get_id() == 'clang'
  # Clang-specific warning suppressions (different from GCC)
  tools_compile_args += '-Wno-array-bounds'
  # Suppress warnings from third-party headers like SSE2NEON
  tools_compile_args += '-Wno-#warnings'
  # Suppress unused function warnings from third-party libraries like Catch2
  tools_compile_args += '-Wno-unused-function'
  # Note: -Wno-maybe-uninitialized and -Wno-stringop-overflow are GCC-specific
  # and not recognized by Clang, so we don't include them here

endif

# # boost
boost_version = '>=1.73'
boost_modules = dependency(
  'boost',
  modules: ['iostreams'],
  static: get_option('dynamic_boost').disabled(),
  version: boost_version,
  include_type: 'system'
)
boost_dep = dependency('boost', version: boost_version, include_type: 'system')

# eigen 3
eigen3_dep = dependency('eigen3', version: '>=5.0', include_type: 'system')

# fmt for pretty printing
#fmt_dep = dependency('fmt', static: true, version: 10.0)
fmt_dep = subproject('fmt', default_options: ['default_library=static']).get_variable('fmt_dep')

# frozen constexpr containers
#fmt_dep = dependency('fmt', static: true, version: 10.0)
frozen_dep = subproject('frozen', default_options: 'default_library=static').get_variable('frozen_dep')

# indicators for pretty progress bars
indicators_dep = dependency('indicators', static: true)


#magic_enum (for enum reflection)
magic_enum_dep = dependency('magic_enum')
tools_compile_args += '-DMAGIC_ENUM_ENABLE_HASH' #reduce complexity of enum_name and enum_switch at the price of increased memory and compilation time
tools_compile_args += '-DMAGIC_ENUM_USE_FMT_HEADER' # Use the fmt header for formatting support
# magic_enum 0.10.0 hard-errors on enum values outside the reflection scan range (-128..127 by
# default), whereas 0.9.x silently skipped them. Several enums intentionally carry out-of-range
# values (e.g. kongsbergall t_DetectionType invalid-detection flags >= 0x80, gsf
# t_GSFDatagramIdentifier::unspecified == UINT32_MAX sentinel). Keep the 0.9.x behaviour of
# ignoring out-of-range values instead of failing to compile. This must match in every TU, so it
# is set here and propagated to all consumers via tools_dep's compile_args.
tools_compile_args += '-DMAGIC_ENUM_NO_CHECK_OUT_OF_RANGE'

#xtensor (for numpy array support)
#xtensor_dep = dependency('xtensor', version: '==0.27.1.themachinethatgoesping', static: true, default_options: ['xsimd=enabled']).as_system('system')
xtensor_dep = subproject('xtensor', default_options: ['xsimd=enabled', 'default_library=static']).get_variable('xtensor_dep').as_system('system')

#fast_float (for fast locale independent float parsing)
fast_float_dep = dependency('fast_float')

#xxhash_cpp (for fast hashing of classes/buffers)
xxhash_cpp_dep = dependency('xxhash_cpp')

# -- python modules --
if get_option('build_pythonmodule').enabled()

  pymod = import('python').find_installation(get_option('python_path'), pure: false)

  python3_dep = pymod.dependency()

  # nanobind: in split mode use the header-only frontend dependency (the
  # libnanobind backend lives in a separate 'nanobind_backend' module imported
  # at runtime) and build the extension against the Python stable ABI (abi3).
  # In classic (linked) mode use the combined dependency that compiles
  # libnanobind into every extension.
  # split_mode defaults to enabled only for the top-level themachinethatgoesping
  # package; standalone subproject builds default to classic (see meson_options).
  # See https://nanobind.readthedocs.io/en/latest/split_mode.html
  if get_option('split_mode').allowed()
    nanobind_subp = subproject('nanobind')
    nanobind_dep = nanobind_subp.get_variable('nanobind_frontend_dep')
    nanobind_limited_api = nanobind_subp.get_variable('nanobind_stable_abi')
  else
    nanobind_dep = dependency('nanobind', static: true, version: '>=2.9.2')
    nanobind_limited_api = ''
  endif
  xtensor_python_dep = dependency('xtensor-python', static: true, version: '==0.29.0.nanobind').as_system('system')

  # -- numpy (necessary for xtensor_python) --
  #numpy (copied from https://github.com/mesonbuild/meson/issues/9598)
  # NumPy include directory - needed in all submodules
  # py3 = find_program('python3', 'python')
  # incdir_numpy = run_command(
  #   py3,
  #   [
  #     '-c', 'import os; os.chdir(".."); import numpy; print(numpy.get_include())',
  #   ],
  #   check: true,
  # ).stdout().strip()

  # inc_np = include_directories(incdir_numpy)
  # numpy_dep = declare_dependency(include_directories: inc_np)

  # set path where to install sources (pythonpath/site-packages/projectnamespace)
  message(
    'python module install directory:',
    pymod.get_install_dir(subdir: projectnamespace),
  )
endif

#themachinethatgoesping meta info
meta_dep = dependency('themachinethatgoesping_meta', required: false)
if not meta_dep.found()
    meta_dep = subproject('meta').get_variable('meta_dep')
endif

#setup test_data_path
test_data_path = '-D__PROJECT_TESTDATADIR__="' + meson.current_source_dir() + '/test_data"'

# add c++ src
subdir('src')

# add python src
subdir('python')
