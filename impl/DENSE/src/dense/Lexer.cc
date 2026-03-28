#include "Lexer.h"
#include <cctype>
#include <cmath>
#include <sstream>
#include <algorithm>

namespace dense {

bool Token::is(TokenType t) const {
    return type == t;
}

bool Token::is_keyword() const {
    return (type == TokenType::KwZone || type == TokenType::KwMacro || type == TokenType::KwUse ||
            type == TokenType::KwLet || type == TokenType::KwView || type == TokenType::KwImport ||
            type == TokenType::KwInclude || type == TokenType::KwVersion || type == TokenType::KwExtern ||
            type == TokenType::KwSOA || type == TokenType::KwSPF || type == TokenType::KwDKIM ||
            type == TokenType::KwDMARC || type == TokenType::KwDNSKEY || type == TokenType::KwReverseZone);
}

bool Token::is_record_type() const {
    return (type == TokenType::KwA || type == TokenType::KwAAAA || type == TokenType::KwCNAME ||
            type == TokenType::KwMX || type == TokenType::KwNS || type == TokenType::KwTXT ||
            type == TokenType::KwSRV || type == TokenType::KwCAA || type == TokenType::KwPTR ||
            type == TokenType::KwDS || type == TokenType::KwRRSIG || type == TokenType::KwNSEC ||
            type == TokenType::KwNSEC3 || type == TokenType::KwTLSA || type == TokenType::KwSSHFP ||
            type == TokenType::KwNAPTR || type == TokenType::KwHTTPS || type == TokenType::KwSVCB);
}

bool Token::is_literal() const {
    return (type == TokenType::StringLiteral || type == TokenType::IntegerLiteral ||
            type == TokenType::FloatLiteral || type == TokenType::IPv4Literal ||
            type == TokenType::IPv6Literal || type == TokenType::DomainLiteral || type == TokenType::TTLLiteral);
}

std::string SourceLocation::to_string() const {
    if (filename.empty()) {
        return "<unknown>";
    }
    std::ostringstream oss;
    oss << filename << ":" << line << ":" << column;
    return oss.str();
}

Lexer::Lexer(const std::string& source, const std::string& filename)
    : source_(source), filename_(filename), pos_(0), line_(1), column_(1), peeked_() {
}

Lexer::~Lexer() = default;

char Lexer::current() const {
    if (at_end()) return '\0';
    return source_[pos_];
}

char Lexer::lookahead(size_t offset) const {
    if (pos_ + offset >= source_.size()) return '\0';
    return source_[pos_ + offset];
}

bool Lexer::at_end() const {
    return pos_ >= source_.size();
}

void Lexer::advance() {
    if (!at_end()) {
        if (current() == '\n') {
            line_++;
            column_ = 1;
        } else {
            column_++;
        }
        pos_++;
    }
}

Token Lexer::next_token() {
    if (peeked_.has_value()) {
        Token tok = *peeked_;
        peeked_.reset();
        return tok;
    }

    while (true) {
        skip_whitespace();
        if (!at_end() && current() == '/' && (lookahead(1) == '/' || lookahead(1) == '*')) {
            skip_line_comment();
            skip_block_comment();
            continue;
        }
        break;
    }

    if (at_end()) {
        return {TokenType::Eof, "", {filename_, line_, column_}};
    }

    SourceLocation location = {filename_, line_, column_};
    char c = current();

    if (c == '@') {
        advance();
        if (at_end()) {
            return {TokenType::At, "@", location};
        }

        std::string directive;
        while (!at_end() && !std::isspace(static_cast<unsigned char>(current())) && current() != '\n') {
            directive += current();
            advance();
        }

        if (directive == "ttl") return {TokenType::AtTTL, "@" + directive, location};
        if (directive == "class") return {TokenType::AtClass, "@" + directive, location};
        if (directive == "contact") return {TokenType::AtContact, "@" + directive, location};
        if (directive == "version") return {TokenType::KwVersion, "@" + directive, location};
        if (directive == "import") return {TokenType::KwImport, "@" + directive, location};
        if (directive == "include") return {TokenType::KwInclude, "@" + directive, location};

        return {TokenType::Identifier, "@" + directive, location};
    }

    if (c == '$') {
        advance();
        std::string name;
        while (!at_end() && (std::isalnum(static_cast<unsigned char>(current())) || current() == '_' || current() == '-')) {
            name += current();
            advance();
        }
        return {TokenType::Identifier, "$" + name, location};
    }

    if (c == '"') {
        return scan_string();
    }

    if (std::isdigit(static_cast<unsigned char>(c))) {
        return scan_number();
    }

    if (std::isalpha(static_cast<unsigned char>(c)) || c == '_' || c == '-' || c == '.') {
        return scan_identifier_or_keyword();
    }

    switch (c) {
        case '{': advance(); return {TokenType::LBrace, "{", location};
        case '}': advance(); return {TokenType::RBrace, "}", location};
        case '[': advance(); return {TokenType::LBracket, "[", location};
        case ']': advance(); return {TokenType::RBracket, "]", location};
        case '(': advance(); return {TokenType::LParen, "(", location};
        case ')': advance(); return {TokenType::RParen, ")", location};
        case ';': advance(); return {TokenType::Semicolon, ";", location};
        case ',': advance(); return {TokenType::Comma, ",", location};
        case '.': advance(); return {TokenType::Dot, ".", location};
        case '$': advance(); return {TokenType::Dollar, "$", location};
        case '+': advance(); return {TokenType::Plus, "+", location};
        case '-': advance(); return {TokenType::Minus, "-", location};
        case '*': advance(); return {TokenType::Star, "*", location};
        case '/': advance(); return {TokenType::Slash, "/", location};
        case '=': advance(); return {TokenType::Equals, "=", location};
        case '\n': advance(); return {TokenType::Newline, "\n", location};
    }

    advance();
    return {TokenType::Error, std::string(1, c), location};
}

Token Lexer::peek_token() {
    if (!peeked_.has_value()) {
        peeked_ = next_token();
    }
    return *peeked_;
}

void Lexer::skip_whitespace() {
    while (!at_end() && std::isspace(static_cast<unsigned char>(current())) && current() != '\n') {
        advance();
    }
}

void Lexer::skip_line_comment() {
    if (!at_end() && current() == '/' && lookahead(1) == '/') {
        while (!at_end() && current() != '\n') {
            advance();
        }
    }
}

void Lexer::skip_block_comment() {
    if (!at_end() && current() == '/' && lookahead(1) == '*') {
        advance(); advance();
        while (!at_end() && !(current() == '*' && lookahead(1) == '/')) {
            if (current() == '\n') {
                line_++;
                column_ = 1;
            } else {
                column_++;
            }
            advance();
        }
        if (!at_end()) {
            advance(); advance();
        }
    }
}

Token Lexer::scan_string() {
    SourceLocation loc = {filename_, line_, column_};
    advance();
    std::string value;

    while (!at_end() && current() != '"') {
        if (current() == '\\' && lookahead(1) != '\0') {
            advance();
            char escaped = current();
            switch (escaped) {
                case 'n': value += '\n'; break;
                case 't': value += '\t'; break;
                case 'r': value += '\r'; break;
                case '\\': value += '\\'; break;
                case '"': value += '"'; break;
                default: value += escaped; break;
            }
            advance();
        } else {
            value += current();
            advance();
        }
    }

    if (at_end()) {
        errors_.push_back({"Unterminated string literal", loc});
        return {TokenType::Error, value + "\"", loc};
    }

    advance();
    return {TokenType::StringLiteral, value, loc};
}

Token Lexer::scan_number() {
    SourceLocation loc = {filename_, line_, column_};

    size_t start_pos = pos_;
    uint32_t start_line = line_;
    uint32_t start_col = column_;

    std::string value;
    while (!at_end() && (std::isdigit(static_cast<unsigned char>(current())) || current() == '.')) {
        value += current();
        advance();
    }

    int dot_count = static_cast<int>(std::count(value.begin(), value.end(), '.'));

    if (dot_count == 3) {
        size_t p = 0;
        bool valid = true;
        int segments = 0;
        while (p < value.size()) {
            size_t dot = value.find('.', p);
            std::string octet_str = (dot == std::string::npos) ? value.substr(p) : value.substr(p, dot - p);
            if (octet_str.empty() || octet_str.size() > 3) {
                valid = false;
                break;
            }
            int octet = std::stoi(octet_str);
            if (octet < 0 || octet > 255) {
                valid = false;
                break;
            }
            segments++;
            p = (dot == std::string::npos) ? value.size() : dot + 1;
        }
        if (valid && segments == 4) {
            return {TokenType::IPv4Literal, value, loc};
        }
    }

    if (dot_count == 1 && !value.empty() && value.front() != '.' && value.back() != '.') {
        return {TokenType::FloatLiteral, value, loc};
    }

    if (dot_count > 0) {
        pos_ = start_pos;
        line_ = start_line;
        column_ = start_col;
        value.clear();
        while (!at_end() && std::isdigit(static_cast<unsigned char>(current()))) {
            value += current();
            advance();
        }
    }

    if (!at_end() && (current() == 's' || current() == 'm' || current() == 'h' ||
                       current() == 'd' || current() == 'w')) {
        value += current();
        advance();
        return {TokenType::TTLLiteral, value, loc};
    }

    return {TokenType::IntegerLiteral, value, loc};
}

Token Lexer::scan_identifier_or_keyword() {
    SourceLocation loc = {filename_, line_, column_};
    std::string value;

    while (!at_end() && (std::isalnum(static_cast<unsigned char>(current())) ||
                          current() == '_' || current() == '-' || current() == '.' || current() == ':')) {
        value += current();
        advance();
    }

    if (value == "zone") return {TokenType::KwZone, value, loc};
    if (value == "macro") return {TokenType::KwMacro, value, loc};
    if (value == "use") return {TokenType::KwUse, value, loc};
    if (value == "let") return {TokenType::KwLet, value, loc};
    if (value == "view") return {TokenType::KwView, value, loc};
    if (value == "import") return {TokenType::KwImport, value, loc};
    if (value == "include") return {TokenType::KwInclude, value, loc};
    if (value == "version") return {TokenType::KwVersion, value, loc};
    if (value == "extern") return {TokenType::KwExtern, value, loc};
    if (value == "soa") return {TokenType::KwSOA, value, loc};
    if (value == "spf") return {TokenType::KwSPF, value, loc};
    if (value == "dkim") return {TokenType::KwDKIM, value, loc};
    if (value == "dmarc") return {TokenType::KwDMARC, value, loc};
    if (value == "dnskey") return {TokenType::KwDNSKEY, value, loc};
    if (value == "reverse-zone") return {TokenType::KwReverseZone, value, loc};

    if (value == "A") return {TokenType::KwA, value, loc};
    if (value == "AAAA") return {TokenType::KwAAAA, value, loc};
    if (value == "CNAME") return {TokenType::KwCNAME, value, loc};
    if (value == "MX") return {TokenType::KwMX, value, loc};
    if (value == "NS") return {TokenType::KwNS, value, loc};
    if (value == "TXT") return {TokenType::KwTXT, value, loc};
    if (value == "SRV") return {TokenType::KwSRV, value, loc};
    if (value == "CAA") return {TokenType::KwCAA, value, loc};
    if (value == "PTR") return {TokenType::KwPTR, value, loc};
    if (value == "DS") return {TokenType::KwDS, value, loc};
    if (value == "RRSIG") return {TokenType::KwRRSIG, value, loc};
    if (value == "NSEC") return {TokenType::KwNSEC, value, loc};
    if (value == "NSEC3") return {TokenType::KwNSEC3, value, loc};
    if (value == "TLSA") return {TokenType::KwTLSA, value, loc};
    if (value == "SSHFP") return {TokenType::KwSSHFP, value, loc};
    if (value == "NAPTR") return {TokenType::KwNAPTR, value, loc};
    if (value == "HTTPS") return {TokenType::KwHTTPS, value, loc};
    if (value == "SVCB") return {TokenType::KwSVCB, value, loc};

    if (value.back() == '.' && !value.empty()) {
        return {TokenType::DomainLiteral, value, loc};
    }

    return {TokenType::Identifier, value, loc};
}

std::vector<Token> Lexer::tokenize_all() {
    std::vector<Token> tokens;
    while (true) {
        Token tok = next_token();
        tokens.push_back(tok);
        if (tok.type == TokenType::Eof) {
            break;
        }
    }
    return tokens;
}

bool Lexer::has_errors() const {
    return !errors_.empty();
}

const std::vector<LexerError>& Lexer::errors() const {
    return errors_;
}

SourceLocation Lexer::current_location() const {
    return {filename_, line_, column_};
}

} // namespace dense
