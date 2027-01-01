# Copyright (c) 2007-2026 The NetBSD Foundation, Inc.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-2-Clause

# shellcheck shell=dash
# shellcheck disable=SC2046,SC2086,SC2312

atf_test_case vflag
vflag_head()
{
    atf_set "descr" "Tests that the -v flag works correctly to set" \
                    "configuration variables"
}
vflag_body()
{
    for h in $(get_helpers); do
        atf_check -s eq:0 -o ignore -e ignore ${h} -s $(atf_get_srcdir) \
            -r resfile config_unset
        atf_check -s eq:0 -o ignore -e empty grep 'passed' resfile

        atf_check -s eq:0 -o ignore -e ignore ${h} -s $(atf_get_srcdir) \
            -r resfile -v 'test=' config_empty
        atf_check -s eq:0 -o ignore -e empty grep 'passed' resfile

        atf_check -s eq:0 -o ignore -e ignore ${h} -s $(atf_get_srcdir) \
            -r resfile -v 'test=foo' config_value
        atf_check -s eq:0 -o ignore -e empty grep 'passed' resfile

        atf_check -s eq:0 -o ignore -e ignore -x ${h} -s $(atf_get_srcdir) \
            -r resfile -v \'test=foo bar\' config_multi_value
        atf_check -s eq:0 -o ignore -e empty grep 'passed' resfile
    done
}

atf_init_test_cases()
{
    atf_add_test_case vflag
}

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
