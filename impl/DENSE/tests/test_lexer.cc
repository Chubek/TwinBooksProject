#include "../src/dense/Lexer.h"
#include <iostream>
#include <cassert>

using namespace dense;

void test_string_literals() {
    Lexer l("\"hello world\"", "test");
    Token tok = l.next_token();
    assert(tok.type == TokenType::StringLiteral);
    assert(tok.value == "hello world");
    std::cout << "✓ String literal test passed\n";
}

void test_integer_literals() {
    Lexer l("12345", "test");
    Token tok = l.next_token();
    assert(tok.type == TokenType::IntegerLiteral);
    assert(tok.value == "12345");
    std::cout << "✓ Integer literal test passed\n";
}

void test_ttl_literals() {
    Lexer l("1h", "test");
    Token tok = l.next_token();
    assert(tok.type == TokenType::TTLLiteral);
    assert(tok.value == "1h");
    std::cout << "✓ TTL literal test passed\n";
}

void test_ipv4_literal() {
    Lexer l("192.168.1.1", "test");
    Token tok = l.next_token();
    assert(tok.type == TokenType::IPv4Literal);
    assert(tok.value == "192.168.1.1");
    std::cout << "✓ IPv4 literal test passed\n";
}

void test_domain_literal() {
    Lexer l("example.com.", "test");
    Token tok = l.next_token();
    assert(tok.type == TokenType::DomainLiteral);
    assert(tok.value == "example.com.");
    std::cout << "✓ Domain literal test passed\n";
}

void test_keywords() {
    Lexer l("zone", "test");
    Token tok = l.next_token();
    assert(tok.type == TokenType::KwZone);
    std::cout << "✓ Zone keyword test passed\n";
    
    Lexer l2("A", "test");
    Token tok2 = l2.next_token();
    assert(tok2.type == TokenType::KwA);
    std::cout << "✓ A record type test passed\n";
}

void test_directives() {
    Lexer l("@ttl 1h", "test");
    Token tok = l.next_token();
    assert(tok.type == TokenType::AtTTL);
    std::cout << "✓ @ttl directive test passed\n";
}

void test_macros() {
    Lexer l("macro test(a, b) {}", "test");
    Token tok = l.next_token();
    assert(tok.type == TokenType::KwMacro);
    std::cout << "✓ Macro definition test passed\n";
}

void test_comments() {
    Lexer l("// single line comment", "test");
    Token tok = l.next_token();
    assert(tok.type == TokenType::Eof);
    std::cout << "✓ Comment test passed\n";
    
    Lexer l2("/* block comment */ 123", "test");
    Token tok2 = l2.next_token();
    assert(tok2.type == TokenType::IntegerLiteral);
    assert(tok2.value == "123");
    std::cout << "✓ Block comment test passed\n";
}

int main() {
    std::cout << "Running DENSE lexer tests...\n\n";
    
    test_string_literals();
    test_integer_literals();
    test_ttl_literals();
    test_ipv4_literal();
    test_domain_literal();
    test_keywords();
    test_directives();
    test_macros();
    test_comments();
    
    std::cout << "\n✓ All lexer tests passed!\n";
    return 0;
}
