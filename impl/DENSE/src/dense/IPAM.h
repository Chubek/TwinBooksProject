#ifndef DENSE_IPAM_H
#define DENSE_IPAM_H

#include "Record.h"

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace dense {

struct Subnet {
    IPv4Address network;
    uint8_t prefix_length;

    static Subnet parse(const std::string& cidr);
    std::string to_string() const;
    bool contains(const IPv4Address& addr) const;
    uint32_t host_count() const;
    IPv4Address broadcast() const;
    IPv4Address first_host() const;
    IPv4Address last_host() const;
};

struct Subnet6 {
    IPv6Address network;
    uint8_t prefix_length;

    static Subnet6 parse(const std::string& cidr);
    std::string to_string() const;
    bool contains(const IPv6Address& addr) const;
};

class IPAM {
public:
    IPAM();
    ~IPAM();

    void add_subnet(const Subnet& subnet, const std::string& label = "");
    void add_subnet6(const Subnet6& subnet, const std::string& label = "");

    bool is_allocated(const IPv4Address& addr) const;
    bool is_allocated(const IPv6Address& addr) const;

    std::optional<Subnet> find_subnet(const IPv4Address& addr) const;
    std::optional<Subnet6> find_subnet6(const IPv6Address& addr) const;

    std::string generate_reverse_zone_name(const Subnet& subnet) const;
    std::string generate_reverse_zone_name6(const Subnet6& subnet) const;

    std::vector<Record> generate_ptr_records(const Subnet& subnet,
                                             const std::string& domain_template) const;

    bool match_client(const std::string& client_addr,
                      const std::vector<std::string>& match_list) const;

private:
    struct SubnetEntry {
        Subnet subnet;
        std::string label;
    };

    struct SubnetEntry6 {
        Subnet6 subnet;
        std::string label;
    };

    std::vector<SubnetEntry> subnets_;
    std::vector<SubnetEntry6> subnets6_;
};

} // namespace dense

#endif // DENSE_IPAM_H
