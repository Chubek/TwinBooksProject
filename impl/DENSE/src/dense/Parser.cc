#include "Parser.h"
#include <sstream>

namespace dense {

std::string ParseError::format() const {
    std::ostringstream oss;
    oss << location.to_string() << ": " << message;
    if (!expected.empty()) {
        oss << " (expected: " << expected << ")";
    }
    if (!found.empty()) {
        oss << ", got: " << found;
    }
    return oss.str();
}

Parser::Parser(Lexer& lexer) : lexer_(lexer), current_token_(lexer.next_token()), errors_() {
}

Parser::~Parser() = default;

bool Parser::has_errors() const {
    return !errors_.empty();
}

const std::vector<ParseError>& Parser::errors() const {
    return errors_;
}

Token Parser::expect(TokenType type) {
    Token tok = current_token_;
    if (current_token_.type == type) {
        advance();
        return tok;
    }
    errors_.push_back({
        "Expected token",
        token_type_to_string(type),
        token_type_to_string(current_token_.type),
        current_token_.location
    });
    return tok;
}

Token Parser::expect_one_of(std::initializer_list<TokenType> types) {
    Token tok = current_token_;
    for (auto t : types) {
        if (current_token_.type == t) {
            advance();
            return tok;
        }
    }
    std::ostringstream oss;
    oss << "(";
    bool first = true;
    for (auto t : types) {
        if (!first) oss << "|";
        oss << token_type_to_string(t);
        first = false;
    }
    oss << ")";
    errors_.push_back({
        "Expected one of " + oss.str(),
        token_type_to_string(current_token_.type),
        token_type_to_string(current_token_.type),
        current_token_.location
    });
    return tok;
}

bool Parser::check(TokenType type) const {
    return current_token_.type == type;
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

Token Parser::advance() {
    Token prev = current_token_;
    current_token_ = lexer_.next_token();
    return prev;
}

Token Parser::current() const {
    return current_token_;
}

std::string token_type_to_string(TokenType type) {
    switch (type) {
        case TokenType::Identifier: return "identifier";
        case TokenType::StringLiteral: return "string";
        case TokenType::IntegerLiteral: return "number";
        case TokenType::FloatLiteral: return "float";
        case TokenType::IPv4Literal: return "IPv4 address";
        case TokenType::IPv6Literal: return "IPv6 address";
        case TokenType::DomainLiteral: return "domain name";
        case TokenType::TTLLiteral: return "TTL value";
        case TokenType::KwZone: return "zone";
        case TokenType::KwMacro: return "macro";
        case TokenType::KwUse: return "use";
        case TokenType::KwLet: return "let";
        case TokenType::KwView: return "view";
        case TokenType::KwImport: return "import";
        case TokenType::KwInclude: return "include";
        case TokenType::KwVersion: return "version";
        case TokenType::KwExtern: return "extern";
        case TokenType::KwSOA: return "soa";
        case TokenType::KwSPF: return "spf";
        case TokenType::KwDKIM: return "dkim";
        case TokenType::KwDMARC: return "dmarc";
        case TokenType::KwDNSKEY: return "dnskey";
        case TokenType::KwReverseZone: return "reverse-zone";
        case TokenType::KwA: return "A";
        case TokenType::KwAAAA: return "AAAA";
        case TokenType::KwCNAME: return "CNAME";
        case TokenType::KwMX: return "MX";
        case TokenType::KwNS: return "NS";
        case TokenType::KwTXT: return "TXT";
        case TokenType::KwSRV: return "SRV";
        case TokenType::KwCAA: return "CAA";
        case TokenType::KwPTR: return "PTR";
        case TokenType::KwDS: return "DS";
        case TokenType::KwRRSIG: return "RRSIG";
        case TokenType::KwNSEC: return "NSEC";
        case TokenType::KwNSEC3: return "NSEC3";
        case TokenType::KwTLSA: return "TLSA";
        case TokenType::KwSSHFP: return "SSHFP";
        case TokenType::KwNAPTR: return "NAPTR";
        case TokenType::KwHTTPS: return "HTTPS";
        case TokenType::KwSVCB: return "SVCB";
        case TokenType::AtTTL: return "@ttl";
        case TokenType::AtClass: return "@class";
        case TokenType::AtContact: return "@contact";
        case TokenType::LBrace: return "{";
        case TokenType::RBrace: return "}";
        case TokenType::LBracket: return "[";
        case TokenType::RBracket: return "]";
        case TokenType::LParen: return "(";
        case TokenType::RParen: return ")";
        case TokenType::Semicolon: return ";";
        case TokenType::Comma: return ",";
        case TokenType::Dot: return ".";
        case TokenType::Dollar: return "$";
        case TokenType::Plus: return "+";
        case TokenType::Minus: return "-";
        case TokenType::Star: return "*";
        case TokenType::Slash: return "/";
        case TokenType::Equals: return "=";
        case TokenType::Newline: return "newline";
        case TokenType::Eof: return "EOF";
        case TokenType::Error: return "error";
        default: return "unknown";
    }
}

void Parser::report_error(const std::string& message) {
    errors_.push_back({
        message, "", "", current_token_.location
    });
}

void Parser::synchronize() {
    advance();
    while (current_token_.type != TokenType::Eof) {
        if (current_token_.type == TokenType::KwZone ||
            current_token_.type == TokenType::KwView ||
            current_token_.type == TokenType::KwMacro ||
            current_token_.type == TokenType::KwImport ||
            current_token_.type == TokenType::KwInclude ||
            current_token_.type == TokenType::KwLet ||
            current_token_.type == TokenType::KwVersion ||
            current_token_.type == TokenType::KwExtern) {
            return;
        }
        advance();
    }
}

Program Parser::parse() {
    Program program;
    program.declarations = parse_declarations();
    return program;
}

ASTNodeList Parser::parse_declarations() {
    ASTNodeList nodes;
    while (!check(TokenType::Eof)) {
        while (match(TokenType::Newline)) {
        }
        if (check(TokenType::Eof)) break;
        ASTNodePtr node = parse_declaration();
        if (node) {
            nodes.push_back(node);
        } else {
            synchronize();
        }
    }
    return nodes;
}

ASTNodePtr Parser::parse_declaration() {
    switch (current_token_.type) {
        case TokenType::KwVersion:
            return parse_version_directive();
        case TokenType::KwImport:
            return parse_import();
        case TokenType::KwInclude:
            return parse_include();
        case TokenType::KwLet:
            return parse_variable_decl();
        case TokenType::KwMacro:
            return parse_macro_def();
        case TokenType::KwZone:
            return parse_zone_decl();
        case TokenType::KwView:
            return parse_view_decl();
        case TokenType::KwReverseZone:
            return parse_reverse_zone();
        case TokenType::KwExtern:
            return parse_extern_block();
        default:
            if (check(TokenType::Identifier) || check(TokenType::At) ||
                check(TokenType::DomainLiteral) || check(TokenType::Dollar) ||
                current_token_.is_record_type() || check(TokenType::KwSOA) ||
                check(TokenType::KwSPF) || check(TokenType::KwDKIM) ||
                check(TokenType::KwDMARC) || check(TokenType::KwDNSKEY)) {
                return parse_zone_body_item();
            }
            report_error("Unexpected token in declaration");
            return nullptr;
    }
}

ASTNodePtr Parser::parse_version_directive() {
    expect(TokenType::KwVersion);
    Token ver = expect_one_of({TokenType::StringLiteral, TokenType::FloatLiteral, TokenType::Identifier, TokenType::IntegerLiteral});
    std::string version = ver.value;
    
    SourceLocation loc = ver.location;
    VersionDirective directive = {version};
    return make_node(NodeKind::VersionDirective, loc, directive);
}

ASTNodePtr Parser::parse_import() {
    expect(TokenType::KwImport);
    Token path = expect(TokenType::StringLiteral);
    
    SourceLocation loc = path.location;
    ImportDirective directive = {path.value};
    return make_node(NodeKind::Import, loc, directive);
}

ASTNodePtr Parser::parse_include() {
    expect(TokenType::KwInclude);
    Token url = expect(TokenType::StringLiteral);
    
    SourceLocation loc = url.location;
    IncludeDirective directive = {url.value};
    return make_node(NodeKind::Include, loc, directive);
}

ASTNodePtr Parser::parse_variable_decl() {
    expect(TokenType::KwLet);
    Token name = expect(TokenType::Identifier);
    expect(TokenType::Equals);
    ASTNodePtr value = parse_expression();
    
    SourceLocation loc = name.location;
    VariableDecl decl = {name.value, value};
    return make_node(NodeKind::VariableDecl, loc, decl);
}

ASTNodePtr Parser::parse_macro_def() {
    expect(TokenType::KwMacro);
    Token name = expect(TokenType::Identifier);
    expect(TokenType::LParen);
    
    std::vector<MacroParam> params;
    if (!check(TokenType::RParen)) {
        while (true) {
            Token param_name = expect(TokenType::Identifier);
            params.push_back({param_name.value});
            if (!match(TokenType::Comma)) break;
        }
    }
    expect(TokenType::RParen);
    
    SourceLocation loc = name.location;
    
    ASTNodeList body;
    if (match(TokenType::LBrace)) {
        while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
            ASTNodePtr stmt = parse_macro_body_stmt();
            if (stmt) body.push_back(stmt);
        }
        expect(TokenType::RBrace);
    }
    
    MacroDef def = {name.value, params, body};
    return make_node(NodeKind::MacroDef, loc, def);
}

ASTNodePtr Parser::parse_macro_body_stmt() {
    if (check(TokenType::Dollar) || check(TokenType::Identifier) ||
        check(TokenType::StringLiteral) || check(TokenType::IntegerLiteral)) {
        return parse_expression();
    }
    return nullptr;
}

ASTNodePtr Parser::parse_zone_decl() {
    expect(TokenType::KwZone);
    Token name = expect(TokenType::StringLiteral);
    expect(TokenType::LBrace);
    
    SourceLocation loc = name.location;
    ZoneDecl decl = {name.value, std::nullopt, std::nullopt, std::nullopt, {}};
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        while (match(TokenType::Newline)) {
        }
        if (check(TokenType::RBrace) || check(TokenType::Eof)) break;
        ASTNodePtr stmt = parse_zone_body_item();
        if (stmt) decl.body.push_back(stmt);
    }
    expect(TokenType::RBrace);
    
