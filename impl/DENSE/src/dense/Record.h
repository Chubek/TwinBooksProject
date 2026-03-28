#ifndef DENSE_RECORD_H
#define DENSE_RECORD_H

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace dense {

enum class RecordType : uint16_t {
    A       = 1,
    NS      = 2,
    CNAME   = 5,
    SOA     = 6,
    PTR     = 12,
    MX      = 15,
    TXT     = 16,
    AAAA    = 28,
    SRV     = 33,
    NAPTR   = 35,
    DS      = 43,
    SSHFP   = 44,
    RRSIG   = 46,
    NSEC    = 47,
    DNSKEY  = 48,
    NSEC3   = 50,
    TLSA    = 52,
    SVCB    = 64,
    HTTPS   = 65,
    CAA     = 257,
};

enum class RecordClass : uint16_t {
    IN = 1,
    CS = 2,
    CH = 3,
    HS = 4,
    ANY = 255,
};

RecordType record_type_from_string(const std::string& type_str);
std::string record_type_to_string(RecordType type);
RecordClass record_class_from_string(const std::string& class_str);
std::string record_class_to_string(RecordClass cls);

struct TTL {
    uint32_t seconds;

    static TTL from_string(const std::string& ttl_str);
    std::string to_string() const;
};

struct IPv4Address {
    uint8_t octets[4];

    static IPv4Address parse(const std::string& addr);
    std::string to_string() const;
    bool is_valid() const;
};

struct IPv6Address {
    uint8_t octets[16];

    static IPv6Address parse(const std::string& addr);
    std::string to_string() const;
    bool is_valid() const;
};

struct DomainName {
    std::vector<std::string> labels;
    bool fully_qualified;

    static DomainName parse(const std::string& name);
    std::string to_string() const;
    bool is_fqdn() const;
    DomainName make_fqdn(const DomainName& origin) const;
};

struct AData {
    IPv4Address address;
};

struct AAAAData {
    IPv6Address address;
};

struct CNAMEData {
    DomainName target;
};

struct MXData {
    uint16_t priority;
    DomainName exchange;
};

struct NSData {
    DomainName nameserver;
};

struct TXTData {
    std::vector<std::string> values;
};

struct SOAData {
    DomainName primary_ns;
    DomainName admin_mailbox;
    uint32_t serial;
    uint32_t refresh;
    uint32_t retry;
    uint32_t expire;
    uint32_t minimum;
};

struct SRVData {
    uint16_t priority;
    uint16_t weight;
    uint16_t port;
    DomainName target;
};

struct CAAData {
    uint8_t flags;
    std::string tag;
    std::string value;
};

struct PTRData {
    DomainName target;
};

struct DSData {
    uint16_t key_tag;
    uint8_t algorithm;
    uint8_t digest_type;
    std::string digest;
};

struct DNSKEYData {
    uint16_t flags;
    uint8_t protocol;
    uint8_t algorithm;
    std::string public_key;
};

struct RRSIGData {
    RecordType type_covered;
    uint8_t algorithm;
    uint8_t labels;
    uint32_t original_ttl;
    uint32_t sig_expiration;
    uint32_t sig_inception;
    uint16_t key_tag;
    DomainName signer;
    std::string signature;
};

struct NSECData {
    DomainName next_domain;
    std::vector<RecordType> type_bitmap;
};

struct NSEC3Data {
    uint8_t hash_algorithm;
    uint8_t flags;
    uint16_t iterations;
    std::string salt;
    std::string next_hashed_owner;
    std::vector<RecordType> type_bitmap;
};

struct TLSAData {
    uint8_t usage;
    uint8_t selector;
    uint8_t matching_type;
    std::string cert_data;
};

struct SSHFPData {
    uint8_t algorithm;
    uint8_t fingerprint_type;
    std::string fingerprint;
};

struct NAPTRData {
    uint16_t order;
    uint16_t preference;
    std::string flags;
    std::string services;
    std::string regexp;
    DomainName replacement;
};

struct SVCBData {
    uint16_t priority;
    DomainName target;
    std::vector<std::pair<uint16_t, std::string>> params;
};

struct HTTPSData : SVCBData {};

using RecordData = std::variant<
    AData, AAAAData, CNAMEData, MXData, NSData, TXTData, SOAData,
    SRVData, CAAData, PTRData, DSData, DNSKEYData, RRSIGData,
    NSECData, NSEC3Data, TLSAData, SSHFPData, NAPTRData,
    SVCBData, HTTPSData>;

struct Record {
    DomainName name;
    TTL ttl;
    RecordClass rclass;
    RecordType rtype;
    RecordData data;

    std::string to_zone_string() const;
};

} // namespace dense

#endif // DENSE_RECORD_H
