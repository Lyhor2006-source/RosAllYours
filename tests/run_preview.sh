#!/usr/bin/env bash
# Usage: IMGUI=/path/to/imgui-v1.90.9 tests/run_preview.sh
# Writes preview/*.ppm (software render of ui::Draw(), not a device capture).
set -euo pipefail
: "${IMGUI:?set IMGUI to an imgui v1.90.9 checkout}"
cd "$(dirname "$0")/.."
mkdir -p preview
${CXX:-g++} -std=c++20 -O2 -Isrc -I"$IMGUI" \
  tests/render_preview.cpp src/ui/Theme.cpp src/ui/Widgets.cpp src/ui/MenuUi.cpp \
  "$IMGUI/imgui.cpp" "$IMGUI/imgui_draw.cpp" "$IMGUI/imgui_tables.cpp" "$IMGUI/imgui_widgets.cpp" \
  -o /tmp/render_preview
/tmp/render_preview Resources/Fonts/JetBrainsMono-Regular.ttf Resources/Fonts/JetBrainsMono-Bold.ttf preview
echo "wrote preview/*.ppm"
