extern "C" {
#include <libavcodec/avcodec.h>
}

#include <iostream>
#include <stdlib.h>
#include <string>

#include <netinet/in.h>
#include <sys/socket.h>

#include <vector> // Krisz sends H264 data in vectors



void udp_send(std::vector<std::string> payload) {

    std::cout << "Sending a test frame to loopback" << std::endl;

    // creating socket
    int senderSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    // specifying the address with an ipv4 socket
    sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_LOOPBACK; // setting to loopback for debug, TODO how to change to fix IP?


    // iterating over vector elements and calling sendto with the prepared socket
    for (const auto& msg : payload){ 

        std::cout << msg << "\n";

        // sendto needs a pointer to the buffer containing the message to transmit
        const char* message = msg.c_str();


        sendto(senderSocket, message, strlen(message), 0, serverAddress.sin_addr, sizeof(serverAddress.sin_addr));

    }


}



int main(int argc, char *argv[]) {
    std::cout << "Hello server!" << std::endl;
    std::cout << "FFmpeg avcodec version: " << avcodec_version() << std::endl;

    std::vector<std::string> test_message = {"Hello", "world", "1", "2", "3"};

    udp_send(test_message);

    return 0;
}