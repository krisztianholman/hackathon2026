#include <array>
#include <cerrno>
#include <charconv>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <netinet/ip.h>
#include <netinet/udp.h>

constexpr std::uint16_t     kDefaultPort = 8080;
constexpr const char*       kDefaultOutput = "output.h264";
constexpr const char* const kIpAddress = "127.0.0.1";

constexpr std::size_t kIPv4HeaderSize = sizeof(struct iphdr);
constexpr std::size_t kUDPHeaderSize  = sizeof(struct udphdr);

constexpr std::size_t maxSize = UINT16_MAX - kIPv4HeaderSize - kUDPHeaderSize;

static_assert(kIPv4HeaderSize == 20);
static_assert(kUDPHeaderSize  == 8);
static_assert(maxSize == 65507);

static volatile std::sig_atomic_t stopping = 0;
static void stop(int) noexcept { stopping = 1; }

class FrameChunk
{
public:
    FrameChunk() = default;
    FrameChunk(const FrameChunk&) = delete;
    FrameChunk& operator=(const FrameChunk&) = delete;

    std::uint8_t* data() noexcept { return buffer.data(); }
    std::size_t size() const noexcept { return buffer.size(); }

private:
    std::array<std::uint8_t, maxSize> buffer{};
};

class Recorder
{
public:
    explicit Recorder(std::uint16_t listenPort = kDefaultPort) noexcept : port(listenPort)
    {
        init();
    }
    Recorder(const Recorder&) = delete;
    Recorder& operator=(const Recorder&) = delete;
    ~Recorder() { closeSocket(); }

    bool receive(FrameChunk& frameChunk, const char* path = "output.h264") noexcept
    {
        if (socket < 0) return false;

        std::FILE* output = std::fopen(path, "wbx");
        if (!output) {
            std::perror(path);
            return false;
        }

        std::fprintf(stderr, "Listening on %s:%u. Recording to %s. Ctrl+C to stop.\n",
                     kIpAddress, static_cast<unsigned>(port), path);
        unsigned long long total = 0;
        bool ok = true;
        while (!stopping) {
            const ssize_t n = ::recvfrom(socket, frameChunk.data(), frameChunk.size(),
                                         0, nullptr, nullptr);
            if (n < 0) {
                if (errno == EAGAIN) continue;
                std::perror("recvfrom");
                ok = false;
                break;
            }

            const auto bytes = static_cast<std::size_t>(n);
            if (std::fwrite(frameChunk.data(), 1, bytes, output) != bytes) {
                std::perror("write");
                ok = false;
                break;
            }
            total += bytes;
        }

        if (std::fclose(output) != 0) {
            std::perror("close output");
            return false;
        }
        if (ok) std::fprintf(stderr, "Saved %llu bytes to %s\n", total, path);
        return ok;
    }

private:

    const std::uint16_t port;
    int socket = -1;

    void closeSocket() noexcept
    {
        if (socket >= 0) {
            ::close(socket);
            socket = -1;
        }
    }

    void init() noexcept
    {
        sockaddr_in local{};
        local.sin_family = AF_INET;
        local.sin_port = htons(port);
        if (::inet_pton(AF_INET, kIpAddress, &local.sin_addr) != 1) {
            std::fprintf(stderr, "Invalid IPv4 address: %s\n", kIpAddress);
            return;
        }

        socket = ::socket(AF_INET, SOCK_DGRAM, 0);
        if (socket < 0) {
            std::perror("socket");
            return;
        }

        const int bufferBytes = 4 * 1024 * 1024;
        if (::setsockopt(socket, SOL_SOCKET, SO_RCVBUF, &bufferBytes, sizeof(bufferBytes)) < 0) {
            std::perror("Warning: SO_RCVBUF");
        }

        const timeval timeout{0, 250000};
        if (::setsockopt(socket, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
            std::perror("SO_RCVTIMEO");
            closeSocket();
            return;
        }

        if (::bind(socket, reinterpret_cast<sockaddr*>(&local), sizeof(local)) < 0) {
            std::perror("bind");
            closeSocket();
        }
    }
};


int main(int argc, char** argv) 
{
    if (argc > 3) {
        std::fprintf(stderr, "Usage: %s [filename [port]]\nDefaults: %s, UDP port %u\n",
                     argv[0], kDefaultOutput, static_cast<unsigned>(kDefaultPort));
        return 1;
    }

    const char* path = argc >= 2 ? argv[1] : kDefaultOutput;
    std::uint16_t port = kDefaultPort;
    if (argc == 3) {
        const char* end = argv[2] + std::strlen(argv[2]);
        const auto result = std::from_chars(argv[2], end, port);
        if (result.ec != std::errc{} || result.ptr != end || port == 0) {
            std::fprintf(stderr, "Invalid UDP port '%s'. Expected an integer from 1 to 65535.\n",
                         argv[2]);
            return 1;
        }
    }

    std::signal(SIGINT, stop);
    std::signal(SIGTERM, stop);

    Recorder recorder(port);
    FrameChunk frameChunk;
    return recorder.receive(frameChunk, path) ? 0 : 1;
}