#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <string>
#include <vector>

// Writes Nuendo clip packages (.clippackage) without Nuendo. This is an
// unofficial library; see README.md for what a written package contains and
// where it has been verified.
namespace clippackage {

// Most layers one package takes; each becomes a track of its own.
inline constexpr std::size_t MaxLayers = 64;

// One sound on a track of its own, played from its first frame.
struct Layer {
    // UTF-8 track and event name.
    std::string name;
    // Position on the package timeline in seconds, not negative.
    double start = 0;
    // Interleaved left/right samples at the package sample rate.
    std::vector<float> stereo;
};

// A sound file that becomes one layer.
struct Source {
    std::filesystem::path file;
    std::string name;
    double start = 0;
};

// Encoding of the mix preview stored in the package.
enum class Preview {
    // What Nuendo writes; its media browser auditions the package.
    OggVorbis,
    // Uncompressed. Nuendo imports the package but does not audition it.
    Wave,
};

struct Options {
    Preview preview = Preview::OggVorbis;
};

enum class Result {
    Ok,
    Cancelled,
    NoLayers,
    TooManyLayers,
    InvalidRate,
    // `detail` names the layer whose audio is empty or whose start is invalid.
    InvalidLayer,
    // `detail` names the layer with which the package exceeds a WAVE member.
    TooLong,
    // `detail` names the source file that could not be decoded.
    ReadFailed,
    // The mix preview could not be encoded.
    EncodeFailed,
    WriteFailed,
};

struct Outcome {
    Result result = Result::Ok;
    std::string detail;
    explicit operator bool() const { return result == Result::Ok; }
};

// English description of a result, for logs and command-line output.
const char *Describe(Result result);

// Writes a new package holding one track per layer and a mix of all layers as
// its preview. Sample rates from 8000 to 192000 Hz are accepted. The
// destination is replaced only after the whole package has been written.
Outcome Write(const std::filesystem::path &destination, const std::string &title, std::uint32_t rate,
              const std::vector<Layer> &layers, const Options &options = {},
              const std::function<bool()> &cancelled = {});

// Decodes WAV, FLAC or MP3 sources and writes them as one package. The package
// takes the highest sample rate among the sources; other sources are resampled
// and mono or multichannel audio is converted to stereo.
Outcome WriteFromFiles(const std::filesystem::path &destination, const std::string &title,
                       const std::vector<Source> &sources, const Options &options = {},
                       const std::function<bool()> &cancelled = {});

} // namespace clippackage
