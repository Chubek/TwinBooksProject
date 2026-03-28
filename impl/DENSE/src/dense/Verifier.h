#ifndef DENSE_VERIFIER_H
#define DENSE_VERIFIER_H

#include "Record.h"
#include "Zone.h"

#include <string>
#include <vector>

namespace dense {

enum class VerificationLevel {
    Strict,
    Standard,
    Permissive,
};

struct VerificationIssue {
    Severity severity;
    std::string message;
    std::string record_name;
    RecordType record_type;
};

class Verifier {
public:
    Verifier();
    explicit Verifier(VerificationLevel level);
    ~Verifier();

    bool verify_zone(const Zone& zone);
    bool verify_record(const Record& record, const Zone& zone);
    bool verify_zone_file(const std::string& content);

    const std::vector<VerificationIssue>& issues() const;
    bool has_errors() const;
    bool has_warnings() const;

    void set_level(VerificationLevel level);
    VerificationLevel level() const;

private:
    void verify_soa(const Zone& zone);
    void verify_ns_records(const Zone& zone);
    void verify_mx_targets(const Zone& zone);
    void verify_cname_rules(const Zone& zone);
    void verify_srv_targets(const Zone& zone);
    void verify_dnssec_chain(const Zone& zone);
    void verify_ttl_consistency(const Zone& zone);
    void verify_record_data(const Record& record);

    void emit(Severity severity, const std::string& message,
              const std::string& name, RecordType type);

    VerificationLevel level_;
    std::vector<VerificationIssue> issues_;
};

} // namespace dense

#endif // DENSE_VERIFIER_H
