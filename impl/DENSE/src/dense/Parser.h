#ifndef DENSE_PARSER_H
#define DENSE_PARSER_H

#include "AST.h"
#include "Lexer.h"

#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace dense {

std::string token_type_to_string(TokenType type);

struct ParseError {
    std::string message;
    std::string expected;
    std::string found;
    SourceLocation location;

    std::string format() const;
};

class Parser {
public:
    explicit Parser(Lexer& lexer);
    ~Parser();

    Program parse();

    bool has_errors() const;
    const std::vector<ParseError>& errors() const;

private:
    Token expect(TokenType type);
    Token expect_one_of(std::initializer_list<TokenType> types);
    bool check(TokenType type) const;
    bool match(TokenType type);
    Token advance();
    Token current() const;

    ASTNodePtr parse_declaration();
    ASTNodePtr parse_version_directive();
    ASTNodePtr parse_import();
    ASTNodePtr parse_include();
    ASTNodePtr parse_variable_decl();
    ASTNodePtr parse_macro_def();
    ASTNodePtr parse_zone_decl();
    ASTNodePtr parse_view_decl();
    ASTNodePtr parse_reverse_zone();
    ASTNodePtr parse_extern_block();
    ASTNodeList parse_declarations();
    ASTNodePtr parse_macro_body_stmt();

    ASTNodePtr parse_zone_body_item();
    ASTNodePtr parse_record_decl();
    ASTNodePtr parse_soa_block();
    ASTNodePtr parse_mx_block();
    ASTNodePtr parse_ns_block();
    ASTNodePtr parse_txt_list();
    ASTNodePtr parse_srv_block();
    ASTNodePtr parse_caa_block();
    ASTNodePtr parse_https_block();
    ASTNodePtr parse_svcb_block();
    ASTNodePtr parse_spf_block();
    ASTNodePtr parse_dkim_block();
    ASTNodePtr parse_dmarc_block();
    ASTNodePtr parse_dnskey_block();
    ASTNodePtr parse_ds_block();
    ASTNodePtr parse_ttl_directive();
    ASTNodePtr parse_class_directive();
    ASTNodePtr parse_contact_directive();
    ASTNodePtr parse_macro_use();

    ASTNodePtr parse_expression();
    ASTNodePtr parse_binary_expr();
    ASTNodePtr parse_primary();
    ASTNodePtr parse_literal();

    void report_error(const std::string& message);
    void synchronize();

    Lexer& lexer_;
    Token current_token_;
    std::vector<ParseError> errors_;
};

} // namespace dense

#endif // DENSE_PARSER_H
