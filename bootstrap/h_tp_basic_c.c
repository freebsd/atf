/* Copyright (c) 2008 The NetBSD Foundation, Inc.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include "atf-c.h"
#include "atf-c/error.h"

ATF_TC(pass);
ATF_TC_HEAD(pass, tc)
{
    atf_tc_set_md_var(tc, "descr", "An empty test case that always passes");
}
ATF_TC_BODY(pass, tc)
{
    atf_tc_pass();
}

ATF_TC(fail);
ATF_TC_HEAD(fail, tc)
{
    atf_tc_set_md_var(tc, "descr", "An empty test case that always fails");
}
ATF_TC_BODY(fail, tc)
{
    atf_tc_fail("On purpose");
}

ATF_TC(skip);
ATF_TC_HEAD(skip, tc)
{
    atf_tc_set_md_var(tc, "descr", "An empty test case that is always skipped");
}
ATF_TC_BODY(skip, tc)
{
    atf_tc_skip("By design");
}

ATF_TC(default);
ATF_TC_HEAD(default, tc)
{
    atf_tc_set_md_var(tc, "descr",
                      "A test case that passes without "
                      "explicitly stating it");
}
ATF_TC_BODY(default, tc)
{
}

ATF_TP_ADD_TCS(tp)
{
    ATF_TP_ADD_TC(tp, pass);
    ATF_TP_ADD_TC(tp, fail);
    ATF_TP_ADD_TC(tp, skip);
    ATF_TP_ADD_TC(tp, default);

    return atf_no_error();
}
