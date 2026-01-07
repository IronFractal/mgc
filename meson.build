# @file meson.build
# @author James Hatfield
# @date 2025-11-11
# SPDX-License-Identifier: MIT
project(
    'mgc',
    'c',
    default_options: [
        'werror=true',
        'c_std=c23',
        'warning_level=3',
    ],
    meson_version: '>=1.1.0',
)

mgc_opts = []
mgc_deps = []

mgc_deps += [
]

if get_option('enable_asan')
    mgc_opts += ['b_sanitize=address']
endif

mgc_srcs = files([
    'src/main.c',
])

executable(
    meson.project_name(),
    mgc_srcs,
    dependencies: mgc_deps,
    override_options: mgc_opts,
#    include_directories: include_directories('include'),
)
