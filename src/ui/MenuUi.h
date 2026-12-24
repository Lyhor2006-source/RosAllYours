#pragma once
#include "ui/UiBridge.h"
#include "ui/UiModel.h"

namespace ui {

// Builds the whole menu for one frame. Call between ImGui::NewFrame() and ImGui::Render().
// Reads Frame().in, writes Frame().out.
void Draw(UiModel& model, LogBuffer& log);
void SyncConfig(const UiModel& model);

}  // namespace ui
