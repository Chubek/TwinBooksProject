#ifndef DENSE_ENGINE_H
#define DENSE_ENGINE_H

#include "Cache.h"
#include "Config.h"
#include "Resolver.h"
#include "ZoneManager.h"

#include <atomic>
#include <memory>
#include <string>

namespace dense {

class PluginRegistry;
class ExtensionRegistry;
class Network;

enum class EngineState {
    Uninitialized,
    Initializing,
    Running,
    Stopping,
    Stopped,
    Error,
};

class Engine {
public:
    Engine();
    explicit Engine(const Config& config);
    ~Engine();

    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    void initialize();
    void start();
    void stop();
    void reload();

    EngineState state() const;
    const Config& config() const;

    ZoneManager& zone_manager();
    Resolver& resolver();
    Cache& cache();
    PluginRegistry& plugin_registry();
    ExtensionRegistry& extension_registry();

    bool compile_file(const std::string& input_path, const std::string& output_path);
    bool validate_file(const std::string& path);
    std::string format_file(const std::string& path);

private:
    void load_zones();
    void load_plugins();
    void load_extensions();
    void setup_networking();

    Config config_;
    std::atomic<EngineState> state_;
    std::unique_ptr<ZoneManager> zone_manager_;
    std::unique_ptr<Cache> cache_;
    std::unique_ptr<Resolver> resolver_;
    std::unique_ptr<PluginRegistry> plugin_registry_;
    std::unique_ptr<ExtensionRegistry> extension_registry_;
    std::unique_ptr<Network> network_;
};

} // namespace dense

#endif // DENSE_ENGINE_H
