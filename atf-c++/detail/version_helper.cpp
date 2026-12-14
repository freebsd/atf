// Copyright (c) 2014 Google Inc.
// All rights reserved.
//
// SPDX-License-Identifier: BSD-2-Clause

#if defined(HAVE_CONFIG_H)
#include "config.h"
#endif

#include <cstdlib>
#include <iostream>

int
main(void)
{
    std::cout << PACKAGE_VERSION << "\n";
    return EXIT_SUCCESS;
}
