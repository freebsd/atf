#!/bin/sh
#
# Copyright (c) 2026 Enji Cooper.
#
# SPDX-License-Identifier: BSD-2-Clause

# Run mandoc on source files.

# shellcheck shell=dash

err() {
    local exit_code="$1"; shift
    error "$@"
    exit "${exit_code}"
}
error() {
    echo "${0##*/}: ERROR: install mandoc before running this script"
}

usage() {
    cat <<EOF
usage: ${0##*/} [-iIv] [-b builddir] [-s srcdir] [-w level] file ...

-b builddir     Directory where build artifacts are located.
                Setting this properly avoids false positives with missing
                cross-references.

-i              Ignore missing cross-referenced manpages.

-I              Do not ignore missing cross-referenced manpages.

-s srcdir       Directory where source files are located.
                Setting this properly avoids false positives with missing
                cross-references.

-v              Increase verbosity. Can be specified multiple times.

-w level        Warning level to pass to the mandoc command.

OS-specific defaults:
* FreeBSD: "-I -w all"
* Other: "-i -w warning"

EOF
    exit 1
}

if ! MANDOC="$(command -v mandoc)"; then
    err 1 "This script requires mandoc"
fi

builddir=.
srcdir=.
verbosity=0

case "$(uname)" in
FreeBSD)
    ignore_missing_manpages=0
    wlevel=all
    ;;
*)
    # mandoc dumps out lots of false positives when not run on FreeBSD.
    #
    # FWIW, mandoc can also dump out a ton of false positives when MK_TESTS=no
    # or when the package isn't installed to the base system as well on
    # FreeBSD, but detecting/handling these scenarios aren't worth the
    # complexity.
    ignore_missing_manpages=1
    wlevel=warning
    ;;
esac

while getopts b:iIs:w:v optch; do
    case "${optch}" in
    b)
        builddir="${OPTARG}"
        ;;
    i)
        ignore_missing_manpages=1
        ;;
    I)
        ignore_missing_manpages=0
        ;;
    s)
        srcdir="${OPTARG}"
        ;;
    w)
        wlevel="${OPTARG}"
        ;;
    v)
        : $(( verbosity += 1 ))
        ;;
    *)
        usage
        ;;
    esac
done
shift $(( OPTIND - 1 ))

export MANPATH="${builddir}/doc:${srcdir}/doc"

if ! lint_output_dir="$(mktemp -d manlint-tmp.XXXXXXXX)"; then
    err 1 "Could not create temporary directory for linting results"
fi
trap 'rm -Rf "${lint_output_dir}/"' EXIT INT TERM

exit_code=0
for file in "$@"; do
    lint_output_filtered="${lint_output_dir}/filtered"
    lint_output_raw="${lint_output_dir}/lint"

    "${MANDOC}" -Tlint ${wlevel:+-W "${wlevel}"} "${file}" > \
        "${lint_output_raw}"
    if [ "${verbosity}" -gt 0 ]; then
        cat "${lint_output_raw}"
    fi
    rc=$?
    # Despite what the manpage says, mandoc will exit with `0` if certain
    # issues are reported, e.g., "Consider using OS macro ..". The output must
    # be filtered in that case as well.
    if [ "${rc}" -le 2 ]; then
        awk -vIGNORE_MISSING="${ignore_missing_manpages}" \
            -f "${srcdir}/admin/check-style-mandoc-filter.awk" \
            "${lint_output_raw}" > "${lint_output_filtered}"
        lint_output="${lint_output_filtered}"
    else
        lint_output="${lint_output_raw}"
    fi
    printf "%s: %s - " "${0##*/}" "${file}"
    if [ -s "${lint_output}" ]; then
        echo "NOT OK"
        cat "${lint_output}"
        exit_code=1
    else
        echo "OK"
    fi
done

exit "${exit_code}"

# vim: syntax=sh:expandtab:shiftwidth=4:softtabstop=4
