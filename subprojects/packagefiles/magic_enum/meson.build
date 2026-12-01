project(
    'magic_enum', ['cpp'],
    default_options: ['cpp_std=c++17'],
    version: '0.10.0',
)

magic_enum_include = include_directories('include')

magic_enum_args = []

if get_option('hash')
    magic_enum_args += '-DMAGIC_ENUM_ENABLE_HASH'
endif

magic_enum_dep = declare_dependency(
    include_directories: magic_enum_include,
    compile_args: magic_enum_args,
)

# Install the headers and the pkg-config file.
install_subdir('include/magic_enum', install_dir: get_option('includedir'))
pkg = import('pkgconfig')
pkg.generate(
  name: 'magic_enum',
  description: 'A library that provides static reflection for enums, work with any enum type without any macro or boilerplate code.',
  url: 'https://github.com/Neargye/magic_enum',
  extra_cflags: magic_enum_args,
)

# Only build magic_enum's own doctest test-suite when magic_enum is the
# top-level project. As a dependency subproject we must not build it:
#   * consumers (themachinethatgoesping / tools) never need magic_enum's tests,
#     yet `ninja test` would otherwise compile them;
#   * magic_enum 0.10.0's test/test_range.cpp (via the bundled doctest) fails to
#     compile with clang-cl + the MSVC STL ('basic_ostream' is incomplete when
#     stringifying std::string_view), breaking the Windows build.
# This guard is the only change versus the upstream meson.build; it is applied
# through the wrap's patch_directory overlay.
if not meson.is_subproject()
    subdir('test')
endif
