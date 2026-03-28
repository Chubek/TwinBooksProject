#ifndef DENSE_TRANSPORT_UDP_H
#define DENSE_TRANSPORT_UDP_H

#include "Network.h"

#include <atomic>
#include <cstdint>
#include <functional>
#include <string>
#include <thread>

namespace dense {

class TransportUDP {
public:
    TransportUDP(const std::string& address, uint16_t port);
    ~TransportUDP();

    TransportUDP(const TransportUDP&) = delete;
    TransportUDP& operator=(const TransportUDP&) = delete;

    void set_handler(QueryHandler handler);
    void start();
    void stop();
    bool is_running() const;

    uint16_t port() const;
    const std::string& address() const;

    void set_edns_buffer_size(uint16_t size);
    uint16_t edns_buffer_size() const;

private:
    void receive_loop();
    void handle_datagram(const std::vector<uint8_t>& data,
                         const std::string& client_addr,
                         uint16_t client_port);

    std::string address_;
    uint16_t port_;
    int socket_fd_;
    QueryHandler handler_;
    std::atomic<bool> running_;
    std::thread receive_thread_;
    uint16_t edns_buffer_size_;

    static constexpr size_t DEFAULT_BUFFER_SIZE = 4096;
};

} // namespace dense

#endif // DENSE_TRANSPORT_UDP_H
