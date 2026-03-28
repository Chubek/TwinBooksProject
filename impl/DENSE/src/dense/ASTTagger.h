#ifndef DENSE_AST_TAGGER_H
#define DENSE_AST_TAGGER_H

#include "AST.h"

#include <string>
#include <unordered_map>
#include <vector>

namespace dense {

class ASTTagger {
public:
    ASTTagger();
    ~ASTTagger();

    void tag(Program& program);

    void expand_macros(Program& program);
    void resolve_variables(Program& program);
    void resolve_ttl_inheritance(Program& program);
    void resolve_domain_names(Program& program, const std::string& origin);

private:
    void tag_node(ASTNodePtr& node);
    void expand_macro_use(ASTNodePtr& node);
    void substitute_variables(ASTNodePtr& node);
    void propagate_ttl(ASTNodePtr& node, const TTL& inherited_ttl);
    void qualify_names(ASTNodePtr& node, const DomainName& origin);

    ASTNodeList expand_macro(const MacroUse& use, const MacroDef& def);

    std::unordered_map<std::string, ASTNodePtr> variable_bindings_;
    std::unordered_map<std::string, MacroDef> macro_definitions_;
    uint32_t macro_expansion_depth_;
    static constexpr uint32_t MAX_MACRO_DEPTH = 64;
};

} // namespace dense

#endif // DENSE_AST_TAGGER_H