    return make_node(NodeKind::ZoneDecl, loc, decl);
}

ASTNodePtr Parser::parse_zone_body_item() {
    if (check(TokenType::AtTTL)) return parse_ttl_directive();
    if (check(TokenType::AtClass)) return parse_class_directive();
    if (check(TokenType::AtContact)) return parse_contact_directive();
    if (check(TokenType::Dollar)) return parse_macro_use();
    if (check(TokenType::KwSOA)) return parse_soa_block();
    if (check(TokenType::KwSPF)) return parse_spf_block();
    if (check(TokenType::KwDKIM)) return parse_dkim_block();
    if (check(TokenType::KwDMARC)) return parse_dmarc_block();
    if (check(TokenType::KwDNSKEY)) return parse_dnskey_block();
    if (check(TokenType::KwDS)) return parse_ds_block();
    
    return parse_record_decl();
}

ASTNodePtr Parser::parse_record_decl() {
    Token name_token;
    
    if (check(TokenType::Dollar)) {
        name_token = expect(TokenType::Identifier);
    } else if (check(TokenType::Identifier)) {
        name_token = expect(TokenType::Identifier);
    } else if (check(TokenType::At)) {
        name_token = expect(TokenType::At);
        name_token = expect(TokenType::Identifier);
    } else {
        report_error("Expected record name or directive");
        synchronize();
        return nullptr;
    }
    
    std::string name = name_token.value;
    
    RecordType rtype = RecordType::A;
    std::optional<Token> type_token;
    
    if (check(TokenType::KwA)) {
        type_token = expect(TokenType::KwA);
        rtype = RecordType::A;
    } else if (check(TokenType::KwAAAA)) {
        type_token = expect(TokenType::KwAAAA);
        rtype = RecordType::AAAA;
    } else if (check(TokenType::KwCNAME)) {
        type_token = expect(TokenType::KwCNAME);
        rtype = RecordType::CNAME;
    } else if (check(TokenType::KwMX)) {
        type_token = expect(TokenType::KwMX);
        rtype = RecordType::MX;
    } else if (check(TokenType::KwNS)) {
        type_token = expect(TokenType::KwNS);
        rtype = RecordType::NS;
    } else if (check(TokenType::KwTXT)) {
        type_token = expect(TokenType::KwTXT);
        rtype = RecordType::TXT;
    } else if (check(TokenType::KwSRV)) {
        type_token = expect(TokenType::KwSRV);
        rtype = RecordType::SRV;
    } else if (check(TokenType::KwCAA)) {
        type_token = expect(TokenType::KwCAA);
        rtype = RecordType::CAA;
    } else if (check(TokenType::KwPTR)) {
        type_token = expect(TokenType::KwPTR);
        rtype = RecordType::PTR;
    } else if (check(TokenType::KwDS)) {
        type_token = expect(TokenType::KwDS);
        rtype = RecordType::DS;
    } else if (check(TokenType::KwRRSIG)) {
        type_token = expect(TokenType::KwRRSIG);
        rtype = RecordType::RRSIG;
    } else if (check(TokenType::KwNSEC)) {
        type_token = expect(TokenType::KwNSEC);
        rtype = RecordType::NSEC;
    } else if (check(TokenType::KwNSEC3)) {
        type_token = expect(TokenType::KwNSEC3);
        rtype = RecordType::NSEC3;
    } else if (check(TokenType::KwTLSA)) {
        type_token = expect(TokenType::KwTLSA);
        rtype = RecordType::TLSA;
    } else if (check(TokenType::KwSSHFP)) {
        type_token = expect(TokenType::KwSSHFP);
        rtype = RecordType::SSHFP;
    } else if (check(TokenType::KwNAPTR)) {
        type_token = expect(TokenType::KwNAPTR);
        rtype = RecordType::NAPTR;
    } else if (check(TokenType::KwHTTPS)) {
        type_token = expect(TokenType::KwHTTPS);
        rtype = RecordType::HTTPS;
    } else if (check(TokenType::KwSVCB)) {
        type_token = expect(TokenType::KwSVCB);
        rtype = RecordType::SVCB;
    } else {
        report_error("Expected DNS record type");
        return nullptr;
    }
    
    ASTNodePtr data = nullptr;
    
    if (rtype == RecordType::MX || rtype == RecordType::NS || rtype == RecordType::CAA) {
        if (check(TokenType::LBrace)) {
            if (rtype == RecordType::MX) {
                data = parse_mx_block();
            } else if (rtype == RecordType::NS) {
                data = parse_ns_block();
            } else if (rtype == RecordType::CAA) {
                data = parse_caa_block();
            }
        }
    } else if (rtype == RecordType::TXT) {
        if (check(TokenType::LBracket)) {
            data = parse_txt_list();
        }
    } else if (rtype == RecordType::SRV) {
        data = parse_srv_block();
    } else if (rtype == RecordType::HTTPS || rtype == RecordType::SVCB) {
        data = parse_svcb_block();
    }
    
    if (!data && !check(TokenType::Newline) && !check(TokenType::RBrace) && !check(TokenType::Eof)) {
        data = parse_expression();
    }
    
    SourceLocation loc = name_token.location;
    RecordDecl decl = {name, std::nullopt, rtype, data};
    return make_node(NodeKind::RecordDecl, loc, decl);
}

