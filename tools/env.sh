# Source me: . tools/env.sh <esp32|esp32s3|esp32c3>
IDF_PATH_DIR="${IDF_PATH_DIR:-$HOME/esp/esp-idf-v5.0.1}"
. "$IDF_PATH_DIR/export.sh" >/dev/null
[ -f "$HOME/export-esp.sh" ] && . "$HOME/export-esp.sh"   # written by espup for the Xtensa targets
[ -n "${1:-}" ] && idf.py set-target "$1"
