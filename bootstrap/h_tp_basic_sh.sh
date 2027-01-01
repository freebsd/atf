# Copyright (c) 2007-2026 The NetBSD Foundation, Inc.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-2-Clause

# shellcheck shell=dash
# shellcheck disable=SC3033

atf_test_case pass
pass_head()
{
    atf_set "descr" "An empty test case that always passes"
}
pass_body()
{
    atf_pass
}

atf_test_case fail
fail_head()
{
    atf_set "descr" "An empty test case that always fails"
}
fail_body()
{
    atf_fail "On purpose"
}

atf_test_case skip
skip_head()
{
    atf_set "descr" "An empty test case that is always skipped"
}
skip_body()
{
    atf_skip "By design"
}

atf_test_case default
default_head()
{
    atf_set "descr" "A test case that passes without explicitly" \
                    "stating it"
}
default_body()
{
    :
}

atf_init_test_cases()
{
    atf_add_test_case pass
    atf_add_test_case fail
    atf_add_test_case skip
    atf_add_test_case default
}

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
