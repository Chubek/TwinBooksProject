#ifndef DENSE_NETWORK_H
#define DENSE_NETWORK_H

#include "Config.h"
#include "Query.h"

#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <thread>
#include <vector>

namespace dense {

class TransportTCP;
class TransportUDP;

using QueryHandler = std::function<DNSResponse(const DNSQuery&)>;

struct NetworkStats {
    uint64_t queries_received;
    uint64_t responses_sent;
    uint64_t tcp_connections;
    uint64_t udp_queries;
    uint64_t errors;
    uint64_t truncated;
};

class Network {
public:
    explicit Network(const std::vector<ListenConfig>& listeners);
    ~Network();

    Network(const Network&) = delete;
    Network& operator=(const Network&) = delete;

    void set_handler(QueryHandler handler);
    void start();
    void stop();
    bool is_running() const;

    NetworkStats stats() const;

private:
    void accept_loop(const ListenConfig& config);

    QueryHandler handler_;
    std::vector<ListenConfig> listeners_;
    std::vector<std::unique_ptr<TransportTCP>> tcp_transports_;
    std::vector<std::unique_ptr<TransportUDP>> udp_transports_;
    std::vector<std::thread> threads_;
    std::atomic<bool> running_;
    mutable NetworkStats stats_;
};

} // namespace dense

#endif // DENSE_NETWORK_H
