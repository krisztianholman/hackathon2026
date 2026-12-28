extern "C" {
#include <libavcodec/avcodec.h>
}

#include <iostream>

int main() {
    std::cout << "Hello server!" << std::endl;
    std::cout << "FFmpeg avcodec version: " << avcodec_version() << std::endl;
    return 0;
}