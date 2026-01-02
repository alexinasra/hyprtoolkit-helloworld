project(
  'hyprtoolkit-helloworld',
  'cpp',
  version : '0.1',
  meson_version : '>= 1.3.0',
  default_options : ['warning_level=3', 'cpp_std=c++23'],
)

dependencies = [
  dependency('libdrm'),
  dependency('pixman-1'),
  dependency('hyprutils'),
  dependency('hyprtoolkit')
]

exe = executable(
  'hyprtoolkit-helloworld',
  'hyprtoolkit_helloworld.cpp',
  install : true,
  dependencies : dependencies,
)

test('basic', exe)
