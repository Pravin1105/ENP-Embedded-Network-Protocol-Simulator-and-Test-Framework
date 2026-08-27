#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"

echo "=== Running ENP Strict Check (Sanitizers + Python Integration) ==="
cd "$REPO_ROOT"

make clean
make sanitize
make test-python

echo "=== All Checks Passed cleanly under Sanitizers ==="
