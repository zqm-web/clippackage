#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace clippackage {

// Encodes interleaved stereo samples as an Ogg Vorbis stream. Returns false
// when the encoder rejects the rate or `cancelled` reports true.
bool EncodeVorbis(const std::vector<float> &stereo, std::uint32_t rate, const std::function<bool()> &cancelled,
                  std::string &out);

} // namespace clippackage
