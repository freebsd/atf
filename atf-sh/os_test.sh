# Copyright (c) 2026 Enji Cooper <ngie@FreeBSD.org>.
# All Rights Reserved.
#
# SPDX-License-Identifier: BSD-2-Clause

atf_test_case atf_require_os_basic
atf_require_os_basic_head()
{
    atf_set "descr" \
        "Verifies that 'atf_require_os' functions in the positive case."
}
atf_require_os_basic_body()
{
    _atf_require_os() {
        true
    }
    atf_require_os "bogus"
}

atf_test_case atf_require_os_skip
atf_require_os_skip_head()
{
    atf_set "descr" \
        "atf_require_os: verifies the test is skipped when not running on "\
        "the targeted OS"
}
atf_require_os_skip_body()
{
    _atf_require_os() {
        false
    }
    atf_expect_skip "Testcase should skip."
    atf_require_os "bogus"
}

atf_test_case require_os_skip
require_os_skip_head()
{
    atf_set "descr" \
        "Verifies tests are skipped when the required OS isn't present."
    atf_set "require.os" "nonexistent"
}
require_os_skip_body()
{
    atf_fail "This should never be reached."
}

atf_init_test_cases()
{
    atf_add_test_case atf_require_os_basic
    atf_add_test_case atf_require_os_skip
    atf_add_test_case require_os_skip
}

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
