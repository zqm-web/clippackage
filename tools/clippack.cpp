#include "clippackage/clippackage.h"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {

const char kUsage[] =
    "usage: clippack -o <out.clippackage> [--title <text>] [--wav-preview]\n"
    "                [--at <seconds>] <sound> ...\n"
    "  Each sound (WAV, FLAC or MP3) becomes one track named after its file.\n"
    "  --at places the next sound that many seconds into the package; sounds\n"
    "  without it start at 0.\n"
    "  --wav-preview stores the mix preview as WAVE instead of Ogg Vorbis.\n";

int Run(const std::vector<std::filesystem::path> &args) {
    std::filesystem::path destination;
    std::string title;
    std::vector<clippackage::Source> sources;
    clippackage::Options options;
    double start = 0;
    for (size_t i = 0; i < args.size(); ++i) {
        const std::string option = args[i].u8string();
        const bool hasValue = i + 1 < args.size();
        if (option == "-o" && hasValue) {
            destination = args[++i];
        } else if (option == "--title" && hasValue) {
            title = args[++i].u8string();
        } else if (option == "--wav-preview") {
            options.preview = clippackage::Preview::Wave;
        } else if (option == "--at" && hasValue) {
            char *end = nullptr;
            const std::string value = args[++i].u8string();
            start = std::strtod(value.c_str(), &end);
            if (value.empty() || *end || !(start >= 0)) {
                std::cerr << "clippack: --at needs a number of seconds, 0 or more\n";
                return 2;
            }
        } else if (option == "-o" || option == "--title" || option == "--at") {
            std::cerr << kUsage;
            return 2;
        } else {
            sources.push_back({args[i], args[i].stem().u8string(), start});
            start = 0;
        }
    }
    if (destination.empty() || sources.empty()) {
        std::cerr << kUsage;
        return 2;
    }
    if (title.empty())
        title = destination.stem().u8string();
    const auto outcome = clippackage::WriteFromFiles(destination, title, sources, options);
    if (!outcome) {
        std::cerr << "clippack: " << clippackage::Describe(outcome.result);
        if (!outcome.detail.empty())
            std::cerr << ": " << outcome.detail;
        std::cerr << "\n";
        return 1;
    }
    std::cout << "clippack: " << sources.size() << " sounds written\n";
    return 0;
}

} // namespace

#ifdef _WIN32
int wmain(int argc, wchar_t **argv) {
#else
int main(int argc, char **argv) {
#endif
    std::vector<std::filesystem::path> args;
    for (int i = 1; i < argc; ++i)
        args.emplace_back(argv[i]);
    return Run(args);
}
