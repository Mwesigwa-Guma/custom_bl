#!/usr/bin/env bash
set -euo pipefail

usage() {
  echo "Usage: $0 --bl|--app"
  exit 1
}

if [[ $# -ne 1 ]]; then
  usage
fi

case "$1" in
  --bl)  target="bl" 
      west build -p always -b  nucleo_f401re "$target" -d build/bl
      exit 0
      ;;
  --app) target="app" 
      west build -p always -b nucleo_f401re "$target" -d build/app
      exit 0
      ;;
  *) usage ;;
esac

