#ifndef DENSE_IPC_H
#define DENSE_IPC_H

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

namespace dense {

enum class IPCMessageType : uint8_t {
    Request,
    Response,
    Notification,
    Error,
};

using IPCValue = std::variant<
    std::string, int64_t, double, bool, std::nullptr_t,
    std::vector<std::string>,
    std::unordered_map<std::string, std::string>>;

struct IPCMessage {
    IPCMessageType type;
    std::string method;
    uint32_t id;
    std::unordered_map<std::string, IPCValue> params;

    std::vector<uint8_t> serialize() const;
    static IPCMessage deserialize(const std::vector<uint8_t>& data);
};

using IPCHandler = std::function<IPCMessage(const IPCMessage&)>;

class IPCServer {
public:
    explicit IPCServer(const std::string& socket_path);
    ~IPCServer();

    IPCServer(const IPCServer&) = delete;
    IPCServer& operator=(const IPCServer&) = delete;

    void register_handler(const std::string& method, IPCHandler handler);
    void start();
    void stop();
    bool is_running() const;

private:
    void accept_loop();
    void handle_client(int client_fd);

    std::string socket_path_;
    int socket_fd_;
    bool running_;
    std::unordered_map<std::string, IPCHandler> handlers_;
};

class IPCClient {
public:
    explicit IPCClient(const std::string& socket_path);
    ~IPCClient();

    bool connect();
    void disconnect();
    bool is_connected() const;

    IPCMessage send(const IPCMessage& message);
    void send_notification(const std::string& method,
                           std::unordered_map<std::string, IPCValue> params);

private:
    std::string socket_path_;
    int socket_fd_;
    bool connected_;
    uint32_t next_id_;
};

} // namespace dense

#endif // DENSE_IPC_H
