#! /bin/sh
# Copyright (c) 2007-2026 The NetBSD Foundation, Inc.
# All rights reserved.
#
# SPDX-License-Identifier: BSD-2-Clause

# shellcheck disable=SC2312

Prog_Name=${0##*/}

if [ ! -f ./atf-c.h ]; then
    echo "${Prog_Name}: must be run from top source directory" 1>&2
    exit 1
fi

if [ ! -f configure ]; then
    echo "${Prog_Name}: configure not found; nothing to clean?" 1>&2
    exit 1
fi

[ -f Makefile ] || ./configure
make distclean

# Top-level directory.
rm -f Makefile.in
rm -f aclocal.m4
rm -rf autom4te.cache
rm -f config.h.in*
rm -f configure
rm -f mkinstalldirs
rm -f atf-*.tar.gz
rm -rf release-test

# admin directory.
rm -f admin/ar-lib
rm -f admin/compile
rm -f admin/config.guess
rm -f admin/config.sub
rm -f admin/depcomp
rm -f admin/install-sh
rm -f admin/ltmain.sh
rm -f admin/mdate-sh
rm -f admin/missing

# bootstrap directory.
rm -f bootstrap/package.m4
rm -f bootstrap/testsuite

# m4 directory.
rm -f m4/libtool.m4
rm -f m4/lt*.m4

# Files and directories spread all around the tree.
find . -name '#*' -delete
find . -name '*~' -delete
find . -name .deps -delete
find . -name .gdb_history -delete
find . -name .libs -print0 | xargs -0 rm -rf
find . -name .tmp -print0 | xargs -0 rm -rf

# Show remaining files.
if [ -n "${GIT}" ]; then
    echo ">>> untracked and ignored files"
    "${GIT}" status --porcelain --ignored | grep -E '^(\?\?|!!)' || true
fi

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