ASTNodePtr Parser::parse_ttl_directive() {
    expect(TokenType::AtTTL);
    Token ttl_val = expect(TokenType::TTLLiteral);
    
    SourceLocation loc = ttl_val.location;
    TTLDirective directive = {TTL::from_string(ttl_val.value)};
    return make_node(NodeKind::TTLDirective, loc, directive);
}

ASTNodePtr Parser::parse_class_directive() {
    expect(TokenType::AtClass);
    Token cls = expect(TokenType::Identifier);
    
    SourceLocation loc = cls.location;
    ClassDirective directive = {RecordClass::IN};
    return make_node(NodeKind::ClassDirective, loc, directive);
}

ASTNodePtr Parser::parse_contact_directive() {
    expect(TokenType::AtContact);
    Token email = expect(TokenType::StringLiteral);
    
    SourceLocation loc = email.location;
    ContactDirective directive = {email.value};
    return make_node(NodeKind::ContactDirective, loc, directive);
}

ASTNodePtr Parser::parse_macro_use() {
    expect(TokenType::Dollar);
    Token name = expect(TokenType::Identifier);
    
    SourceLocation loc = name.location;
    ASTNodeList args;
    
    if (match(TokenType::LParen)) {
        while (!check(TokenType::RParen) && !check(TokenType::Eof)) {
            ASTNodePtr arg = parse_expression();
            if (arg) args.push_back(arg);
            if (!match(TokenType::Comma)) break;
        }
        expect(TokenType::RParen);
    }
    
    MacroUse use = {name.value, args};
    return make_node(NodeKind::MacroUse, loc, use);
}

