# Copyright (c) 2007-2026 The NetBSD Foundation, Inc.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-2-Clause

# shellcheck shell=dash
# shellcheck disable=SC2312

atf_test_case srcdir
srcdir_head()
{
    atf_set "descr" "Verifies that the source directory can be queried" \
                    "from the initialization function"
}
srcdir_body()
{
    mkdir work
    atf_check -s eq:0 -o empty -e empty cp "$(atf_get_srcdir)/misc_helpers" work
    cat >work/subrs <<EOF
helper_subr() {
    echo "This is a helper subroutine"
}
EOF

    atf_check -s eq:0 -o match:'Calling helper' \
        -o match:'This is a helper subroutine' -e ignore ./work/misc_helpers \
        -s "$(pwd)"/work tp_srcdir
}

atf_init_test_cases()
{
    atf_add_test_case srcdir
}

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
