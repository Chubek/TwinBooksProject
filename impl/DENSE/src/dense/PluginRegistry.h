#ifndef DENSE_PLUGIN_REGISTRY_H
#define DENSE_PLUGIN_REGISTRY_H

#include "Plugin.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace dense {

class PluginRegistry {
public:
    PluginRegistry();
    ~PluginRegistry();

    PluginRegistry(const PluginRegistry&) = delete;
    PluginRegistry& operator=(const PluginRegistry&) = delete;

    bool load_plugin(const std::string& path,
                     const std::unordered_map<std::string, std::string>& options = {});
    bool unload_plugin(const std::string& name);
    void unload_all();

    Plugin* find(const std::string& name) const;
    bool has(const std::string& name) const;
    std::vector<PluginInfo> list() const;

    bool invoke_pre_query(const DNSQuery& query, DNSResponse& response);
    void invoke_post_response(const DNSQuery& query, DNSResponse& response);
    void invoke_zone_update(const std::string& zone_name);
    void invoke_reload();

    void set_plugin_directory(const std::string& dir);
    std::string plugin_directory() const;
    std::vector<std::string> discover_plugins() const;

private:
    struct LoadedPlugin {
        std::unique_ptr<PluginHandle> handle;
        std::unordered_map<std::string, std::string> options;
    };

    std::unordered_map<std::string, LoadedPlugin> plugins_;
    std::string plugin_directory_;
};

} // namespace dense

#endif // DENSE_PLUGIN_REGISTRY_H
