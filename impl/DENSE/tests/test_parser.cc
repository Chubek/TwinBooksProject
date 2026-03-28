#include "../src/dense/Lexer.h"
#include "../src/dense/Parser.h"
#include <iostream>
#include <cassert>

using namespace dense;

void test_zone_parsing() {
    std::string source = R"(
zone "example.com" {
    @ttl 1h
    @ A 93.184.216.34
    www CNAME @
}
)";

    Lexer l(source, "test.dns");
    Parser p(l);
    Program prog = p.parse();

    assert(!p.has_errors());
    assert(prog.declarations.size() >= 1);
    
    std::cout << "✓ Zone parsing test passed\n";
}

void test_record_parsing() {
    std::string source = R"(
@ A 1.2.3.4
)";

    Lexer l(source, "test.dns");
    Parser p(l);
    Program prog = p.parse();

    assert(!p.has_errors());
    assert(prog.declarations.size() >= 1);
    
    std::cout << "✓ Record parsing test passed\n";
}

void test_mx_record_parsing() {
    std::string source = R"(
@ MX {
    10 mail.example.com.
}
)";

    Lexer l(source, "test.dns");
    Parser p(l);
    Program prog = p.parse();

    assert(!p.has_errors());
    
    std::cout << "✓ MX record parsing test passed\n";
}

void test_soa_parsing() {
    std::string source = R"(
@ SOA {
    nameserver ns1.example.com.
    email hostmaster.example.com.
    serial 2024010101
    refresh 1d
    retry 2h
    expire 4w
    minimum 5m
}
)";

    Lexer l(source, "test.dns");
    Parser p(l);
    Program prog = p.parse();

    assert(!p.has_errors());
    
    std::cout << "✓ SOA block parsing test passed\n";
}

void test_txt_list_parsing() {
    std::string source = R"(
@ TXT [
    "v=spf1 mx ~all"
    "google-site-verification=abc123"
]
)";

    Lexer l(source, "test.dns");
    Parser p(l);
    Program prog = p.parse();

    assert(!p.has_errors());
    
    std::cout << "✓ TXT list parsing test passed\n";
}

void test_macro_definition() {
    std::string source = R"(
macro cdn(name, ip) {
    $name A $ip
}
)";

    Lexer l(source, "test.dns");
    Parser p(l);
    Program prog = p.parse();

    assert(!p.has_errors());
    
    std::cout << "✓ Macro definition parsing test passed\n";
}

void test_variable_declaration() {
    std::string source = R"(
let server_ip = 93.184.216.34
let default_ttl = 1h
)";

    Lexer l(source, "test.dns");
    Parser p(l);
    Program prog = p.parse();

    assert(!p.has_errors());
    assert(prog.declarations.size() >= 2);
    
    std::cout << "✓ Variable declaration parsing test passed\n";
}

void test_version_directive() {
    std::string source = R"(
@version 1.0
)";

    Lexer l(source, "test.dns");
    Parser p(l);
    Program prog = p.parse();

    assert(!p.has_errors());
    
    std::cout << "✓ Version directive parsing test passed\n";
}

void test_import_statement() {
    std::string source = R"(
@import "./common.dns"
)";

    Lexer l(source, "test.dns");
    Parser p(l);
    Program prog = p.parse();

    assert(!p.has_errors());
    
    std::cout << "✓ Import statement parsing test passed\n";
}

void test_syntax_errors() {
    std::string source = R"(
zone "example.com" {
    @ A
}
)";

    Lexer l(source, "test.dns");
    Parser p(l);
    Program prog = p.parse();

    assert(p.has_errors());
    
    std::cout << "✓ Syntax error detection test passed\n";
}

int main() {
    std::cout << "Running DENSE parser tests...\n\n";
    
    test_version_directive();
    test_import_statement();
    test_zone_parsing();
    test_record_parsing();
    test_mx_record_parsing();
    test_soa_parsing();
    test_txt_list_parsing();
    test_macro_definition();
    test_variable_declaration();
    test_syntax_errors();
    
    std::cout << "\n✓ All parser tests passed!\n";
    return 0;
}
