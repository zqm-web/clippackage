#include "preview.h"

#include <vorbis/vorbisenc.h>

#include <algorithm>

namespace clippackage {
namespace {
constexpr float kQuality = 0.4f;
}

bool EncodeVorbis(const std::vector<float> &stereo, std::uint32_t rate, const std::function<bool()> &cancelled,
                  std::string &out) {
    vorbis_info info;
    vorbis_info_init(&info);
    if (vorbis_encode_init_vbr(&info, 2, static_cast<long>(rate), kQuality) != 0) {
        vorbis_info_clear(&info);
        return false;
    }
    vorbis_comment comment;
    vorbis_comment_init(&comment);
    vorbis_dsp_state dsp;
    vorbis_block block;
    ogg_stream_state stream;
    vorbis_analysis_init(&dsp, &info);
    vorbis_block_init(&dsp, &block);
    ogg_stream_init(&stream, 1);

    ogg_page page;
    const auto append = [&] {
        out.append(reinterpret_cast<const char *>(page.header), static_cast<size_t>(page.header_len));
        out.append(reinterpret_cast<const char *>(page.body), static_cast<size_t>(page.body_len));
    };
    ogg_packet headers[3];
    vorbis_analysis_headerout(&dsp, &comment, &headers[0], &headers[1], &headers[2]);
    for (auto &header : headers)
        ogg_stream_packetin(&stream, &header);
    while (ogg_stream_flush(&stream, &page))
        append();

    const size_t frames = stereo.size() / 2;
    constexpr size_t kChunk = 4096;
    bool ok = true;
    for (size_t done = 0;; done += kChunk) {
        if (cancelled && cancelled()) {
            ok = false;
            break;
        }
        const size_t count = done < frames ? std::min(kChunk, frames - done) : 0;
        if (count) {
            float **buffer = vorbis_analysis_buffer(&dsp, static_cast<int>(count));
            for (size_t i = 0; i < count; ++i) {
                buffer[0][i] = stereo[(done + i) * 2];
                buffer[1][i] = stereo[(done + i) * 2 + 1];
            }
        }
        // Submitting zero frames marks the end of the stream.
        vorbis_analysis_wrote(&dsp, static_cast<int>(count));
        while (vorbis_analysis_blockout(&dsp, &block) == 1) {
            vorbis_analysis(&block, nullptr);
            vorbis_bitrate_addblock(&block);
            ogg_packet packet;
            while (vorbis_bitrate_flushpacket(&dsp, &packet)) {
                ogg_stream_packetin(&stream, &packet);
                while (ogg_stream_pageout(&stream, &page))
                    append();
            }
        }
        if (!count)
            break;
    }
    while (ok && ogg_stream_flush(&stream, &page))
        append();

    ogg_stream_clear(&stream);
    vorbis_block_clear(&block);
    vorbis_dsp_clear(&dsp);
    vorbis_comment_clear(&comment);
    vorbis_info_clear(&info);
    return ok && !out.empty();
}

} // namespace clippackage
