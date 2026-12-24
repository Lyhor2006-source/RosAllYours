#pragma once

#include <cstddef>
#include <cstdint>

namespace RosPayload {

extern const std::uint8_t kPayloadIv[16];
extern const std::uint8_t kPayloadHmac[32];
extern const std::uint8_t kPayloadCiphertext[];
extern const std::size_t kPayloadCiphertextLength;

} // namespace RosPayload
