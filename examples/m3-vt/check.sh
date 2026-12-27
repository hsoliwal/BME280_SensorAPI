#!/bin/sh
# SPDX-License-Identifier: Apache-2.0
set -eu
here=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
sdk=$(CDPATH= cd -- "${1:-$here/../..}" && pwd)
(cd "$sdk" && sha256sum -c -) <<'PINS'
6f144510e103f0ab1a24244a71f7ff8ab7f23147b4899aa7bfd0f526062d2163  bme280.h
541bbd32498b8603bc8fe8eafac26b15d09fb032d37448ca88e7aa398d6a0769  bme280_defs.h
PINS
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

cc -std=c11 -Wall -Wextra -Werror -I"$tmp" -isystem "$sdk" "$here/test.c" -o "$tmp/check"
"$tmp/check"
echo "PASS BOSCH synthetic host checks"
