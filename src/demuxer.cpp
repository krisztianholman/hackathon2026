#include "demuxer.h"

#include <fstream>

namespace hackathon2026
{

Demuxer::Demuxer() noexcept
    : fmt_ctx(nullptr)
    , bsf_ctx(nullptr)
    , avpacket(av_packet_alloc())
{
}

void Demuxer::demux_mp4_to_h264(const std::string& input_filename, std::vector<uint8_t>& h264_bitstream)
{
    if (avformat_open_input(&fmt_ctx, input_filename.c_str(), nullptr, nullptr) < 0)
    {
        throw std::runtime_error("Failed to open input file: " + input_filename);
    }

    // Ignore all streams except the first video stream and verify if it's H.264
    constexpr int video_idx = 0;
    if (fmt_ctx->streams[video_idx]->codecpar->codec_id != AV_CODEC_ID_H264) {
        throw std::runtime_error("Video stream is missing or not H.264");
    }

    // Initialize the MP4toAnnexB filter
    av_bsf_alloc(av_bsf_get_by_name("h264_mp4toannexb"), &bsf_ctx);
    avcodec_parameters_copy(bsf_ctx->par_in, fmt_ctx->streams[video_idx]->codecpar);
    if (av_bsf_init(bsf_ctx) < 0) {
        throw std::runtime_error("Failed to initialize h264_mp4toannexb filter");
    }

    // Read packets from the input file and filter them until EOF is reached
    bool eof = false;
    while (!eof) {

        if (av_read_frame(fmt_ctx, avpacket) < 0) {
            // Reached EOF (or read error): send nullptr to flush the filter
            av_bsf_send_packet(bsf_ctx, nullptr);
            eof = true;
        } else {
            av_bsf_send_packet(bsf_ctx, avpacket);
            av_packet_unref(avpacket);
        }

        while (av_bsf_receive_packet(bsf_ctx, avpacket) == 0) {
            h264_bitstream.insert(h264_bitstream.end(), avpacket->data, avpacket->data + avpacket->size);
            av_packet_unref(avpacket);
        }
    }
}

void Demuxer::write_h264_to_file(const std::vector<uint8_t>& h264_bitstream, const std::string& output_filename) const
{
    std::ofstream out(output_filename, std::ios::binary);
    for (const auto& byte : h264_bitstream) {
        out.write(reinterpret_cast<const char*>(&byte), sizeof(byte));
    }
}

Demuxer::~Demuxer()
{
    if (avpacket) {
        av_packet_free(&avpacket);
    }

    if (bsf_ctx) {
        av_bsf_free(&bsf_ctx);
    }

    if (fmt_ctx) {
        avformat_close_input(&fmt_ctx);
    }
}

} // namespace hackathon2026
