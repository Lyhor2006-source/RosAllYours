# 0xposeidon.dylib (Poseidon iPad UI + ROS All-Yours Backend) — iOS arm64 Build
#
# Prerequisites:
#   1. Place Dear ImGui v1.90+ sources in ./third_party/imgui/:
#      imgui.cpp, imgui_draw.cpp, imgui_tables.cpp, imgui_widgets.cpp,
#      backends/imgui_impl_metal.mm, and headers (imgui.h, imgui_impl_metal.h, ...)
#   2. Build on macOS (Xcode iPhoneOS SDK) or Linux/WSL with Theos + iOS SDK.
#   3. Optional: copy Resources/Fonts/JetBrainsMono-*.ttf into Payload/client.app/
#      for crisp Poseidon typography (falls back to ImGui built-in font if omitted).

SDK       ?= $(shell xcrun --sdk iphoneos --show-sdk-path 2>/dev/null)
CXX       ?= $(shell xcrun --sdk iphoneos --find clang++ 2>/dev/null || echo clang++)
TARGET    := 0xposeidon.dylib
ARCH      := arm64
MIN_IOS   := 14.0

IMGUI_DIR := third_party/imgui
SRC_DIR   := src
BUILD_DIR := build

CXXFLAGS := -arch $(ARCH) \
            -isysroot $(SDK) \
            -miphoneos-version-min=$(MIN_IOS) \
            -std=c++17 -O2 -fobjc-arc -fPIC \
            -I$(SRC_DIR) -I$(IMGUI_DIR) -I$(IMGUI_DIR)/backends

LDFLAGS  := -arch $(ARCH) \
            -isysroot $(SDK) \
            -miphoneos-version-min=$(MIN_IOS) \
            -dynamiclib \
            -install_name @executable_path/Frameworks/$(TARGET) \
            -framework Foundation \
            -framework UIKit \
            -framework Metal \
            -framework MetalKit \
            -framework QuartzCore \
            -framework CoreGraphics \
            -lz

SRCS := $(SRC_DIR)/ui/Theme.cpp \
        $(SRC_DIR)/ui/Widgets.cpp \
        $(SRC_DIR)/ui/MenuUi.cpp \
        $(SRC_DIR)/ESPRenderer.mm \
        $(SRC_DIR)/PythonBridge.mm \
        $(SRC_DIR)/CheatConfig.cpp \
        $(SRC_DIR)/MetalOverlay.mm \
        $(IMGUI_DIR)/imgui.cpp \
        $(IMGUI_DIR)/imgui_draw.cpp \
        $(IMGUI_DIR)/imgui_tables.cpp \
        $(IMGUI_DIR)/imgui_widgets.cpp \
        $(IMGUI_DIR)/backends/imgui_impl_metal.mm

OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(filter %.cpp,$(SRCS))) \
        $(patsubst %.mm,$(BUILD_DIR)/%.o,$(filter %.mm,$(SRCS)))

all: $(TARGET)

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.mm
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -x objective-c++ -c $< -o $@

$(TARGET): $(OBJS)
	$(CXX) $(LDFLAGS) $(OBJS) -o $@
	@echo "Built $(TARGET) (Poseidon UI + embedded 0xposeidon_allyours.py)."

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all clean
