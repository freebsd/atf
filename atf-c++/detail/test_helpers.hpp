// Copyright (c) 2009 The NetBSD Foundation, Inc.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

#if defined(ATF_CXX_DETAIL_TEST_HELPERS_H)
#error "Cannot include test_helpers.hpp more than once."
#else
#define ATF_CXX_DETAIL_TEST_HELPERS_H
#endif

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <utility>

#include "atf-c++.hpp"
#include "atf-c++/detail/env.hpp"
#include "atf-c++/detail/process.hpp"

#define HEADER_TC(name, hdrname)                                      \
    ATF_TEST_CASE(name);                                              \
    ATF_TEST_CASE_HEAD(name)                                          \
    {                                                                 \
        set_md_var("descr",                                           \
                   "Tests that the " hdrname " file can be "          \
                   "included on its own, without any prerequisites"); \
    }                                                                 \
    ATF_TEST_CASE_BODY(name)                                          \
    {                                                                 \
        header_check(hdrname);                                        \
    }

#define BUILD_TC(name, sfile, descr, failmsg)        \
    ATF_TEST_CASE(name);                             \
    ATF_TEST_CASE_HEAD(name)                         \
    {                                                \
        set_md_var("descr", descr);                  \
    }                                                \
    ATF_TEST_CASE_BODY(name)                         \
    {                                                \
        if (!build_check_cxx_o_srcdir(*this, sfile)) \
            ATF_FAIL(failmsg);                       \
    }

namespace atf {
namespace tests {
class tc;
}
}

void header_check(const char*);
bool build_check_cxx_o(const char*);
bool build_check_cxx_o_srcdir(const atf::tests::tc&, const char*);
atf::fs::path get_process_helpers_path(const atf::tests::tc&, bool);

struct run_h_tc_data {
    const atf::tests::vars_map& m_config;

    run_h_tc_data(const atf::tests::vars_map& config) : m_config(config)
    {
    }
};

template <class TestCase>
void
run_h_tc_child(void* v)
{
    run_h_tc_data* data = static_cast<run_h_tc_data*>(v);

    TestCase tc;
    tc.init(data->m_config);
    tc.run("result");
    std::exit(EXIT_SUCCESS);
}

template <class TestCase>
void
run_h_tc(atf::tests::vars_map config = atf::tests::vars_map())
{
    run_h_tc_data data(config);
    atf::process::child c = atf::process::fork(
        run_h_tc_child<TestCase>,
        atf::process::stream_redirect_path(atf::fs::path("stdout")),
        atf::process::stream_redirect_path(atf::fs::path("stderr")), &data);
    const atf::process::status s = c.wait();
    ATF_REQUIRE(s.exited());
}
