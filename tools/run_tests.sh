#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(dirname "$SCRIPT_DIR")"

echo "=== Running ENP Test Suite ==="
cd "$REPO_ROOT"

make clean
make test-c
make test-python

echo "=== All Tests Passed Successfully ==="
