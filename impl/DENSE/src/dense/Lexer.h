#ifndef DENSE_LEXER_H
#define DENSE_LEXER_H

#include "AST.h"

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace dense {

enum class TokenType {
    // Literals
    Identifier,
    StringLiteral,
    IntegerLiteral,
    FloatLiteral,
    IPv4Literal,
    IPv6Literal,
    DomainLiteral,
    TTLLiteral,

    // Keywords
    KwZone,
    KwMacro,
    KwUse,
    KwLet,
    KwView,
    KwImport,
    KwInclude,
    KwVersion,
    KwExtern,
    KwSOA,
    KwSPF,
    KwDKIM,
    KwDMARC,
    KwDNSKEY,
    KwReverseZone,

    // Record types
    KwA,
    KwAAAA,
    KwCNAME,
    KwMX,
    KwNS,
    KwTXT,
    KwSRV,
    KwCAA,
    KwPTR,
    KwDS,
    KwRRSIG,
    KwNSEC,
    KwNSEC3,
    KwTLSA,
    KwSSHFP,
    KwNAPTR,
    KwHTTPS,
    KwSVCB,

    // Directives
    AtTTL,
    AtClass,
    AtContact,

    // Symbols
    LBrace,
    RBrace,
    LBracket,
    RBracket,
    LParen,
    RParen,
    Semicolon,
    Comma,
    Dot,
    At,
    Dollar,
    Plus,
    Minus,
    Star,
    Slash,
    Equals,

    // Special
    Newline,
    Comment,
    Eof,
    Error,
};

struct Token {
    TokenType type;
    std::string value;
    SourceLocation location;

    bool is(TokenType t) const;
    bool is_keyword() const;
    bool is_record_type() const;
    bool is_literal() const;
};

struct LexerError {
    std::string message;
    SourceLocation location;
};

class Lexer {
public:
    explicit Lexer(const std::string& source, const std::string& filename = "<stdin>");
    ~Lexer();

    Token next_token();
    Token peek_token();
    std::vector<Token> tokenize_all();

    bool has_errors() const;
    const std::vector<LexerError>& errors() const;

    SourceLocation current_location() const;

private:
    void advance();
    char current() const;
    char lookahead(size_t offset = 1) const;
    bool at_end() const;

    void skip_whitespace();
    void skip_line_comment();
    void skip_block_comment();

    Token scan_string();
    Token scan_number();
    Token scan_identifier_or_keyword();

    std::string source_;
    std::string filename_;
    size_t pos_;
    uint32_t line_;
    uint32_t column_;
    std::optional<Token> peeked_;
    std::vector<LexerError> errors_;
};

} // namespace dense

#endif // DENSE_LEXER_H
