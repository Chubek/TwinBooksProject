#ifndef DENSE_DNSSEC_H
#define DENSE_DNSSEC_H

#include "Record.h"
#include "Zone.h"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace dense {

enum class DNSSECAlgorithm : uint8_t {
    RSASHA1           = 5,
    RSASHA256         = 8,
    RSASHA512         = 10,
    ECDSAP256SHA256   = 13,
    ECDSAP384SHA384   = 14,
    ED25519           = 15,
    ED448             = 16,
};

enum class DigestType : uint8_t {
    SHA1   = 1,
    SHA256 = 2,
    SHA384 = 4,
};

DNSSECAlgorithm dnssec_algorithm_from_string(const std::string& name);
std::string dnssec_algorithm_to_string(DNSSECAlgorithm algo);

struct KeyPair {
    DNSSECAlgorithm algorithm;
    std::string public_key;
    std::string private_key;
    uint16_t key_tag;
    uint16_t flags;
    uint8_t protocol;
};

struct SignatureParams {
    uint32_t inception;
    uint32_t expiration;
    uint32_t original_ttl;
};

class DNSSECSigner {
public:
    explicit DNSSECSigner(const KeyPair& key);
    ~DNSSECSigner();

    Record sign_rrset(const std::vector<Record>& rrset, const DomainName& signer,
                      const SignatureParams& params) const;

    Record generate_ds(const DNSKEYData& dnskey, const DomainName& owner,
                       DigestType digest_type) const;

    std::vector<Record> generate_nsec_chain(const Zone& zone) const;
    std::vector<Record> generate_nsec3_chain(const Zone& zone,
                                             const std::string& salt,
                                             uint16_t iterations) const;

private:
    KeyPair key_;
};

class DNSSECValidator {
public:
    DNSSECValidator();
    ~DNSSECValidator();

    void add_trust_anchor(const DNSKEYData& key, const DomainName& owner);
    void load_trust_anchors(const std::string& path);

    bool validate_signature(const RRSIGData& sig, const std::vector<Record>& rrset,
                            const DNSKEYData& key) const;
    bool validate_ds(const DSData& ds, const DNSKEYData& dnskey,
                     const DomainName& owner) const;
    bool validate_chain(const Zone& zone) const;

    bool verify_denial_of_existence(const DomainName& name, RecordType type,
                                    const std::vector<Record>& nsec_records) const;

private:
    struct TrustAnchor {
        DomainName owner;
        DNSKEYData key;
    };
    std::vector<TrustAnchor> trust_anchors_;
};

uint16_t compute_key_tag(const DNSKEYData& key);

} // namespace dense

#endif // DENSE_DNSSEC_H
