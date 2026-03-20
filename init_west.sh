#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MANIFEST_URL="${MANIFEST_URL:-https://github.com/zephyrproject-rtos/zephyr}"

if ! command -v west >/dev/null 2>&1; then
  echo "west is not installed or not on PATH. Install with: pip3 install --user west"
  exit 1
fi

if [[ -d "${ROOT_DIR}/.west" ]]; then
  echo "West workspace already exists at ${ROOT_DIR}"
else
  echo "Initializing west workspace in ${ROOT_DIR}"
  echo "Zephyr sources will be at ${ROOT_DIR}/zephyr"
  west init -m "${MANIFEST_URL}" "${ROOT_DIR}"
fi

west update
west zephyr-export

echo "West workspace initialized at ${ROOT_DIR}"
