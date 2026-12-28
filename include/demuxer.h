#include <string>
#include <vector>
#include <cstdint>

extern "C" {
#include <libavcodec/bsf.h>
#include <libavformat/avformat.h>
}

namespace hackathon2026
{

class Demuxer
{
public:
    explicit Demuxer() noexcept;
    void demux_mp4_to_h264(const std::string& input_filename, std::vector<uint8_t>& h264_bitstream);
    void write_h264_to_file(const std::vector<uint8_t>& h264_bitstream, const std::string& output_filename) const;
    ~Demuxer();

private:
    // TODO pimpl?
    AVFormatContext* fmt_ctx;
    AVBSFContext* bsf_ctx;
    AVPacket* avpacket;
};

} // namespace hackathon2026