ASTNodePtr Parser::parse_soa_block() {
    expect(TokenType::KwSOA);
    expect(TokenType::LBrace);
    
    SourceLocation loc = current_token_.location;
    SOABlock block;
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        if (match(TokenType::Newline)) continue;
        if (check(TokenType::Identifier)) {
            Token kw = current_token_;
            advance();
            
            if (kw.value == "nameserver") {
                block.nameserver = expect(TokenType::DomainLiteral).value;
            } else if (kw.value == "email") {
                block.email = expect(TokenType::StringLiteral).value;
            } else if (kw.value == "serial") {
                block.serial = expect(TokenType::IntegerLiteral).value;
            } else if (kw.value == "refresh") {
                std::string ttl_str = expect(TokenType::TTLLiteral).value;
                block.refresh = TTL::from_string(ttl_str);
            } else if (kw.value == "retry") {
                std::string ttl_str = expect(TokenType::TTLLiteral).value;
                block.retry = TTL::from_string(ttl_str);
            } else if (kw.value == "expire") {
                std::string ttl_str = expect(TokenType::TTLLiteral).value;
                block.expire = TTL::from_string(ttl_str);
            } else if (kw.value == "minimum") {
                std::string ttl_str = expect(TokenType::TTLLiteral).value;
                block.minimum = TTL::from_string(ttl_str);
            }
        } else {
            advance();
        }
    }
    
    expect(TokenType::RBrace);
    return make_node(NodeKind::SOABlock, loc, block);
}

