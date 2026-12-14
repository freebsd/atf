// Copyright (c) 2012 The NetBSD Foundation, Inc.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

#include "atf-c++.hpp"

ATF_TEST_CASE(this_is_used);
ATF_TEST_CASE_HEAD(this_is_used)
{
}
ATF_TEST_CASE_BODY(this_is_used)
{
}

ATF_TEST_CASE(this_is_unused);
ATF_TEST_CASE_HEAD(this_is_unused)
{
}
ATF_TEST_CASE_BODY(this_is_unused)
{
}

ATF_INIT_TEST_CASES(tcs)
{
    ATF_ADD_TEST_CASE(tcs, this_is_used);
    // ATF_ADD_TEST_CASE(tcs, this_is_unused);
}
