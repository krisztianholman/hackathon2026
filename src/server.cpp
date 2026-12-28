#include <iostream>
#include <string>
#include <cstdint>
#include <vector>

#include <stdlib.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include "demuxer.h"

void udp_send(std::vector<uint8_t> payload) {

    // creating socket
    int senderSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    // specifying the address with an ipv4 socket
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // setting to loopback for debug, TODO how to change to fix IP?

    // iterating over vector elements and calling sendto with the prepared socket
    for (const auto& byte : payload){ 
        // sendto needs a pointer to the buffer containing the message to transmit
        sendto(senderSocket, reinterpret_cast<const uint8_t*>(&byte), sizeof(byte), 0, reinterpret_cast<sockaddr*>(&serverAddress), sizeof(serverAddress));
    }
}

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

    udp_send(h264_bitstream);

    return 0;
}
