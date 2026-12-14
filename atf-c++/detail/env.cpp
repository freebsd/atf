// Copyright (c) 2007 The NetBSD Foundation, Inc.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

#include "atf-c++/detail/env.hpp"

extern "C" {
#include "atf-c/detail/env.h"
#include "atf-c/error.h"
}

#include "atf-c++/detail/exceptions.hpp"
#include "atf-c++/detail/sanity.hpp"

namespace impl = atf::env;
#define IMPL_NAME "atf::env"

// ------------------------------------------------------------------------
// Free functions.
// ------------------------------------------------------------------------

std::string
impl::get(const std::string& name)
{
    return atf_env_get(name.c_str());
}

std::string
impl::get(const std::string& name, const std::string& default_value)
{
    return atf_env_get_with_default(name.c_str(), default_value.c_str());
}

bool
impl::has(const std::string& name)
{
    return atf_env_has(name.c_str());
}

void
impl::set(const std::string& name, const std::string& val)
{
    atf_error_t err = atf_env_set(name.c_str(), val.c_str());
    if (atf_is_error(err))
        throw_atf_error(err);
}

void
impl::unset(const std::string& name)
{
    atf_error_t err = atf_env_unset(name.c_str());
    if (atf_is_error(err))
        throw_atf_error(err);
}
