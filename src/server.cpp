#include <iostream>
#include <cstdint>
#include <vector>
#include "demuxer.h"

int main()
{
    std::vector<uint8_t> h264_bitstream;

    hackathon2026::Demuxer demuxer;
    try {
        demuxer.demux_mp4_to_h264("/mnt/workspace/hackathon2026/file_example_MP4_1280_10MG.mp4", h264_bitstream);
        demuxer.write_h264_to_file(h264_bitstream, "/mnt/workspace/hackathon2026/output.h264");
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
