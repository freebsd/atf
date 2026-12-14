// Copyright (c) 2009 The NetBSD Foundation, Inc.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

#if !defined(ATF_CXX_BUILD_HPP)
#define ATF_CXX_BUILD_HPP

#include <string>

namespace atf {

namespace process {
class argv_array;
} // namespace process

namespace build {

// ------------------------------------------------------------------------
// Free functions.
// ------------------------------------------------------------------------

process::argv_array c_o(const std::string&, const std::string&,
                        const process::argv_array&);
process::argv_array cpp(const std::string&, const std::string&,
                        const process::argv_array&);
process::argv_array cxx_o(const std::string&, const std::string&,
                          const process::argv_array&);

} // namespace build
} // namespace atf

#endif // !defined(ATF_CXX_BUILD_HPP)
