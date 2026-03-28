#ifndef DENSE_ZONE_H
#define DENSE_ZONE_H

#include "Record.h"

#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace dense {

struct SOARecord {
    DomainName primary_ns;
    DomainName admin_mailbox;
    uint32_t serial;
    uint32_t refresh;
    uint32_t retry;
    uint32_t expire;
    uint32_t minimum;
};

class Zone {
public:
    Zone(const DomainName& origin);
    ~Zone();

    const DomainName& origin() const;
    const SOARecord& soa() const;
    void set_soa(const SOARecord& soa);

    TTL default_ttl() const;
    void set_default_ttl(TTL ttl);

    RecordClass default_class() const;
    void set_default_class(RecordClass cls);

    void add_record(const Record& record);
    void remove_record(const DomainName& name, RecordType type);
    std::vector<Record> find_records(const DomainName& name, RecordType type) const;
    std::vector<Record> all_records() const;

    bool has_record(const DomainName& name, RecordType type) const;
    size_t record_count() const;

    std::string to_zone_file() const;
    static std::unique_ptr<Zone> from_zone_file(const std::string& content, const std::string& origin);

    uint32_t next_serial() const;
    void increment_serial();

private:
    DomainName origin_;
    SOARecord soa_;
    TTL default_ttl_;
    RecordClass default_class_;
    std::vector<Record> records_;
    mutable std::mutex mutex_;
};

struct View {
    std::string name;
    std::vector<std::string> match_clients;
    std::vector<std::shared_ptr<Zone>> zones;
};

struct ReverseZone {
    std::string cidr;
    std::shared_ptr<Zone> zone;

    static std::string cidr_to_arpa(const std::string& cidr);
};

} // namespace dense

#endif // DENSE_ZONE_H
