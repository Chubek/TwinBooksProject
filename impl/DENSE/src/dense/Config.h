#ifndef DENSE_CONFIG_H
#define DENSE_CONFIG_H

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace dense {

struct ListenConfig {
    std::string address;
    uint16_t port;
    bool enable_tcp;
    bool enable_udp;
};

struct CacheConfig {
    bool enabled;
    size_t max_entries;
    uint32_t default_ttl;
    uint32_t negative_ttl;
};

struct DNSSECConfig {
    bool enabled;
    bool validate;
    std::string trust_anchor_file;
};

struct LogConfig {
    std::string level;
    std::string output;
    std::string format;
    bool log_queries;
};

struct PluginPath {
    std::string path;
    std::unordered_map<std::string, std::string> options;
};

class Config {
public:
    Config();
    ~Config();

    static Config load_from_file(const std::string& path);
    static Config load_default();

    const std::vector<ListenConfig>& listeners() const;
    const CacheConfig& cache() const;
    const DNSSECConfig& dnssec() const;
    const LogConfig& logging() const;
    const std::vector<PluginPath>& plugins() const;
    const std::vector<std::string>& zone_files() const;

    std::string plugin_directory() const;
    std::string extension_directory() const;
    std::string data_directory() const;

    std::optional<std::string> get(const std::string& key) const;
    void set(const std::string& key, const std::string& value);

private:
    std::vector<ListenConfig> listeners_;
    CacheConfig cache_;
    DNSSECConfig dnssec_;
    LogConfig log_;
    std::vector<PluginPath> plugins_;
    std::vector<std::string> zone_files_;
    std::string plugin_dir_;
    std::string extension_dir_;
    std::string data_dir_;
    std::unordered_map<std::string, std::string> extra_;
};

} // namespace dense

#endif // DENSE_CONFIG_H