ASTNodePtr Parser::parse_mx_block() {
    expect(TokenType::LBrace);
    SourceLocation loc = current_token_.location;
    MXBlock block;
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        if (match(TokenType::Newline)) continue;
        if (check(TokenType::IntegerLiteral)) {
            uint16_t priority = static_cast<uint16_t>(std::stoi(expect(TokenType::IntegerLiteral).value));
            Token exch = expect_one_of({TokenType::DomainLiteral, TokenType::Identifier});
            block.entries.push_back({priority, exch.value});
        } else {
            advance();
        }
    }
    
    expect(TokenType::RBrace);
    return make_node(NodeKind::MXBlock, loc, block);
}

ASTNodePtr Parser::parse_ns_block() {
    expect(TokenType::LBrace);
    SourceLocation loc = current_token_.location;
    NSBlock block;
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        if (match(TokenType::Newline)) continue;
        if (check(TokenType::DomainLiteral)) {
            block.nameservers.push_back(expect(TokenType::DomainLiteral).value);
        } else {
            advance();
        }
    }
    
    expect(TokenType::RBrace);
    return make_node(NodeKind::NSBlock, loc, block);
}

ASTNodePtr Parser::parse_txt_list() {
    expect(TokenType::LBracket);
    SourceLocation loc = current_token_.location;
    TXTList list;
    
    while (!check(TokenType::RBracket) && !check(TokenType::Eof)) {
        if (match(TokenType::Newline)) continue;
        if (check(TokenType::StringLiteral)) {
            list.values.push_back(expect(TokenType::StringLiteral).value);
        } else {
            match(TokenType::Comma);
        }
    }
    
    expect(TokenType::RBracket);
    return make_node(NodeKind::TXTList, loc, list);
}

