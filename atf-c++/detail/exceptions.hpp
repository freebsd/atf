// Copyright (c) 2007 The NetBSD Foundation, Inc.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

#if !defined(ATF_CXX_DETAIL_EXCEPTIONS_HPP)
#define ATF_CXX_DETAIL_EXCEPTIONS_HPP

#include <stdexcept>
#include <string>

extern "C" {
struct atf_error;
}

namespace atf {

class system_error : public std::runtime_error {
    int m_sys_err;
    mutable std::string m_message;

public:
    system_error(const std::string&, const std::string&, int);
    ~system_error(void) throw();

    int code(void) const throw();
    const char* what(void) const throw();
};

void throw_atf_error(struct atf_error*);

} // namespace atf

#endif // !defined(ATF_CXX_DETAIL_EXCEPTIONS_HPP)
