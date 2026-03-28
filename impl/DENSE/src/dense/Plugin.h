#ifndef DENSE_PLUGIN_H
#define DENSE_PLUGIN_H

#include "Query.h"

#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>

namespace dense {

enum class PluginHookPoint {
    PreQuery,
    PostQuery,
    PreResponse,
    PostResponse,
    OnLoad,
    OnUnload,
    OnReload,
    OnZoneUpdate,
};

struct PluginInfo {
    std::string name;
    std::string version;
    std::string author;
    std::string description;
    uint32_t api_version;
};

class Plugin {
public:
    virtual ~Plugin() = default;

    virtual PluginInfo info() const = 0;
    virtual bool initialize(const std::unordered_map<std::string, std::string>& options) = 0;
    virtual void shutdown() = 0;

    virtual bool on_query(const DNSQuery& query, DNSResponse& response);
    virtual void on_response(const DNSQuery& query, DNSResponse& response);
    virtual void on_zone_update(const std::string& zone_name);
    virtual void on_reload();

    bool is_initialized() const;

protected:
    bool initialized_ = false;
};

class PluginHandle {
public:
    PluginHandle(const std::string& path);
    ~PluginHandle();

    PluginHandle(const PluginHandle&) = delete;
    PluginHandle& operator=(const PluginHandle&) = delete;

    bool load();
    void unload();
    bool is_loaded() const;

    Plugin* plugin() const;
    const std::string& path() const;

private:
    std::string path_;
    void* dl_handle_;
    std::unique_ptr<Plugin> plugin_;
};

} // namespace dense

#endif // DENSE_PLUGIN_H
