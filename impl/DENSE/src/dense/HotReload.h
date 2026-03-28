#ifndef DENSE_HOT_RELOAD_H
#define DENSE_HOT_RELOAD_H

#include <atomic>
#include <cstdint>
#include <functional>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

namespace dense {

class Engine;

using ReloadCallback = std::function<void(const std::string& path, bool success)>;

struct WatchedFile {
    std::string path;
    uint64_t last_modified;
    uint64_t file_size;
};

class HotReload {
public:
    explicit HotReload(Engine& engine);
    ~HotReload();

    HotReload(const HotReload&) = delete;
    HotReload& operator=(const HotReload&) = delete;

    void watch(const std::string& path);
    void unwatch(const std::string& path);
    void watch_directory(const std::string& dir);

    void start();
    void stop();
    bool is_running() const;

    void set_callback(ReloadCallback callback);
    void set_poll_interval_ms(uint32_t interval);

    void trigger_reload(const std::string& path);
    void reload_all();

private:
    void poll_loop();
    bool check_file_changed(WatchedFile& file);
    void handle_change(const std::string& path);

    Engine& engine_;
    std::unordered_map<std::string, WatchedFile> watched_;
    ReloadCallback callback_;
    std::atomic<bool> running_;
    std::thread poll_thread_;
    uint32_t poll_interval_ms_;
};

} // namespace dense

#endif // DENSE_HOT_RELOAD_H
