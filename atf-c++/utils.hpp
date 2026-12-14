// Copyright (c) 2007 The NetBSD Foundation, Inc.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

#if !defined(ATF_CXX_UTILS_HPP)
#define ATF_CXX_UTILS_HPP

extern "C" {
#include <unistd.h>
}

#include <string>

namespace atf {
namespace utils {

void cat_file(const std::string&, const std::string&);
bool compare_file(const std::string&, const std::string&);
void copy_file(const std::string&, const std::string&);
void create_file(const std::string&, const std::string&);
bool file_exists(const std::string&);
pid_t fork(void);
void reset_resultsfile(void);
bool grep_file(const std::string&, const std::string&);
bool grep_string(const std::string&, const std::string&);
void redirect(const int, const std::string&);
void wait(const pid_t, const int, const std::string&, const std::string&);

template <typename Collection>
bool
grep_collection(const std::string& regexp, const Collection& collection)
{
    for (typename Collection::const_iterator iter = collection.begin();
         iter != collection.end(); ++iter) {
        if (grep_string(regexp, *iter))
            return true;
    }
    return false;
}

} // namespace utils
} // namespace atf

#endif // !defined(ATF_CXX_UTILS_HPP)
