project(
  'nepenthes',
  ['c', 'cpp'],
  version: run_command('version.sh', 'get-vcs').stdout().strip(),
  meson_version : '>= 1.3.0',
  version : '0.1',
  default_options : ['warning_level=3', 'c_std=c23', 'cpp_std=c++26'],
)

subdir('proto')
subdir('src')
