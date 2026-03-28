#ifndef DENSE_TRANSPORT_TCP_H
#define DENSE_TRANSPORT_TCP_H

#include "Network.h"

#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <vector>

namespace dense {

class TransportTCP {
public:
    TransportTCP(const std::string& address, uint16_t port);
    ~TransportTCP();

    TransportTCP(const TransportTCP&) = delete;
    TransportTCP& operator=(const TransportTCP&) = delete;

    void set_handler(QueryHandler handler);
    void start();
    void stop();
    bool is_running() const;

    uint16_t port() const;
    const std::string& address() const;

private:
    void listen_loop();
    void handle_connection(int client_fd, const std::string& client_addr,
                           uint16_t client_port);

    std::vector<uint8_t> read_message(int fd);
    void write_message(int fd, const std::vector<uint8_t>& data);

    std::string address_;
    uint16_t port_;
    int socket_fd_;
    QueryHandler handler_;
    std::atomic<bool> running_;
    std::thread listen_thread_;
    std::vector<std::thread> connection_threads_;

    static constexpr size_t MAX_TCP_MESSAGE_SIZE = 65535;
    static constexpr int LISTEN_BACKLOG = 128;
    static constexpr int TCP_TIMEOUT_SECONDS = 10;
};

} // namespace dense

#endif // DENSE_TRANSPORT_TCP_H
