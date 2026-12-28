#include <iostream>

extern "C" {
#include <libavcodec/avcodec.h>
}

int main() {
    std::cout << "FFmpeg avcodec version: " << avcodec_version() << std::endl;
    return 0;
}