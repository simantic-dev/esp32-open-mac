# Source me: . tools/env.sh <esp32|esp32s3|esp32c3>
IDF_PATH_DIR="${IDF_PATH_DIR:-$HOME/esp/esp-idf-v5.0.1}"
# espup first: IDF's export.sh must win PATH, or espup's newer GCC builds IDF 5.0 with -Werror failures
[ -f "$HOME/export-esp.sh" ] && . "$HOME/export-esp.sh"
. "$IDF_PATH_DIR/export.sh" >/dev/null
case "${1:-}" in esp32|esp32s3)   # bindgen (Rust crate) needs the Xtensa libc headers
  inc="$HOME/.espressif/tools/xtensa-$1-elf/esp-2022r1-11.2.0/xtensa-$1-elf/xtensa-$1-elf"
  export BINDGEN_EXTRA_CLANG_ARGS="-I$inc/include -I$inc/sys-include" ;;
esac
[ -n "${1:-}" ] && idf.py set-target "$1"
