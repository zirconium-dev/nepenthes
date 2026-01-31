scanner = find_program('wayland-scanner', version: '>= 1.20.0')

input_header = custom_target('input_header',
  input: './input-method-unstable-v2.xml',
  output: 'input-method-unstable-v2.h',
  command: [
    scanner,
    'client-header',
    '@INPUT@',
    '@OUTPUT@',
  ],
)

virtual_keyboard_header = custom_target('virtual_keyboard_header',
  input: './virtual-keyboard-unstable-v1.xml',
  output: 'virtual-keyboard-unstable-v1.h',
  command: [
    scanner,
    'client-header',
    '@INPUT@',
    '@OUTPUT@',
  ],
)

input_impl = custom_target('input_impl',
  input: './input-method-unstable-v2.xml',
  output: 'input-method-unstable-v2.c',
  command: [
    scanner,
    'public-code',
    '@INPUT@',
    '@OUTPUT@',
  ],
)

virtual_keyboard_impl = custom_target('virtual_keyboard_impl',
  input: './virtual-keyboard-unstable-v1.xml',
  output: 'virtual-keyboard-unstable-v1.c',
  command: [
    scanner,
    'public-code',
    '@INPUT@',
    '@OUTPUT@',
  ],
)
