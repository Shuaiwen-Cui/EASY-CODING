#!/usr/bin/env bash

set -euo pipefail

# Upload all EASY-CODING changes on the current branch.
# Usage: bash linux-upload.sh [commit message]

REPO_URL="https://github.com/Shuaiwen-Cui/EASY-CODING.git"

if ! command -v git >/dev/null 2>&1; then
  echo "[ERROR] Git is not installed or is not available in PATH." >&2
  exit 1
fi

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

if ! git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
  echo "[ERROR] This script is not inside a Git repository." >&2
  exit 1
fi

PUSH_URLS="$(git remote get-url --push --all origin)"
if [[ "$PUSH_URLS" != "$REPO_URL" ]]; then
  echo "[ERROR] Expected origin to push only to $REPO_URL" >&2
  exit 1
fi

BRANCH="$(git branch --show-current)"
if [[ -z "$BRANCH" ]]; then
  echo "[ERROR] Cannot upload while Git is in detached HEAD state." >&2
  exit 1
fi

COMMIT_MESSAGE="${*:-Update EASY-CODING $(date '+%Y-%m-%d %H:%M:%S')}"

echo "[1/3] Staging all changes..."
git add -A

if git diff --cached --quiet; then
  echo "[2/3] No new changes to commit."
else
  status=$?
  if [[ $status -ne 1 ]]; then
    exit "$status"
  fi
  echo "[2/3] Creating commit..."
  git commit -m "$COMMIT_MESSAGE"
fi

echo "[3/3] Pushing branch \"$BRANCH\" to origin..."
git push -u origin "$BRANCH"

echo "[SUCCESS] Repository uploaded successfully."
