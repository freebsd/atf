# Copyright (c) 2009-2026 The NetBSD Foundation, Inc.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-2-Clause

# shellcheck shell=dash
# shellcheck disable=SC3033

atf_test_case @TC_NAME@
@TC_NAME@_head()
{
    atf_set "descr" "An empty test case that always fails"
}
@TC_NAME@_body()
{
    echo "ignore-me"
    echo "ignore-me" 1>&2
    atf_fail "No reason"
}

atf_init_test_cases()
{
    atf_add_test_case @TC_NAME@
}

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
