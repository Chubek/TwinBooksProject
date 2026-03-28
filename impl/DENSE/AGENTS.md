# AGENTS.md

**AI Agent Instructions for DENSE Project**

This document provides guidance for AI coding assistants working on the DENSE (DNS Expression & Notation Specification Engine) project.

---

## Project Overview

DENSE is a domain-specific language (DSL) for DNS management that compiles to standard DNS zone files. It provides human-readable syntax, type safety, and modern DNS features.

**Core Goals:**
- Simplify DNS configuration
- Prevent common DNS errors through validation
- Support all standard and modern DNS record types
- Enable code reuse through templates and macros

---

## Architecture

dense-project/
├── parser/          # Lexer and parser implementation
├── compiler/        # AST to zone file compiler
├── validator/       # Semantic validation and type checking
├── stdlib/          # Standard library (templates, macros)
├── cli/             # Command-line interface
└── tests/           # Test suite


---

## Language Principles

1. **Readability First** — syntax should be intuitive for DNS administrators
2. **Type Safety** — catch errors at compile time, not runtime
3. **Zero Ambiguity** — one correct way to express each concept
4. **Backward Compatible** — can import/export standard zone files
5. **Minimal Syntax** — avoid unnecessary keywords and punctuation

---

## Code Style Guidelines

### Parser/Compiler

- Use recursive descent parsing
- Maintain clear separation between lexical, syntactic, and semantic analysis
- Emit helpful error messages with line/column information
- Support incremental parsing for IDE integration

### Validation Rules

- All domain names must be fully qualified (end with `.`)
- TTL values must be positive integers with valid units
- IP addresses must be valid IPv4 or IPv6
- Record-specific validation (e.g., MX priority 0-65535)
- Circular CNAME detection
- DNSSEC chain validation

### Error Messages

❌ Bad:  "Syntax error at line 42"
✅ Good: "Invalid IPv4 address '192.168.1.256' at line 42, column 15Expected format: 0-255.0-255.0-255.0-255"


---

## Record Type Implementation

When adding new record types:

1. **Define grammar** in `parser/grammar.dense`
2. **Add AST node** in `parser/ast.{lang}`
3. **Implement validator** in `validator/records/{type}.{lang}`
4. **Add compiler** in `compiler/records/{type}.{lang}`
5. **Write tests** in `tests/records/{type}.test.{lang}`
6. **Update docs** in `docs/records/{TYPE}.md`

### Example: Adding HTTPS Record

```typescript
// parser/ast.ts
interface HTTPSRecord extends Record {
    type: 'HTTPS';
    priority: number;
    target: Domain;
    params: HTTPSParams;
}

// validator/records/https.ts
export function validateHTTPS(record: HTTPSRecord): ValidationResult {
    if (record.priority < 0 || record.priority > 65535) {
        return error("Priority must be 0-65535");
    }
    // ... more validation
}

// compiler/records/https.ts
export function compileHTTPS(record: HTTPSRecord): string {
    return `${record.name} ${record.ttl} IN HTTPS ${record.priority} ${record.target} ${compileParams(record.params)}`;
}
```

---

## Testing Requirements

- **Unit tests** for each record type parser/validator/compiler
- **Integration tests** for complete zone compilation
- **Regression tests** for bug fixes
- **Fuzzing tests** for parser robustness
- **Golden file tests** comparing output to known-good zone files

### Test Coverage Targets

- Parser: 95%+
- Validator: 100% (all validation rules)
- Compiler: 95%+

---

## Common Patterns

### Handling Optional Fields

```dense
// Both should be valid:
@  MX  10 mail.example.com.
@  MX { 10 mail.example.com. }
```

Parser should normalize to canonical AST representation.

### TTL Inheritance

```dense
zone "example.com" {
    @ttl 1h              // zone default
    @    A  1.2.3.4      // inherits 1h
    www  5m A  1.2.3.4   // explicit 5m
}
```

Validator ensures TTL is resolved before compilation.

### Macro Expansion

```dense
macro cdn(name, ip) {
    $name  A  $ip
    $name  AAAA  ${ip}::1
}

use cdn("www", "1.2.3.4")
```

Expand macros during AST transformation, before validation.

---

## Security Considerations

- **Input Validation** — sanitize all user input
- **Path Traversal** — validate `@import` paths
- **Resource Limits** — prevent infinite loops in macros
- **DNSSEC** — validate cryptographic parameters
- **Injection Prevention** — escape special characters in TXT records

---

## Performance Targets

- Parse 10,000 line zone file: < 100ms
- Compile to zone file: < 50ms
- Validate zone: < 200ms
- Memory usage: < 100MB for typical zones

---

## CLI Commands

```bash
dense compile zone.dns -o zone.db# Compile to BIND format
dense validate zone.dns                     # Validate without compiling
dense format zone.dns                       # Auto-format
dense check zone.dns                        # Lint and suggest improvements
dense import zone.db -o zone.dns           # Import from BIND format
dense diff zone1.dns zone2.dns             # Show differences
```

---

## IDE Integration

Provide language server protocol (LSP) support:

- Syntax highlighting
- Auto-completion for record types
- Inline error diagnostics
- Go-to-definition for variables/macros
- Hover documentation
- Code formatting

---

## Backward Compatibility

When making breaking changes:

1. Add deprecation warning in version N
2. Support both old and new syntax in version N+1
3. Remove old syntax in version N+2
4. Document migration path in CHANGELOG

---

## Documentation Standards

- Every record type needs a dedicated doc page
- Include practical examples for each feature
- Provide migration guides from BIND/PowerDNS
- Maintain up-to-date grammar specification
- Add inline code comments for complex logic

---

## Common Pitfalls

### Don't

- ❌ Allow ambiguous syntax
- ❌ Silently ignore invalid records
- ❌ Generate invalid zone files
- ❌ Break existing valid DENSE files
- ❌ Add features without validation

### Do

- ✅ Emit clear error messages
- ✅ Validate early and often
- ✅ Maintain backward compatibility
- ✅ Write comprehensive tests
- ✅ Document all features

---

## Contributing Workflow

1. Check existing issues/PRs for duplicates
2. Discuss major changes in an issue first
3. Write tests before implementation
4. Ensure all tests pass
5. Update documentation
6. Submit PR with clear description

---

## Questions?

When uncertain about implementation:

- Check existing record type implementations for patterns
- Refer to RFC specifications for DNS standards
- Prioritize correctness over convenience
- Ask in project discussions before making assumptions

---

## Extensibility

DENSE is an extensible program. There are several files under the /include directory that are responsible for extending DENSE. DENSE is also embeddable, you can embed DENSE into other programs.
