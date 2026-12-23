#!/bin/bash

usage() {
    printf 'Usage: %s OFFSET LENGTH [jp|us]\n' "$0"
    printf 'Use zero-based ROM offsets. Numbers can be decimal or hexadecimal. Default region: us.\n'
}

if [[ $# -eq 1 && $1 == --help ]]; then
    usage
    exit 0
fi
region=$3
if [[ $# -eq 2 ]]; then
    region=us
fi
number='^(0[xX][0-9a-fA-F]+|0|[1-9][0-9]*)$'
if [[ $# -lt 2 || $# -gt 3 || ! $region =~ ^(jp|us)$ || ! $1 =~ $number || ! $2 =~ $number ]]; then
    usage >&2
    exit 2
fi

set -e
toolchain=${TOOLCHAIN:-${DEVKITARM:-}}
objdump=arm-none-eabi-objdump
if [[ -n $toolchain ]]; then
    objdump="$toolchain/bin/$objdump"
fi
options=(-D -bbinary -marmv4t -Mforce-thumb "--start-address=$(($1))" "--stop-address=$(($1 + $2))")
original="baserom_$region"
built="mfomt_$region"
"$objdump" "${options[@]}" "$original.gba" > "$original.dump"
"$objdump" "${options[@]}" "$built.gba" > "$built.dump"

# Skip only the input filename banner, keeping the generated dumps intact.
diff -u -L "$original.dump" -L "$built.dump" \
    <(sed '1,3{/:[[:blank:]]*file format /d;}' "$original.dump") \
    <(sed '1,3{/:[[:blank:]]*file format /d;}' "$built.dump")
