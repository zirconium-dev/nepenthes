dependencies = [
  dependency('gtkmm-4.0', version: '>=1.0.0'),
  dependency('gtk4-layer-shell-0', version: '>=1.0.0'),
  dependency('gtk4', version: '>=4.20.0'),
  dependency('wayland-client', version: '>=1.20.0'),
  dependency('cairo', version: '>=1.0.0'),
  dependency('json-glib-1.0', version: '>=1.0.0')
]

sources = [
  input_impl,
  virtual_keyboard_impl,
  input_header,
  virtual_keyboard_header,
  'key.cpp',
  'keymap.cpp',
  'layout.cpp',
  'layouts.hpp',
  'main.cpp',
  'protos.cpp',
  'window.cpp',
]

executable(
  'nepenthes',
  sources,
  dependencies : dependencies,
  install : true,
)

