#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
cmake --build build && ctest --test-dir build --output-on-failure
(cd backend && .venv/bin/python -m pytest)
npm --prefix frontend test
npm --prefix frontend run build
