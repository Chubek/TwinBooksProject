#ifndef DENSE_ZONE_MANAGER_H
#define DENSE_ZONE_MANAGER_H

#include "Zone.h"

#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace dense {

using ZoneChangeCallback = std::function<void(const std::string& zone_name)>;

class ZoneManager {
public:
    ZoneManager();
    ~ZoneManager();

    ZoneManager(const ZoneManager&) = delete;
    ZoneManager& operator=(const ZoneManager&) = delete;

    void add_zone(std::shared_ptr<Zone> zone);
    void remove_zone(const std::string& origin);
    std::shared_ptr<Zone> find_zone(const DomainName& name) const;
    std::shared_ptr<Zone> find_exact(const std::string& origin) const;
    bool has_zone(const std::string& origin) const;
    std::vector<std::string> zone_names() const;
    size_t zone_count() const;

    void add_view(const View& view);
    std::shared_ptr<Zone> find_zone_for_view(const DomainName& name,
                                              const std::string& client_addr) const;

    bool load_zone_file(const std::string& path);
    bool load_dense_file(const std::string& path);
    void reload_zone(const std::string& origin);
    void reload_all();

    void set_change_callback(ZoneChangeCallback callback);

private:
    std::shared_ptr<Zone> best_match(const DomainName& name,
                                      const std::vector<std::shared_ptr<Zone>>& zones) const;

    mutable std::mutex mutex_;
    std::unordered_map<std::string, std::shared_ptr<Zone>> zones_;
    std::vector<View> views_;
    ZoneChangeCallback change_callback_;
};

} // namespace dense

#endif // DENSE_ZONE_MANAGER_H
