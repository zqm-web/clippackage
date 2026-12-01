#include "clippackage/clippackage.h"

#define MA_NO_DEVICE_IO
#define MA_NO_ENGINE
#define MA_NO_NODE_GRAPH
#define MA_NO_RESOURCE_MANAGER
#define MA_NO_GENERATION
#define MA_NO_ENCODING
#include "../thirdparty/miniaudio.h"

#include <algorithm>

namespace clippackage {
namespace {

namespace fs = std::filesystem;

constexpr uint32_t kMinRate = 8000, kMaxRate = 192000;

// Opens a source as stereo float. A `rate` of 0 keeps the native rate.
bool Open(const fs::path &file, uint32_t rate, ma_decoder &decoder) {
    const auto config = ma_decoder_config_init(ma_format_f32, 2, rate);
#ifdef _WIN32
    return ma_decoder_init_file_w(file.c_str(), &config, &decoder) == MA_SUCCESS;
#else
    return ma_decoder_init_file(file.c_str(), &config, &decoder) == MA_SUCCESS;
#endif
}

uint32_t NativeRate(const fs::path &file) {
    ma_decoder decoder{};
    if (!Open(file, 0, decoder))
        return 0;
    const uint32_t rate = decoder.outputSampleRate;
    ma_decoder_uninit(&decoder);
    return rate;
}

std::vector<float> Decode(const fs::path &file, uint32_t rate, const std::function<bool()> &cancelled) {
    std::vector<float> stereo;
    ma_decoder decoder{};
    if (!Open(file, rate, decoder))
        return stereo;
    constexpr size_t kChunk = 16384;
    std::vector<float> chunk(kChunk * 2);
    for (;;) {
        ma_uint64 got = 0;
        ma_decoder_read_pcm_frames(&decoder, chunk.data(), kChunk, &got);
        if (!got || (cancelled && cancelled()))
            break;
        stereo.insert(stereo.end(), chunk.begin(), chunk.begin() + static_cast<size_t>(got) * 2);
    }
    ma_decoder_uninit(&decoder);
    return stereo;
}

} // namespace

Outcome WriteFromFiles(const fs::path &destination, const std::string &title, const std::vector<Source> &sources,
                       const Options &options, const std::function<bool()> &cancelled) {
    if (sources.empty())
        return {Result::NoLayers, {}};
    if (sources.size() > MaxLayers)
        return {Result::TooManyLayers, {}};
    uint32_t rate = 0;
    for (const auto &source : sources) {
        const uint32_t native = NativeRate(source.file);
        if (!native)
            return {Result::ReadFailed, source.name};
        rate = std::max(rate, native);
    }
    rate = std::clamp(rate, kMinRate, kMaxRate);
    std::vector<Layer> layers;
    for (const auto &source : sources) {
        auto stereo = Decode(source.file, rate, cancelled);
        if (cancelled && cancelled())
            return {Result::Cancelled, {}};
        if (stereo.empty())
            return {Result::ReadFailed, source.name};
        layers.push_back({source.name, source.start, std::move(stereo)});
    }
    return Write(destination, title, rate, layers, options, cancelled);
}

} // namespace clippackage
