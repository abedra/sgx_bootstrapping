#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cd "$work"
ln -s "$root/enclave.signed.so" .

expect_failure() {
  if "$@"; then
    echo "Unexpected success: $*" >&2
    exit 1
  fi
}

expect_failure "$root/unseal"

printf '12345\n' | "$root/provision"
"$root/unseal" | grep -Fx 'persistence.seal unsealed to: 12345'

printf '%s\n' -1 | "$root/provision"
"$root/unseal" | grep -Fx 'persistence.seal unsealed to: -1'
cp persistence.seal original.seal

expect_failure "$root/provision" <<< '12oops'
expect_failure "$root/provision" <<< '999999999999999999'
expect_failure "$root/provision" <<< ''
cmp persistence.seal original.seal

truncate -s 1 persistence.seal
expect_failure "$root/unseal"
cp original.seal persistence.seal
printf x >> persistence.seal
expect_failure "$root/unseal"

# Flip the last ciphertext byte while retaining the expected total size.
head -c -1 original.seal > persistence.seal
last_byte=$(tail -c 1 original.seal | od -An -tu1)
if (( last_byte == 0 )); then
  printf '\001' >> persistence.seal
else
  printf '\000' >> persistence.seal
fi
expect_failure "$root/unseal"

rm persistence.seal
mkdir persistence.seal
expect_failure "$root/provision" <<< '12345'

# Verify write and close errors (as distinct from failure to open a path).
rmdir persistence.seal
ln -s /dev/full persistence.seal
expect_failure "$root/provision" <<< '12345'

echo 'Sealing checks passed.'
