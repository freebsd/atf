// Copyright (c) 2007 The NetBSD Foundation, Inc.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

#if !defined(ATF_CXX_MACROS_HPP)
#define ATF_CXX_MACROS_HPP

#include <cstdint> // intmax_t
#include <sstream>
#include <stdexcept>
#include <string> // std::string
#include <type_traits>
#include <vector>

// clang-format: off
#include <atf-c++/tests.hpp>
// clang-format: on

// Do not define inline methods for the test case classes.  Doing so
// significantly increases the memory requirements of GNU G++ during
// compilation.

#define ATF_TEST_CASE_WITHOUT_HEAD(name)                                \
    namespace {                                                         \
    class atfu_tc_##name : public atf::tests::tc {                      \
        void body(void) const;                                          \
                                                                        \
    public:                                                             \
        atfu_tc_##name(void);                                           \
    };                                                                  \
    static atfu_tc_##name* atfu_tcptr_##name;                           \
    atfu_tc_##name::atfu_tc_##name(void) : atf::tests::tc(#name, false) \
    {                                                                   \
    }                                                                   \
    }

#define ATF_TEST_CASE(name)                                             \
    namespace {                                                         \
    class atfu_tc_##name : public atf::tests::tc {                      \
        void head(void);                                                \
        void body(void) const;                                          \
                                                                        \
    public:                                                             \
        atfu_tc_##name(void);                                           \
    };                                                                  \
    static atfu_tc_##name* atfu_tcptr_##name;                           \
    atfu_tc_##name::atfu_tc_##name(void) : atf::tests::tc(#name, false) \
    {                                                                   \
    }                                                                   \
    }

#define ATF_TEST_CASE_WITH_CLEANUP(name)                               \
    namespace {                                                        \
    class atfu_tc_##name : public atf::tests::tc {                     \
        void head(void);                                               \
        void body(void) const;                                         \
        void cleanup(void) const;                                      \
                                                                       \
    public:                                                            \
        atfu_tc_##name(void);                                          \
    };                                                                 \
    static atfu_tc_##name* atfu_tcptr_##name;                          \
    atfu_tc_##name::atfu_tc_##name(void) : atf::tests::tc(#name, true) \
    {                                                                  \
    }                                                                  \
    }

#define ATF_TEST_CASE_NAME(name)    atfu_tc_##name
#define ATF_TEST_CASE_USE(name)     (atfu_tcptr_##name) = NULL

#define ATF_TEST_CASE_HEAD(name)    void atfu_tc_##name::head(void)

#define ATF_TEST_CASE_BODY(name)    void atfu_tc_##name::body(void) const

#define ATF_TEST_CASE_CLEANUP(name) void atfu_tc_##name::cleanup(void) const

#define ATF_FAIL(reason)            atf::tests::tc::fail(reason)

#define ATF_SKIP(reason)            atf::tests::tc::skip(reason)

#define ATF_PASS()                  atf::tests::tc::pass()

#define ATF_CHECK(expression)                                     \
    do {                                                          \
        if (expression) {                                         \
        } else {                                                  \
            std::ostringstream atfu_ss;                           \
            atfu_ss << "Line " << __LINE__ << ": " << #expression \
                    << " not met";                                \
            atf::tests::tc::fail_nonfatal(atfu_ss.str());         \
        }                                                         \
    } while (false)

namespace atf {
namespace tests {
namespace detail {

// Scalars are passed by value so that bit-fields and static const members
// without an out-of-class definition can be compared.  Arrays decay to
// pointers, as they would in the bare expression.
template <typename T,
          typename std::enable_if<std::is_scalar<T>::value, int>::type = 0>
T
operand(T value)
{
    return value;
}

template <
    typename T,
    typename std::enable_if<
        !std::is_scalar<T>::value && !std::is_array<T>::value, int>::type = 0>
const T&
operand(const T& value)
{
    return value;
}

template <typename Compare, typename L, typename R>
void
require_comparison(const Compare& compare, const L& lhs, const R& rhs,
                   const char* lhs_expr, const char* op, const char* rhs_expr,
                   const int line)
{
    if (!compare(lhs, rhs)) {
        std::ostringstream ss;
        ss << "Line " << line << ": " << lhs_expr << " " << op << " "
           << rhs_expr << " not met (" << lhs << " " << op << " " << rhs << ")";
        tc::fail(ss.str());
    }
}

} // namespace detail
} // namespace tests
} // namespace atf