ASTNodePtr Parser::parse_srv_block() {
    if (match(TokenType::LBrace)) {
        SourceLocation loc = current_token_.location;
        SRVBlock block;
        
        while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
            if (match(TokenType::Newline)) continue;
            if (check(TokenType::Identifier)) {
                Token kw = current_token_;
                advance();
                
                if (kw.value == "priority") {
                    block.priority = static_cast<uint16_t>(std::stoi(expect(TokenType::IntegerLiteral).value));
                } else if (kw.value == "weight") {
                    block.weight = static_cast<uint16_t>(std::stoi(expect(TokenType::IntegerLiteral).value));
                } else if (kw.value == "port") {
                    block.port = static_cast<uint16_t>(std::stoi(expect(TokenType::IntegerLiteral).value));
                } else if (kw.value == "target") {
                    block.target = expect(TokenType::DomainLiteral).value;
                }
            } else {
                advance();
            }
        }
        
        expect(TokenType::RBrace);
        return make_node(NodeKind::SRVBlock, loc, block);
    }
    
    SRVBlock block;
    block.priority = static_cast<uint16_t>(std::stoi(expect(TokenType::IntegerLiteral).value));
    block.weight = static_cast<uint16_t>(std::stoi(expect(TokenType::IntegerLiteral).value));
    block.port = static_cast<uint16_t>(std::stoi(expect(TokenType::IntegerLiteral).value));
    block.target = expect(TokenType::DomainLiteral).value;
    
    return make_node(NodeKind::SRVBlock, current_token_.location, block);
}

ASTNodePtr Parser::parse_caa_block() {
    expect(TokenType::LBrace);
    SourceLocation loc = current_token_.location;
    CAABlock block;
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        if (match(TokenType::Newline)) continue;
        if (check(TokenType::IntegerLiteral)) {
            CAAEntry entry;
            entry.flags = static_cast<uint8_t>(std::stoi(expect(TokenType::IntegerLiteral).value));
            std::string tag = expect(TokenType::Identifier).value;
            entry.tag = tag;
            entry.value = expect(TokenType::StringLiteral).value;
            block.entries.push_back(entry);
        } else {
            advance();
        }
    }
    
    expect(TokenType::RBrace);
    return make_node(NodeKind::CAABlock, loc, block);
}

ASTNodePtr Parser::parse_svcb_block() {
    if (match(TokenType::LBrace)) {
        SourceLocation loc = current_token_.location;
        SVCBBlock block;
        
        if (check(TokenType::IntegerLiteral)) {
            block.priority = static_cast<uint16_t>(std::stoi(expect(TokenType::IntegerLiteral).value));
            block.target = expect(TokenType::Identifier).value;
        }
        
        while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
            if (match(TokenType::Newline)) continue;
            if (check(TokenType::Identifier)) {
                std::string key = expect(TokenType::Identifier).value;
                if (match(TokenType::Equals)) {
                    if (check(TokenType::StringLiteral)) {
                        Token val = expect(TokenType::StringLiteral);
                        Literal param_lit = {key + "=" + val.value};
                        block.params.push_back(make_node(NodeKind::Literal, val.location, param_lit));
                    }
                }
            } else {
                advance();
            }
        }
        
        expect(TokenType::RBrace);
        return make_node(NodeKind::SVCBBlock, loc, block);
    }
    
    SVCBBlock block;
    block.priority = static_cast<uint16_t>(std::stoi(expect(TokenType::IntegerLiteral).value));
    block.target = expect(TokenType::Identifier).value;
    
    if (match(TokenType::LBrace)) {
        while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
            if (match(TokenType::Newline)) continue;
            if (check(TokenType::Identifier)) {
                std::string key = expect(TokenType::Identifier).value;
                match(TokenType::Equals);
            } else {
                advance();
            }
        }
        expect(TokenType::RBrace);
    }
    
    return make_node(NodeKind::SVCBBlock, current_token_.location, block);
}

