#!/bin/sh
#
# Copyright (c) 2026 Enji Cooper.
#
# SPDX-License-Identifier: BSD-2-Clause

# Step 2: run `make distcheck`.
#
# `make distcheck` builds the tests, runs them, and subsequently performs a
# style check on the code.

set -eux

: "${AS_ROOT=no}"
: "${CC=cc}"
: "${CODE_COVERAGE_OUTPUT_DIR=build/code_coverage}"
: "${CXX=c++}"
: "${EXTRA_DISTCHECK_CONFIGURE_ARGS=}"

case "$(uname -s)" in
Darwin)
    script_dir="$(realpath "${0%/*}")"
    LSAN_OPTIONS="${LSAN_OPTIONS:+${LSAN_OPTIONS}:}"
    LSAN_OPTIONS="${LSAN_OPTIONS}suppressions=${script_dir}/lsan-macos.supp"
    export LSAN_OPTIONS="${LSAN_OPTIONS}:print_suppressions=0"
    ;;
*)
    ;;
esac

NPROC=$(nproc 2>/dev/null || getconf NPROCESSORS_ONLN 2>/dev/null || echo 1)

f=
f="${f} ATF_BUILD_CC='${CC}'"
f="${f} ATF_BUILD_CXX='${CXX}'"
# Is this being run in a git clone, or with a release artifact? If the former,
# automatically enable developer mode.
if git rev-parse --is-inside-work-tree; then
    f="${f} --enable-developer"
fi
if [ -n "${EXTRA_DISTCHECK_CONFIGURE_ARGS:-}" ]; then
    f="${f} ${EXTRA_DISTCHECK_CONFIGURE_ARGS}"
fi

# shellcheck disable=SC2312
kyua_conf="$(realpath "$(mktemp kyuaconf-XXXXXXXX)")"
trap 'rm -f "${kyua_conf}"' EXIT INT TERM

sudo=

cat >"${kyua_conf}" <<EOF
syntax(2)

unprivileged_user = 'nobody'
EOF

sudo=
if [ "${AS_ROOT}" = yes ]; then
    sudo="sudo -EH"
fi
${sudo} env PATH="${PATH}" make distcheck -j"${NPROC}" \
    CODE_COVERAGE_OUTPUT_DIR="${CODE_COVERAGE_OUTPUT_DIR}" \
    DISTCHECK_CONFIGURE_FLAGS="${f}" \
    KYUA_TEST_CONFIG_FILE="${kyua_conf}"

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4:textwidth=80
