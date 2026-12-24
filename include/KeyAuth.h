#pragma once

#include <cstdint>
#include <vector>

namespace KeyAuth {

void Init();
bool IsAuthorized();
bool IsBusy();
bool IsTampered();
bool HasSavedKey();
bool GetPayloadKey(std::uint8_t outKey[32]);
bool TakePayloadBlob(std::vector<std::uint8_t>& outBlob);
void ClearPayloadBlob();
const char* GetStatusMessage();
const char* GetDeviceId();
const char* GetRemainingTimeText();
void Activate(const char* key);
void Logout();

} // namespace KeyAuth