ASTNodePtr Parser::parse_spf_block() {
    expect(TokenType::KwSPF);
    expect(TokenType::LBrace);
    
    SourceLocation loc = current_token_.location;
    SPFBlock block;
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        if (match(TokenType::Newline)) continue;
        if (check(TokenType::KwInclude)) {
            advance();
            block.includes.push_back(expect(TokenType::StringLiteral).value);
        } else if (check(TokenType::Identifier)) {
            block.mechanisms.push_back(expect(TokenType::Identifier).value);
        } else if (check(TokenType::StringLiteral)) {
            std::string val = expect(TokenType::StringLiteral).value;
            block.mechanisms.push_back(val);
        } else {
            advance();
        }
    }
    
    expect(TokenType::RBrace);
    return make_node(NodeKind::SPFBlock, loc, block);
}

ASTNodePtr Parser::parse_dkim_block() {
    expect(TokenType::KwDKIM);
    expect(TokenType::LBrace);
    
    SourceLocation loc = current_token_.location;
    DKIMBlock block;
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        if (match(TokenType::Newline)) continue;
        if (check(TokenType::Identifier)) {
            Token kw = current_token_;
            advance();
            
            if (kw.value == "selector") {
                block.selector = expect(TokenType::StringLiteral).value;
            } else if (kw.value == "version") {
                block.version = expect(TokenType::Identifier).value;
            } else if (kw.value == "keytype") {
                block.key_type = expect(TokenType::Identifier).value;
            } else if (kw.value == "publickey") {
                block.public_key = expect(TokenType::StringLiteral).value;
            }
        } else {
            advance();
        }
    }
    
    expect(TokenType::RBrace);
    return make_node(NodeKind::DKIMBlock, loc, block);
}

ASTNodePtr Parser::parse_dmarc_block() {
    expect(TokenType::KwDMARC);
    expect(TokenType::LBrace);
    
    SourceLocation loc = current_token_.location;
    DMARCBlock block;
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        if (match(TokenType::Newline)) continue;
        if (check(TokenType::Identifier)) {
            Token kw = current_token_;
            advance();
            
            if (kw.value == "policy") {
                block.policy = expect(TokenType::Identifier).value;
            } else if (kw.value == "subdomain") {
                block.subdomain_policy = expect(TokenType::Identifier).value;
            } else if (kw.value == "pct") {
                block.pct = std::stoi(expect(TokenType::IntegerLiteral).value);
            } else if (kw.value == "rua") {
                block.rua = expect(TokenType::StringLiteral).value;
            }
        } else {
            advance();
        }
    }
    
    expect(TokenType::RBrace);
    return make_node(NodeKind::DMARCBlock, loc, block);
}

ASTNodePtr Parser::parse_dnskey_block() {
    expect(TokenType::KwDNSKEY);
    expect(TokenType::LBrace);
    
    SourceLocation loc = current_token_.location;
    std::string content;
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        if (match(TokenType::Newline)) continue;
        if (check(TokenType::StringLiteral)) {
            content += expect(TokenType::StringLiteral).value;
        } else {
            advance();
        }
    }
    
    expect(TokenType::RBrace);
    Literal lit = {content};
    return make_node(NodeKind::DNSKEYBlock, loc, lit);
}

