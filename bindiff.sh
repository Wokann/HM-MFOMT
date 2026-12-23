#!/bin/bash

usage() {
    printf 'Usage: %s [jp|us]\n' "$0"
    printf 'Default region: us. Positions are hexadecimal and start at 1, as in cmp -l.\n'
}

if [[ $# -eq 1 && $1 == --help ]]; then
    usage
    exit 0
fi
region=$1
if [[ $# -eq 0 ]]; then
    region=us
fi
if [[ $# -gt 1 || ! $region =~ ^(jp|us)$ ]]; then
    usage >&2
    exit 2
fi

set -o pipefail
cmp -l "baserom_$region.gba" "mfomt_$region.gba" | awk '
    function from_octal(value, result, i) {
        for (i = 1; i <= length(value); ++i)
            result = result * 8 + substr(value, i, 1)
        return result
    }

    { printf "%08X %02X %02X\n", $1, from_octal($2), from_octal($3) }
'
