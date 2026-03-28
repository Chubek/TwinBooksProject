#ifndef DENSE_AST_H
#define DENSE_AST_H

#include "Record.h"

#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace dense {

struct SourceLocation {
    std::string filename;
    uint32_t line;
    uint32_t column;

    std::string to_string() const;
};

enum class NodeKind {
    Program,
    ZoneDecl,
    RecordDecl,
    SOABlock,
    MXBlock,
    NSBlock,
    TXTList,
    SRVBlock,
    CAABlock,
    HTTPSBlock,
    SVCBBlock,
    SPFBlock,
    DKIMBlock,
    DMARCBlock,
    DNSKEYBlock,
    DSBlock,
    ViewDecl,
    ReverseZone,
    MacroDef,
    MacroUse,
    VariableDecl,
    VariableRef,
    Import,
    Include,
    VersionDirective,
    TTLDirective,
    ClassDirective,
    ContactDirective,
    ExternBlock,
    Expression,
    BinaryExpr,
    Literal,
};

struct ASTNode;
using ASTNodePtr = std::shared_ptr<ASTNode>;
using ASTNodeList = std::vector<ASTNodePtr>;

struct VersionDirective {
    std::string version;
};

struct TTLDirective {
    TTL ttl;
};

struct ClassDirective {
    RecordClass rclass;
};

struct ContactDirective {
    std::string email;
};

struct VariableDecl {
    std::string name;
    ASTNodePtr value;
};

struct VariableRef {
    std::string name;
};

struct ImportDirective {
    std::string path;
};

struct IncludeDirective {
    std::string url;
};

struct MacroParam {
    std::string name;
};

struct MacroDef {
    std::string name;
    std::vector<MacroParam> params;
    ASTNodeList body;
};

struct MacroUse {
    std::string name;
    ASTNodeList arguments;
};

struct RecordDecl {
    std::string name;
    std::optional<TTL> ttl;
    RecordType rtype;
    ASTNodePtr data;
};

struct SOABlock {
    std::string nameserver;
    std::string email;
    std::string serial;
    std::optional<TTL> refresh;
    std::optional<TTL> retry;
    std::optional<TTL> expire;
    std::optional<TTL> minimum;
};

struct MXEntry {
    uint16_t priority;
    std::string exchange;
};

struct MXBlock {
    std::vector<MXEntry> entries;
};

struct NSBlock {
    std::vector<std::string> nameservers;
};

struct TXTList {
    std::vector<std::string> values;
};

struct SRVBlock {
    uint16_t priority;
    uint16_t weight;
    uint16_t port;
    std::string target;
};

struct CAAEntry {
    uint8_t flags;
    std::string tag;
    std::string value;
};

struct CAABlock {
    std::vector<CAAEntry> entries;
};

struct SVCBBlock {
    uint16_t priority;
    std::string target;
    ASTNodeList params;
};

struct HTTPSBlock : SVCBBlock {};

struct SPFBlock {
    std::vector<std::string> includes;
    std::vector<std::string> mechanisms;
    std::string all_qualifier;
};

struct DKIMBlock {
    std::string selector;
    std::string version;
    std::string key_type;
    std::string public_key;
};

struct DMARCBlock {
    std::string policy;
    std::optional<std::string> subdomain_policy;
    std::optional<uint8_t> pct;
    std::optional<std::string> rua;
};

struct ViewDecl {
    std::string name;
    std::vector<std::string> match_clients;
    ASTNodeList zones;
};

struct ReverseZoneDecl {
    std::string cidr;
    ASTNodeList records;
};

struct ExternBlock {
    std::vector<std::string> function_names;
};

struct ZoneDecl {
    std::string domain;
    std::optional<TTL> default_ttl;
    std::optional<RecordClass> default_class;
    std::optional<std::string> contact;
    ASTNodeList body;
};

struct Literal {
    std::variant<std::string, int64_t, double, bool> value;
};

struct BinaryExpr {
    std::string op;
    ASTNodePtr left;
    ASTNodePtr right;
};

using NodeData = std::variant<
    VersionDirective, TTLDirective, ClassDirective, ContactDirective,
    VariableDecl, VariableRef, ImportDirective, IncludeDirective,
    MacroDef, MacroUse, RecordDecl, SOABlock, MXBlock, NSBlock,
    TXTList, SRVBlock, CAABlock, SVCBBlock, HTTPSBlock,
    SPFBlock, DKIMBlock, DMARCBlock, ViewDecl, ReverseZoneDecl,
    ExternBlock, ZoneDecl, Literal, BinaryExpr>;

struct ASTNode {
    NodeKind kind;
    SourceLocation location;
    NodeData data;
    ASTNodeList children;

    template <typename T>
    const T& as() const { return std::get<T>(data); }

    template <typename T>
    T& as() { return std::get<T>(data); }

    template <typename T>
    bool is() const { return std::holds_alternative<T>(data); }
};

struct Program {
    ASTNodeList declarations;
    std::string source_file;
};

ASTNodePtr make_node(NodeKind kind, SourceLocation loc, NodeData data);

} // namespace dense

#endif // DENSE_AST_H
