# Copyright (c) 2007-2026 The NetBSD Foundation, Inc.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-2-Clause

function warn(msg) {
    print FILENAME "[" FNR "]: " msg > "/dev/stderr"
    error = 1
}

BEGIN {
    skip = 0
    error = 0
}

/NOLINTBEGIN/ {
    skip = 1
    next
}

/NOLINTEND/ {
    skip = 0
    next
}

/NOLINT/ {
    next
}

{
    if (skip)
        next

    if (length > 80)
        warn("Line too long to fit on screen")
}

/^ *\t+/ {
    if (! match(FILENAME, "Makefile"))
        warn("Tab character used for indentation");
}

END {
    if (skip)
        warn("Missing NOLINTEND");
    if (error)
        exit 1
}

# vim: syntax=awk:expandtab:shiftwidth=4:softtabstop=4
