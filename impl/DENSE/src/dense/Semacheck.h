#ifndef DENSE_SEMACHECK_H
#define DENSE_SEMACHECK_H

#include "AST.h"
#include "Zone.h"

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace dense {

enum class Severity {
    Error,
    Warning,
    Info,
};

struct Diagnostic {
    Severity severity;
    std::string message;
    std::string hint;
    SourceLocation location;

    std::string format() const;
};

class Semacheck {
public:
    Semacheck();
    ~Semacheck();

    bool check(const Program& program);

    bool has_errors() const;
    bool has_warnings() const;
    const std::vector<Diagnostic>& diagnostics() const;

private:
    void check_node(const ASTNodePtr& node);
    void check_zone(const ZoneDecl& zone, const SourceLocation& loc);
    void check_record(const RecordDecl& record, const SourceLocation& loc);
    void check_soa(const SOABlock& soa, const SourceLocation& loc);
    void check_mx(const MXBlock& mx, const SourceLocation& loc);
    void check_srv(const SRVBlock& srv, const SourceLocation& loc);
    void check_caa(const CAABlock& caa, const SourceLocation& loc);
    void check_spf(const SPFBlock& spf, const SourceLocation& loc);
    void check_dkim(const DKIMBlock& dkim, const SourceLocation& loc);
    void check_dmarc(const DMARCBlock& dmarc, const SourceLocation& loc);
    void check_variable_decl(const VariableDecl& decl, const SourceLocation& loc);
    void check_variable_ref(const VariableRef& ref, const SourceLocation& loc);
    void check_macro_def(const MacroDef& def, const SourceLocation& loc);
    void check_macro_use(const MacroUse& use, const SourceLocation& loc);
    void check_import(const ImportDirective& import, const SourceLocation& loc);

    void validate_domain_name(const std::string& name, const SourceLocation& loc);
    void validate_ipv4(const std::string& addr, const SourceLocation& loc);
    void validate_ipv6(const std::string& addr, const SourceLocation& loc);
    void validate_ttl(const TTL& ttl, const SourceLocation& loc);
    void validate_priority(uint16_t priority, const SourceLocation& loc);

    void detect_cname_conflicts(const ZoneDecl& zone, const SourceLocation& loc);
    void detect_circular_cnames();

    void emit(Severity severity, const std::string& message,
              const SourceLocation& loc, const std::string& hint = "");

    std::vector<Diagnostic> diagnostics_;
    std::unordered_map<std::string, SourceLocation> variables_;
    std::unordered_map<std::string, const MacroDef*> macros_;
    std::unordered_set<std::string> defined_zones_;
    std::unordered_map<std::string, std::string> cname_targets_;
};

} // namespace dense

#endif // DENSE_SEMACHECK_H
