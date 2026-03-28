#include "AST.h"
#include <sstream>

namespace dense {

ASTNodePtr make_node(NodeKind kind, SourceLocation loc, NodeData data) {
    auto node = std::make_shared<ASTNode>();
    node->kind = kind;
    node->location = loc;
    node->data = std::move(data);
    return node;
}

} // namespace dense
