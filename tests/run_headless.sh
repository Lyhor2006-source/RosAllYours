#!/usr/bin/env bash
# Usage: IMGUI=/path/to/imgui-v1.90.9 tests/run_headless.sh
set -euo pipefail
: "${IMGUI:?set IMGUI to an imgui v1.90.9 checkout}"
cd "$(dirname "$0")/.."
${CXX:-g++} -std=c++20 -Wall -Wextra -g -fsanitize=address,undefined -Isrc -I"$IMGUI" \
  tests/headless_check.cpp src/ui/Theme.cpp src/ui/Widgets.cpp src/ui/MenuUi.cpp \
  "$IMGUI/imgui.cpp" "$IMGUI/imgui_draw.cpp" "$IMGUI/imgui_tables.cpp" "$IMGUI/imgui_widgets.cpp" \
  -o /tmp/headless_check
/tmp/headless_check