// Do not bind the operands to local references here.  For an operand such as
// f().front(), the object it refers to is gone once the full-expression ends.
#define ATFU_REQUIRE_COMPARISON(lhs, lhs_expr, op, rhs, rhs_expr)           \
    atf::tests::detail::require_comparison(                                 \
        [](const auto& atfu_lhs, const auto& atfu_rhs) {                    \
            return static_cast<bool>(atfu_lhs op atfu_rhs);                 \
        },                                                                  \
        atf::tests::detail::operand(lhs), atf::tests::detail::operand(rhs), \
        lhs_expr, #op, rhs_expr, __LINE__)

#define ATF_REQUIRE(expression)                                   \
    do {                                                          \
        if (expression) {                                         \
        } else {                                                  \
            std::ostringstream atfu_ss;                           \
            atfu_ss << "Line " << __LINE__ << ": " << #expression \
                    << " not met";                                \
            atf::tests::tc::fail(atfu_ss.str());                  \
        }                                                         \
    } while (false)

#define ATF_CHECK_EQ(expected, actual)                          \
    do {                                                        \
        if ((expected) != (actual)) {                           \
            std::ostringstream atfu_ss;                         \
            atfu_ss << "Line " << __LINE__ << ": " << #expected \
                    << " != " << #actual << " (" << (expected)  \
                    << " != " << (actual) << ")";               \
            atf::tests::tc::fail_nonfatal(atfu_ss.str());       \
        }                                                       \
    } while (false)

#define ATF_REQUIRE_EQ(expected, actual)                        \
    do {                                                        \
        if ((expected) != (actual)) {                           \
            std::ostringstream atfu_ss;                         \
            atfu_ss << "Line " << __LINE__ << ": " << #expected \
                    << " != " << #actual << " (" << (expected)  \
                    << " != " << (actual) << ")";               \
            atf::tests::tc::fail(atfu_ss.str());                \
        }                                                       \
    } while (false)

#define ATF_REQUIRE_NE(lhs, rhs) \
    ATFU_REQUIRE_COMPARISON((lhs), #lhs, !=, (rhs), #rhs)

#define ATF_REQUIRE_LT(lhs, rhs) \
    ATFU_REQUIRE_COMPARISON((lhs), #lhs, <, (rhs), #rhs)

#define ATF_REQUIRE_LE(lhs, rhs) \
    ATFU_REQUIRE_COMPARISON((lhs), #lhs, <=, (rhs), #rhs)

#define ATF_REQUIRE_GT(lhs, rhs) \
    ATFU_REQUIRE_COMPARISON((lhs), #lhs, >, (rhs), #rhs)

#define ATF_REQUIRE_GE(lhs, rhs) \
    ATFU_REQUIRE_COMPARISON((lhs), #lhs, >=, (rhs), #rhs)

#define ATF_CHECK_INTEQ(expected, actual)                         \
    do {                                                          \
        intmax_t _atf_expected = (expected);                      \
        intmax_t _atf_actual = (actual);                          \
        if (_atf_expected != _atf_actual) {                       \
            std::ostringstream atfu_ss;                           \
            atfu_ss << "Line " << __LINE__ << ": " << #expected   \
                    << " != " << #actual << " (" << _atf_expected \
                    << " != " << _atf_actual << ")";              \
            atf::tests::tc::fail_nonfatal(atfu_ss.str());         \
        }                                                         \
    } while (false)

#define ATF_REQUIRE_INTEQ(expected, actual)                       \
    do {                                                          \
        intmax_t _atf_expected = (expected);                      \
        intmax_t _atf_actual = (actual);                          \
        if (_atf_expected != _atf_actual) {                       \
            std::ostringstream atfu_ss;                           \
            atfu_ss << "Line " << __LINE__ << ": " << #expected   \
                    << " != " << #actual << " (" << _atf_expected \
                    << " != " << _atf_actual << ")";              \
            atf::tests::tc::fail(atfu_ss.str());                  \
        }                                                         \
    } while (false)

#define ATF_CHECK_STREQ(expected, actual)                         \
    do {                                                          \
        const std::string _atf_expected = (expected);             \
        const std::string _atf_actual = (actual);                 \
        if (_atf_expected != _atf_actual) {                       \
            std::ostringstream atfu_ss;                           \
            atfu_ss << "Line " << __LINE__ << ": " << #expected   \
                    << " != " << #actual << " (" << _atf_expected \
                    << " != " << _atf_actual << ")";              \
            atf::tests::tc::fail_nonfatal(atfu_ss.str());         \
        }                                                         \
    } while (false)

#define ATF_REQUIRE_STREQ(expected, actual)                       \
    do {                                                          \
        const std::string _atf_expected = (expected);             \
        const std::string _atf_actual = (actual);                 \
        if (_atf_expected != _atf_actual) {                       \
            std::ostringstream atfu_ss;                           \
            atfu_ss << "Line " << __LINE__ << ": " << #expected   \
                    << " != " << #actual << " (" << _atf_expected \
                    << " != " << _atf_actual << ")";              \
            atf::tests::tc::fail(atfu_ss.str());                  \
        }                                                         \
    } while (false)

#define ATF_CHECK_IN(element, collection) \
    ATF_CHECK((collection).find(element) != (collection).end())

#define ATF_REQUIRE_IN(element, collection) \
    ATF_REQUIRE((collection).find(element) != (collection).end())

#define ATF_CHECK_NOT_IN(element, collection) \
    ATF_CHECK((collection).find(element) == (collection).end())

#define ATF_REQUIRE_NOT_IN(element, collection) \
    ATF_REQUIRE((collection).find(element) == (collection).end())

#define ATF_CHECK_MATCH(regexp, exp_string)                         \
    do {                                                            \
        const std::string _atf_regexp = (regexp);                   \
        const std::string _atf_string = (exp_string);               \
        if (!atf::tests::detail::match(_atf_regexp, _atf_string)) { \
            std::ostringstream atfu_ss;                             \
            atfu_ss << "Line " << __LINE__ << ": '" << _atf_string  \
                    << "' does not "                                \
                    << "match regexp '" << _atf_regexp << "'";      \
            atf::tests::tc::fail_nonfatal(atfu_ss.str());           \
        }                                                           \
    } while (false)

#define ATF_REQUIRE_MATCH(regexp, exp_string)                       \
    do {                                                            \
        const std::string _atf_regexp = (regexp);                   \
        const std::string _atf_string = (exp_string);               \
        if (!atf::tests::detail::match(_atf_regexp, _atf_string)) { \
            std::ostringstream atfu_ss;                             \
            atfu_ss << "Line " << __LINE__ << ": '" << _atf_string  \
                    << "' does not "                                \
                    << "match regexp '" << _atf_regexp << "'";      \
            atf::tests::tc::fail(atfu_ss.str());                    \
        }                                                           \
    } while (false)

#define ATF_CHECK_THROW(expected_exception, statement)                       \
    do {                                                                     \
        try {                                                                \
            statement;                                                       \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " did not throw " #expected_exception \
                       " as expected";                                       \
            atf::tests::tc::fail_nonfatal(atfu_ss.str());                    \
        } catch (const expected_exception&) {                                \
        } catch (const std::exception& atfu_e) {                             \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " threw an "                          \
                       "unexpected error (not " #expected_exception "): "    \
                    << atfu_e.what();                                        \
            atf::tests::tc::fail_nonfatal(atfu_ss.str());                    \
        } catch (...) {                                                      \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " threw an "                          \
                       "unexpected error (not " #expected_exception ")";     \
            atf::tests::tc::fail_nonfatal(atfu_ss.str());                    \
        }                                                                    \
    } while (false)

#define ATF_REQUIRE_THROW(expected_exception, statement)                     \
    do {                                                                     \
        try {                                                                \
            statement;                                                       \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " did not throw " #expected_exception \
                       " as expected";                                       \
            atf::tests::tc::fail(atfu_ss.str());                             \
        } catch (const expected_exception&) {                                \
        } catch (const std::exception& atfu_e) {                             \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " threw an "                          \
                       "unexpected error (not " #expected_exception "): "    \
                    << atfu_e.what();                                        \
            atf::tests::tc::fail(atfu_ss.str());                             \
        } catch (...) {                                                      \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " threw an "                          \
                       "unexpected error (not " #expected_exception ")";     \
            atf::tests::tc::fail(atfu_ss.str());                             \
        }                                                                    \
    } while (false)

#define ATF_CHECK_THROW_RE(expected_exception, regexp, statement)            \
    do {                                                                     \
        try {                                                                \
            statement;                                                       \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " did not throw " #expected_exception \
                       " as expected";                                       \
            atf::tests::tc::fail_nonfatal(atfu_ss.str());                    \
        } catch (const expected_exception& e) {                              \
            const std::string _atf_regexp = (regexp);                        \
            if (!atf::tests::detail::match(_atf_regexp, e.what())) {         \
                std::ostringstream atfu_ss;                                  \
                atfu_ss << "Line " << __LINE__                               \
                        << ": " #statement " threw " #expected_exception "(" \
                        << e.what() << "), but does not match '"             \
                        << _atf_regexp << "'";                               \
                atf::tests::tc::fail_nonfatal(atfu_ss.str());                \
            }                                                                \
        } catch (const std::exception& atfu_e) {                             \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " threw an "                          \
                       "unexpected error (not " #expected_exception "): "    \
                    << atfu_e.what();                                        \
            atf::tests::tc::fail_nonfatal(atfu_ss.str());                    \
        } catch (...) {                                                      \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " threw an "                          \
                       "unexpected error (not " #expected_exception ")";     \
            atf::tests::tc::fail_nonfatal(atfu_ss.str());                    \
        }                                                                    \
    } while (false)

#define ATF_REQUIRE_THROW_RE(expected_exception, regexp, statement)          \
    do {                                                                     \
        try {                                                                \
            statement;                                                       \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " did not throw " #expected_exception \
                       " as expected";                                       \
            atf::tests::tc::fail(atfu_ss.str());                             \
        } catch (const expected_exception& e) {                              \
            const std::string _atf_regexp = (regexp);                        \
            if (!atf::tests::detail::match(_atf_regexp, e.what())) {         \
                std::ostringstream atfu_ss;                                  \
                atfu_ss << "Line " << __LINE__                               \
                        << ": " #statement " threw " #expected_exception "(" \
                        << e.what() << "), but does not match '"             \
                        << _atf_regexp << "'";                               \
                atf::tests::tc::fail(atfu_ss.str());                         \
            }                                                                \
        } catch (const std::exception& atfu_e) {                             \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " threw an "                          \
                       "unexpected error (not " #expected_exception "): "    \
                    << atfu_e.what();                                        \
            atf::tests::tc::fail(atfu_ss.str());                             \
        } catch (...) {                                                      \
            std::ostringstream atfu_ss;                                      \
            atfu_ss << "Line " << __LINE__                                   \
                    << ": " #statement " threw an "                          \
                       "unexpected error (not " #expected_exception ")";     \
            atf::tests::tc::fail(atfu_ss.str());                             \
        }                                                                    \
    } while (false)

#define ATF_CHECK_ERRNO(expected_errno, bool_expr)                  \
    atf::tests::tc::check_errno(__FILE__, __LINE__, expected_errno, \
                                #bool_expr, bool_expr)

#define ATF_REQUIRE_ERRNO(expected_errno, bool_expr)                  \
    atf::tests::tc::require_errno(__FILE__, __LINE__, expected_errno, \
                                  #bool_expr, bool_expr)

#define ATF_INIT_TEST_CASES(tcs)                                      \
    namespace atf {                                                   \
    namespace tests {                                                 \
    int run_tp(int, char**, void (*)(std::vector<atf::tests::tc*>&)); \
    }                                                                 \
    }                                                                 \
                                                                      \
    static void atfu_init_tcs(std::vector<atf::tests::tc*>&);         \
                                                                      \
    int main(int argc, char** argv)                                   \
    {                                                                 \
        return atf::tests::run_tp(argc, argv, atfu_init_tcs);         \
    }                                                                 \
                                                                      \
    static void atfu_init_tcs(std::vector<atf::tests::tc*>& tcs)

#define ATF_ADD_TEST_CASE(tcs, tcname)                \
    do {                                              \
        atfu_tcptr_##tcname = new atfu_tc_##tcname(); \
        (tcs).push_back(atfu_tcptr_##tcname);         \
    } while (0);

#endif // !defined(ATF_CXX_MACROS_HPP)
