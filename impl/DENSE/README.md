# DENSE: DNS Expression and Notation Specification Language

**Part of the TwinBooks Project, See PROJECT.md** 

DENSE is a human-readable domain-specific language for managing DNS zones, records, and configurations.

## Why DENSE?

Traditional DNS zone files are verbose, error-prone and difficult to maintain. DENSE provides:
- Readable syntax;
- Type safety;
- Modern features;
- Composability;
- Tooling-friendly;

## Quick Start

Here's an excerpt of DENSE in action:

```dense
@version 1.0

zone "example.com" {
    @ttl 1h
    @    A     93.184.216.34
    www  CNAME @
    
    @   MX {
        10  mail.example.com.
    }
    
    @   TXT "v=spf1 mx ~all"
}
```

## Core Concepts

### Zones

Every DNS configuration starts with a zone declratation:

```dense
zone "example.com" {
    @ttl 1h
    @class IN
    @contact "admin@example.com"
    
    // records go here
}
```

### Records

DENSE supports all standard record types with intuitive syntax:

```dense
// A and AAAA
@        A     93.184.216.34
www      A     93.184.216.34
ipv6     AAAA  2606:2800:220:1:248:1893:25c8:1946

// CNAME
blog     CNAME www.example.com.

// MX with priorities
@   MX {
    10  mail1.example.com.
    20  mail2.example.com.
}

// TXT records
@   TXT "v=spf1 include:_spf.google.com ~all"

// Multiple TXT values
@   TXT [
    "v=spf1 mx ~all"
    "google-site-verification=abc123"
]
```

### TTL Notation
```
300s    // seconds
5m      // minutes
1h      // hours (default)
2d      // days
1w      // weeks
```

## Advanced Features

### Email Sequrity

```dense
spf {
    include "_spf.google.com"
    mechanism mx
    all softfail
}

dkim "default" {
    version    DKIM1
    keytype    rsa
    publickey  "MIIBIjANBgkqhkiG9w0B..."
}

dmarc {
    policy      quarantine
    subdomain   reject
    pct         100
    rua         "mailto:dmarc@example.com"
}
```

### Service Records (SRV)

```dense
_http._tcp   SRV {
    priority  10
    weight    20
    port      80
    target    www.example.com.
}

// Shorthand
_sip._udp  SRV  10 20 5060 sip.example.com.
```

### Certificate Authrity Authorization (CAA)

```dense
@  CAA {
    0  issue     "letsencrypt.org"
    0  issuewild ";"
    0  iodef     "mailto:security@example.com"
}
```

### DNSSEC

```dense
dnskey {
    flags      257
    protocol   3
    algorithm  ecdsap256sha256
    publickey  "oJB1W6WNGv..."
}

ds {
    keytag     12345
    algorithm  ecdsap256sha256
    digtype    sha256
    digest     "49FD46E6C4B4..."
}
```

### Modern HTTP (HTTPS/SVCB)

```dense
@   HTTPS {
    priority  1
    target    .
    params {
        alpn       ["h2", "h3"]
        port       443
        ipv4hint   [93.184.216.34]
        ech        "base64encodeddata..."
    }
}
```

## Code Reuse

### Variables

```dense
let server_ip = 93.184.216.34
let default_ttl = 1h

zone "example.com" {
    @   A  $server_ip
}
```

### Macros
```dense
macro mail_cluster(priority_start) {
    @  MX { 
        $priority_start       mail1.example.com.
        ($priority_start + 10) mail2.example.com.
    }
}

zone "example.com" {
    use mail_cluster(10)
}
```

### Imports

```dense
@import "./common/nameservers.dns"
@import "./zones/subdomains.dns"
@include "https://registry.dense/templates/google-workspace"
```

### Split-Horizon DNS

Serve different records based on client location:

```dense
view "internal" {
    match-clients { 10.0.0.0/8; 192.168.0.0/16 }
    
    zone "example.com" {
        @  A  10.0.0.1
    }
}

view "external" {
    match-clients { any }
    
    zone "example.com" {
        @  A  93.184.216.34
    }
}
```

### Reverse DNS

```dense
zone "1.168.192.in-addr.arpa" {
    1   PTR  host.example.com.
    2   PTR  mail.example.com.
}

// Or with sugar syntax
reverse-zone "192.168.1.0/24" {
    1  PTR  host.example.com.
}
```

## File Formats

- `.dns`: Extension
- UTF-8: Encoding
- Commands: `//` for single-line and `/* ... */` for multiline

## Supported Record Types

A, AAAA, CNAME, MX, NS, TXT, SRV, CAA, PTR, SOA, DNSKEY, DS, RRSIG, NSEC, NSEC3, TLSA, SSHFP, NAPTR, HTTPS, SVCB

## Example: Complete Zone

```dense
@version 1.0

zone "example.com" {
    @ttl 1h
    @contact "admin@example.com"
    
    soa {
        nameserver  ns1.example.com.
        email       hostmaster.example.com.
        serial      auto
        refresh     1d
        retry       2h
        expire      4w
        minimum     5m
    }
    
    @   NS {
        ns1.example.com.
        ns2.example.com.
    }
    
    ns1  A  198.51.100.1
    ns2  A  198.51.100.2
    
    @    A     93.184.216.34
    www  CNAME @
    
    @   MX {
        10  mail.example.com.
    }
    
    mail  A  93.184.216.35
    
    spf {
        mechanism mx
        all softfail
    }
    
    dmarc {
        policy    quarantine
        rua       "mailto:dmarc@example.com"
    }
    
    @  CAA {
        0  issue  "letsencrypt.org"}
}
```

## Extensibility

DENSE is an extensible program. There are several files under the `include/dense` directory that help with extension of DENSE. You can make plugins for DENSE, and also, DENSE has a native extension API. To load a plugin, we pass the shared library via CLI. To load a native extension, we use the `import` command. DENSE has "extern" blocks that help with introducing external functions to the runtime. DENSE has a standard plugin/native extension directory.
