# Copyright (c) 2026 Enji Cooper <ngie@FreeBSD.org>.
# All Rights Reserved.
#
# SPDX-License-Identifier: BSD-2-Clause

# shellcheck shell=dash

atf_test_case atf_require_feature_basic
atf_require_feature_basic_head()
{
    atf_set "descr" \
        "Verifies that 'atf_require_feature' functions in the positive case."
}
atf_require_feature_basic_body()
{
    # shellcheck disable=SC2329
    _atf_require_feature() {
        true
    }
    atf_require_feature "bogus"
}

atf_test_case atf_require_feature_skip
atf_require_feature_skip_head()
{
    atf_set "descr" \
        "atf_require_feature: verifies the test is skipped when the features " \
        "are not present."
}
atf_require_feature_skip_body()
{
    # shellcheck disable=SC2329
    _atf_require_feature() {
        false
    }
    atf_expect_skip "Testcase should skip."
    atf_require_feature "bogus"
}

atf_test_case require_features_skip
require_features_skip_head()
{
    atf_set "descr" \
        "Verifies tests are skipped when the required OS feature isn't present."
    atf_set "require.features" "nonexistent"
}
require_features_skip_body()
{
    atf_fail "This should never be reached."
}

atf_init_test_cases()
{
    atf_add_test_case atf_require_feature_basic
    atf_add_test_case atf_require_feature_skip
    atf_add_test_case require_features_skip
}

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
