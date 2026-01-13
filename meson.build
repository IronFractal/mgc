# @file meson.build
# @author James Hatfield
# @date 2025-11-11
# SPDX-License-Identifier: MIT
project(
    'mgc',
    'cpp',
    default_options: [
        'werror=true',
        'cpp_std=c++23',
        'warning_level=3',
    ],
    meson_version: '>=1.1.0',
)

mgc_opts = []
mgc_deps = []

inja_dep = subproject(
    'inja',
    default_options: [
        'build_tests=false',
    ],
).get_variable('inja_dep')

argparse_dep = subproject(
    'argparse',
    default_options: [
    ],
).get_variable('argparse_dep')

mgc_deps += [
    inja_dep,
    argparse_dep,
]

if get_option('enable_asan')
    mgc_opts += ['b_sanitize=address']
endif

mgc_srcs = files([
    'src/main.cpp',
])

executable(
    meson.project_name(),
    mgc_srcs,
    install: true,
    dependencies: mgc_deps,
    override_options: mgc_opts,
)
