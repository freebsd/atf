# Copyright (c) 2007-2026 The NetBSD Foundation, Inc.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-2-Clause

# shellcheck shell=dash
# shellcheck disable=SC2086,SC2312

atf_test_case default_status
default_status_head()
{
    atf_set "descr" "Verifies that test cases get the correct default" \
                    "status if they did not provide any"
}
default_status_body()
{
    h="$(atf_get_srcdir)/misc_helpers -s $(atf_get_srcdir)"
    atf_check -s eq:0 -o ignore -e ignore ${h} tc_pass_true
    atf_check -s eq:1 -o ignore -e ignore ${h} tc_pass_false
    atf_check -s eq:1 -o match:'failed:.*body.*non-ok exit code' -e ignore \
        ${h} tc_pass_return_error
    atf_check -s eq:1 -o ignore -e match:'An error' ${h} tc_fail
}

atf_test_case missing_body
missing_body_head()
{
    atf_set "descr" "Verifies that test cases without a body are reported" \
                    "as failed"
}
missing_body_body()
{
    h="$(atf_get_srcdir)/misc_helpers -s $(atf_get_srcdir)"
    atf_check -s eq:1 -o ignore -e ignore ${h} tc_missing_body
}

atf_init_test_cases()
{
    atf_add_test_case default_status
    atf_add_test_case missing_body
}

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