ASTNodePtr Parser::parse_ds_block() {
    expect(TokenType::KwDS);
    expect(TokenType::LBrace);
    
    SourceLocation loc = current_token_.location;
    std::string content;
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        if (match(TokenType::Newline)) continue;
        if (check(TokenType::StringLiteral)) {
            content += expect(TokenType::StringLiteral).value;
        } else {
            advance();
        }
    }
    
    expect(TokenType::RBrace);
    Literal lit = {content};
    return make_node(NodeKind::DSBlock, loc, lit);
}

ASTNodePtr Parser::parse_view_decl() {
    expect(TokenType::KwView);
    Token name = expect(TokenType::Identifier);
    expect(TokenType::LBrace);
    
    SourceLocation loc = name.location;
    ViewDecl view;
    view.name = name.value;
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        if (check(TokenType::Identifier)) {
            if (current_token_.value == "match-clients") {
                advance();
                expect(TokenType::LBrace);
                while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
                    view.match_clients.push_back(expect(TokenType::Identifier).value);
                    match(TokenType::Semicolon);
                }
                expect(TokenType::RBrace);
            }
        }
    }
    
    expect(TokenType::RBrace);
    return make_node(NodeKind::ViewDecl, loc, view);
}

ASTNodePtr Parser::parse_reverse_zone() {
    expect(TokenType::KwReverseZone);
    Token cidr = expect(TokenType::StringLiteral);
    expect(TokenType::LBrace);
    
    SourceLocation loc = cidr.location;
    ReverseZoneDecl decl = {cidr.value, {}};
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        ASTNodePtr stmt = parse_zone_body_item();
        if (stmt) decl.records.push_back(stmt);
    }
    
    expect(TokenType::RBrace);
    return make_node(NodeKind::ReverseZone, loc, decl);
}

ASTNodePtr Parser::parse_extern_block() {
    expect(TokenType::KwExtern);
    expect(TokenType::LBrace);
    
    SourceLocation loc = current_token_.location;
    ExternBlock block;
    
    while (!check(TokenType::RBrace) && !check(TokenType::Eof)) {
        if (check(TokenType::Identifier)) {
            block.function_names.push_back(expect(TokenType::Identifier).value);
        }
    }
    
    expect(TokenType::RBrace);
    return make_node(NodeKind::ExternBlock, loc, block);
}

ASTNodePtr Parser::parse_expression() {
    return parse_primary();
}

ASTNodePtr Parser::parse_primary() {
    if (check(TokenType::IntegerLiteral)) {
        Token tok = expect(TokenType::IntegerLiteral);
        Literal lit = {static_cast<int64_t>(std::stoll(tok.value))};
        return make_node(NodeKind::Literal, tok.location, lit);
    }
    
    if (check(TokenType::StringLiteral)) {
        Token tok = expect(TokenType::StringLiteral);
        Literal lit = {tok.value};
        return make_node(NodeKind::Literal, tok.location, lit);
    }
    
    if (check(TokenType::IPv4Literal)) {
        Token tok = expect(TokenType::IPv4Literal);
        Literal lit = {tok.value};
        return make_node(NodeKind::Literal, tok.location, lit);
    }
    
    if (check(TokenType::IPv6Literal)) {
        Token tok = expect(TokenType::IPv6Literal);
        Literal lit = {tok.value};
        return make_node(NodeKind::Literal, tok.location, lit);
    }
    
    if (check(TokenType::DomainLiteral)) {
        Token tok = expect(TokenType::DomainLiteral);
        Literal lit = {tok.value};
        return make_node(NodeKind::Literal, tok.location, lit);
    }
    
    if (check(TokenType::Identifier)) {
        Token tok = expect(TokenType::Identifier);
        Literal lit = {tok.value};
        return make_node(NodeKind::Literal, tok.location, lit);
    }
    
    if (check(TokenType::LParen)) {
        advance();
        ASTNodePtr expr = parse_expression();
        expect(TokenType::RParen);
        return expr;
    }
    
    report_error("Expected expression");
    return nullptr;
}

} // namespace dense
