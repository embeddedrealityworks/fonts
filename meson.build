project('fonts', ['cpp'], version: '0.1.0', license: 'MIT', default_options: ['cpp_std=c++23'])

inc = include_directories('include')
fonts_dep = declare_dependency(include_directories: inc)

if not meson.is_subproject() and not meson.is_cross_build()
  # static_asserts: it has passed once it builds.
  test('fonts', executable('fonts_test', 'tests/fonts_test.cpp',
    dependencies: fonts_dep,
    # Clang's limit of steps at compile time; 32x64 takes more.
    cpp_args: meson.get_compiler('cpp').get_supported_arguments('-fconstexpr-steps=100000000')))
endif
