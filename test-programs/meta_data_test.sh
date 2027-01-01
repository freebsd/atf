# Copyright (c) 2010-2026 The NetBSD Foundation, Inc.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-2-Clause

# shellcheck shell=dash
# shellcheck disable=SC2046,SC2086,SC2312

atf_test_case no_descr
no_descr_head()
{
    atf_set "descr" "Tests that the description may not be present"
}
no_descr_body()
{
    for h in $(get_helpers); do
        atf_check -s eq:0 -o ignore -e ignore ${h} -s $(atf_get_srcdir) -l
        atf_check -s eq:0 -o match:passed -e ignore ${h} -s $(atf_get_srcdir) \
            metadata_no_descr
    done
}

atf_test_case no_head
no_head_head()
{
    atf_set "descr" "Tests that the head may not be present"
}
no_head_body()
{
    for h in $(get_helpers); do
        atf_check -s eq:0 -o ignore -e ignore ${h} -s $(atf_get_srcdir) -l
        atf_check -s eq:0 -o match:passed -e ignore ${h} -s $(atf_get_srcdir) \
            metadata_no_head
    done
}

atf_init_test_cases()
{
    atf_add_test_case no_descr
    atf_add_test_case no_head
}

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
