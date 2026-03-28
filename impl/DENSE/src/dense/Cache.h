#ifndef DENSE_CACHE_H
#define DENSE_CACHE_H

#include "Record.h"

#include <chrono>
#include <cstddef>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace dense {

struct CacheEntry {
    std::vector<Record> records;
    std::chrono::steady_clock::time_point inserted_at;
    std::chrono::steady_clock::time_point expires_at;
    bool is_negative;

    bool is_expired() const;
    std::chrono::seconds remaining_ttl() const;
};

struct CacheKey {
    std::string name;
    RecordType type;
    RecordClass rclass;

    bool operator==(const CacheKey& other) const;
};

struct CacheKeyHash {
    size_t operator()(const CacheKey& key) const;
};

struct CacheStats {
    size_t total_entries;
    size_t hits;
    size_t misses;
    size_t evictions;
    size_t expired_purges;
};

class Cache {
public:
    explicit Cache(size_t max_entries = 10000);
    ~Cache();

    void insert(const DomainName& name, RecordType type, RecordClass rclass,
                const std::vector<Record>& records, uint32_t ttl);
    void insert_negative(const DomainName& name, RecordType type,
                         RecordClass rclass, uint32_t ttl);

    std::optional<CacheEntry> lookup(const DomainName& name, RecordType type,
                                     RecordClass rclass) const;

    void invalidate(const DomainName& name, RecordType type);
    void invalidate_zone(const DomainName& zone_origin);
    void flush();

    CacheStats stats() const;
    size_t size() const;

private:
    void evict_expired();
    void evict_lru();

    size_t max_entries_;
    mutable std::mutex mutex_;
    std::unordered_map<CacheKey, CacheEntry, CacheKeyHash> entries_;
    mutable CacheStats stats_;
};

} // namespace dense

#endif // DENSE_CACHE_H
