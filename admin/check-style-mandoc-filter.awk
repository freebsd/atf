# Copyright (c) 2027 Enji Cooper.
#
# SPDX-License-Identifier: BSD-2-Clause

BEGIN {
    # NB: there isn't a portable way of figuring this out dynamically.
    SCRIPT = "check-style-mandoc-filter.awk"
}

# Items like "FreeBSD Foundation" and "NetBSD Foundation" can result in false
# positives (ngie-eign/freebsd-src.project-tracking#3) . Ignore these issues.
/consider using OS macro/ {
    msg = SCRIPT ": WARNING: filtering out possible false positive; "
    msg = msg "requires manual inspection (see line below for more details)"
    print msg > "/dev/stderr"
    print > "/dev/stderr"
    next
}
IGNORE_MISSING && /referenced manual not found: Xr / {
    next
}
{
    print "LINE", $0
}
