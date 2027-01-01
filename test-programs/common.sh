# Copyright (c) 2008-2026 The NetBSD Foundation, Inc.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-2-Clause

# shellcheck shell=dash

get_helpers()
{
    srcdir="$(atf_get_srcdir)"

    if [ ${#} -eq 0 ]; then
        set -- c_helpers cpp_helpers sh_helpers
    fi

    for h_name in "${@}"; do
        echo "${srcdir}/${h_name}"
    done
}

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
