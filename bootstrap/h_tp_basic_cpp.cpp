// Copyright (c) 2007 The NetBSD Foundation, Inc.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

#include "atf-c++.hpp"

ATF_TEST_CASE(pass);

ATF_TEST_CASE_HEAD(pass)
{
    set_md_var("descr", "An empty test case that always passes");
}

ATF_TEST_CASE_BODY(pass)
{
    ATF_PASS();
}

ATF_TEST_CASE(fail);

ATF_TEST_CASE_HEAD(fail)
{
    set_md_var("descr", "An empty test case that always fails");
}

ATF_TEST_CASE_BODY(fail)
{
    ATF_FAIL("On purpose");
}

ATF_TEST_CASE(skip);

ATF_TEST_CASE_HEAD(skip)
{
    set_md_var("descr", "An empty test case that is always skipped");
}

ATF_TEST_CASE_BODY(skip)
{
    ATF_SKIP("By design");
}

ATF_TEST_CASE(default);

ATF_TEST_CASE_HEAD(default)
{
    set_md_var("descr",
               "A test case that passes without explicitly stating it");
}

ATF_TEST_CASE_BODY(default)
{
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, pass);
    ATF_ADD_TEST_CASE(tcs, fail);
    ATF_ADD_TEST_CASE(tcs, skip);
    ATF_ADD_TEST_CASE(tcs, default);
}
