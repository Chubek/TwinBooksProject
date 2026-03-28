#ifndef DENSE_RESOLVER_H
#define DENSE_RESOLVER_H

#include "Cache.h"
#include "Query.h"
#include "Zone.h"

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace dense {

class ZoneManager;

using ResolverHook = std::function<bool(const DNSQuery&, DNSResponse&)>;

class Resolver {
public:
    Resolver(ZoneManager& zone_manager, Cache& cache);
    ~Resolver();

    DNSResponse resolve(const DNSQuery& query);

    void add_pre_hook(ResolverHook hook);
    void add_post_hook(ResolverHook hook);

    void set_recursion_enabled(bool enabled);
    bool recursion_enabled() const;

private:
    DNSResponse resolve_question(const Question& question);
    DNSResponse resolve_authoritative(const Question& question, const Zone& zone);
    DNSResponse resolve_recursive(const Question& question);

    std::vector<Record> follow_cname(const DomainName& name, RecordType original_type,
                                     const Zone& zone, int depth = 0);

    std::vector<Record> find_wildcard(const DomainName& name, RecordType type,
                                     const Zone& zone);

    void add_authority_section(DNSResponse& response, const Zone& zone);
    void add_additional_section(DNSResponse& response, const Zone& zone);

    bool apply_pre_hooks(const DNSQuery& query, DNSResponse& response);
    void apply_post_hooks(const DNSQuery& query, DNSResponse& response);

    ZoneManager& zone_manager_;
    Cache& cache_;
    bool recursion_enabled_;
    std::vector<ResolverHook> pre_hooks_;
    std::vector<ResolverHook> post_hooks_;

    static constexpr int MAX_CNAME_DEPTH = 16;
};

} // namespace dense

#endif // DENSE_RESOLVER_H
