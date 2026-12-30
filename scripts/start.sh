#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
(cd backend && exec .venv/bin/python -m uvicorn app.main:app) &
trap "kill $!" EXIT
npm --prefix frontend run dev
