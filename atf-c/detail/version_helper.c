/* Copyright (c) 2014 Google Inc.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-2-Clause
 */

#if defined(HAVE_CONFIG_H)
#include "config.h"
#endif

#include <stdio.h>
#include <stdlib.h>

int
main(void)
{
    printf("%s\n", PACKAGE_VERSION);
    return EXIT_SUCCESS;
}
