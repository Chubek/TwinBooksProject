#include "Record.h"
#include <sstream>
#include <stdexcept>

namespace dense {

RecordType record_type_from_string(const std::string& type_str) {
    std::string upper = type_str;
    for (auto& c : upper) c = toupper(c);
    
    if (upper == "A") return RecordType::A;
    if (upper == "AAAA") return RecordType::AAAA;
    if (upper == "CNAME") return RecordType::CNAME;
    if (upper == "MX") return RecordType::MX;
    if (upper == "NS") return RecordType::NS;
    if (upper == "TXT") return RecordType::TXT;
    if (upper == "SRV") return RecordType::SRV;
    if (upper == "CAA") return RecordType::CAA;
    if (upper == "PTR") return RecordType::PTR;
    if (upper == "DS") return RecordType::DS;
    if (upper == "RRSIG") return RecordType::RRSIG;
    if (upper == "NSEC") return RecordType::NSEC;
    if (upper == "NSEC3") return RecordType::NSEC3;
    if (upper == "TLSA") return RecordType::TLSA;
    if (upper == "SSHFP") return RecordType::SSHFP;
    if (upper == "NAPTR") return RecordType::NAPTR;
    if (upper == "HTTPS") return RecordType::HTTPS;
    if (upper == "SVCB") return RecordType::SVCB;
    if (upper == "SOA") return RecordType::SOA;
    if (upper == "DNSKEY") return RecordType::DNSKEY;
    
    throw std::runtime_error("Unknown record type: " + type_str);
}

std::string record_type_to_string(RecordType type) {
    switch (type) {
        case RecordType::A: return "A";
        case RecordType::AAAA: return "AAAA";
        case RecordType::CNAME: return "CNAME";
        case RecordType::MX: return "MX";
        case RecordType::NS: return "NS";
        case RecordType::TXT: return "TXT";
        case RecordType::SRV: return "SRV";
        case RecordType::CAA: return "CAA";
        case RecordType::PTR: return "PTR";
        case RecordType::DS: return "DS";
        case RecordType::RRSIG: return "RRSIG";
        case RecordType::NSEC: return "NSEC";
        case RecordType::NSEC3: return "NSEC3";
        case RecordType::TLSA: return "TLSA";
        case RecordType::SSHFP: return "SSHFP";
        case RecordType::NAPTR: return "NAPTR";
        case RecordType::HTTPS: return "HTTPS";
        case RecordType::SVCB: return "SVCB";
        case RecordType::SOA: return "SOA";
        case RecordType::DNSKEY: return "DNSKEY";
        default: return "UNKNOWN";
    }
}

RecordClass record_class_from_string(const std::string& class_str) {
    std::string upper = class_str;
    for (auto& c : upper) c = toupper(c);
    
    if (upper == "IN") return RecordClass::IN;
    if (upper == "CS") return RecordClass::CS;
    if (upper == "CH") return RecordClass::CH;
    if (upper == "HS") return RecordClass::HS;
    if (upper == "ANY") return RecordClass::ANY;
    
    throw std::runtime_error("Unknown record class: " + class_str);
}

std::string record_class_to_string(RecordClass cls) {
    switch (cls) {
        case RecordClass::IN: return "IN";
        case RecordClass::CS: return "CS";
        case RecordClass::CH: return "CH";
        case RecordClass::HS: return "HS";
        case RecordClass::ANY: return "ANY";
        default: return "UNKNOWN";
    }
}

TTL TTL::from_string(const std::string& ttl_str) {
    TTL ttl;
    if (ttl_str.empty()) {
        throw std::runtime_error("Invalid TTL: " + ttl_str);
    }
    
    size_t num_end = ttl_str.find_first_not_of("0123456789");
    
    if (num_end == 0) {
        throw std::runtime_error("Invalid TTL: " + ttl_str);
    }
    
    std::string num_str = ttl_str.substr(0, num_end);
    uint32_t seconds = static_cast<uint32_t>(std::stoul(num_str));
    
    if (num_end != std::string::npos && num_end < ttl_str.size()) {
        std::string unit = ttl_str.substr(num_end);
        if (unit == "s") {
            ttl.seconds = seconds;
        } else if (unit == "m") {
            ttl.seconds = seconds * 60;
        } else if (unit == "h") {
            ttl.seconds = seconds * 3600;
        } else if (unit == "d") {
            ttl.seconds = seconds * 86400;
        } else if (unit == "w") {
            ttl.seconds = seconds * 604800;
        } else {
            ttl.seconds = seconds;
        }
    } else {
        ttl.seconds = seconds;
    }
    
    return ttl;
}

std::string TTL::to_string() const {
    if (seconds < 60) {
        return std::to_string(seconds) + "s";
    } else if (seconds < 3600) {
        return std::to_string(seconds / 60) + "m";
    } else if (seconds < 86400) {
        return std::to_string(seconds / 3600) + "h";
    } else {
        return std::to_string(seconds / 86400) + "d";
    }
}

IPv4Address IPv4Address::parse(const std::string& addr) {
    IPv4Address result;
    size_t pos = 0;
    int octets = 0;
    
    while (pos < addr.size() && octets < 4) {
        size_t dot = addr.find('.', pos);
        std::string octet_str = (dot == std::string::npos) ? addr.substr(pos) : addr.substr(pos, dot - pos);
        
        int octet = std::stoi(octet_str);
        if (octet < 0 || octet > 255) {
            throw std::runtime_error("Invalid IPv4 octet: " + octet_str);
        }
        
        result.octets[octets] = static_cast<uint8_t>(octet);
        pos = (dot == std::string::npos) ? addr.size() : dot + 1;
        octets++;
    }
    
    if (octets != 4) {
        throw std::runtime_error("Invalid IPv4 address: " + addr);
    }
    
    return result;
}

std::string IPv4Address::to_string() const {
    std::ostringstream oss;
    oss << static_cast<int>(octets[0]) << "."
        << static_cast<int>(octets[1]) << "."
        << static_cast<int>(octets[2]) << "."
        << static_cast<int>(octets[3]);
    return oss.str();
}

bool IPv4Address::is_valid() const {
    return true;
}

IPv6Address IPv6Address::parse(const std::string& addr) {
    IPv6Address result;
    
    size_t pos = 0;
    int segments = 0;
    bool has_double_colon = (addr.find("::") != std::string::npos);
    
    if (addr.substr(0, 2) == "::") {
        pos = 2;
        segments = 0;
    }
    
    while (pos < addr.size() && segments < 8) {
        size_t colon = addr.find(':', pos);
        std::string seg_str = (colon == std::string::npos) ? addr.substr(pos) : addr.substr(pos, colon - pos);
        
        if (seg_str.empty() && colon != std::string::npos && pos + 1 < addr.size() && addr[pos + 1] == ':') {
            pos += 2;
            continue;
        }
        
        if (!seg_str.empty()) {
            int segment = std::stoi(seg_str, nullptr, 16);
            result.octets[segments * 2] = static_cast<uint8_t>(segment >> 8);
            result.octets[segments * 2 + 1] = static_cast<uint8_t>(segment & 0xFF);
            segments++;
        }
        
        if (colon == std::string::npos) break;
        if (colon + 1 < addr.size() && addr[colon + 1] == ':') {
            pos = colon + 2;
        } else {
            pos = colon + 1;
        }
    }
    
    return result;
}

std::string IPv6Address::to_string() const {
    std::ostringstream oss;
    bool first = true;
    for (int i = 0; i < 16; i += 2) {
        if (!first) oss << ":";
        first = false;
        oss << std::hex << static_cast<int>(octets[i]) << std::hex << static_cast<int>(octets[i + 1]);
    }
    return oss.str();
}

bool IPv6Address::is_valid() const {
    return true;
}

DomainName DomainName::parse(const std::string& name) {
    DomainName result;
    result.fully_qualified = (!name.empty() && name.back() == '.');
    
    size_t pos = 0;
    while (pos < name.size()) {
        size_t dot = name.find('.', pos);
        std::string label = (dot == std::string::npos) ? name.substr(pos) : name.substr(pos, dot - pos);
        
        if (!label.empty()) {
            result.labels.push_back(label);
        }
        
        if (dot == std::string::npos) break;
        pos = dot + 1;
    }
    
    return result;
}

std::string DomainName::to_string() const {
    std::ostringstream oss;
    for (size_t i = 0; i < labels.size(); i++) {
        if (i > 0) oss << ".";
        oss << labels[i];
    }
    if (fully_qualified) {
        oss << ".";
    }
    return oss.str();
}

bool DomainName::is_fqdn() const {
    return fully_qualified;
}

DomainName DomainName::make_fqdn(const DomainName& origin) const {
    DomainName result = *this;
    if (!fully_qualified && !origin.labels.empty()) {
        result.labels = labels;
        for (const auto& label : origin.labels) {
            result.labels.push_back(label);
        }
        result.fully_qualified = true;
    }
    return result;
}

std::string Record::to_zone_string() const {
    std::ostringstream oss;
    oss << name.to_string() << " " << ttl.to_string() << " " 
        << record_class_to_string(rclass) << " " 
        << record_type_to_string(rtype) << " ";
    
    if (auto* a = std::get_if<AData>(&data)) {
        oss << a->address.to_string();
    } else if (auto* aaaa = std::get_if<AAAAData>(&data)) {
        oss << aaaa->address.to_string();
    } else if (auto* cname = std::get_if<CNAMEData>(&data)) {
        oss << cname->target.to_string();
    } else if (auto* mx = std::get_if<MXData>(&data)) {
        oss << mx->priority << " " << mx->exchange.to_string();
    } else if (auto* ns = std::get_if<NSData>(&data)) {
        oss << ns->nameserver.to_string();
    } else if (auto* txt = std::get_if<TXTData>(&data)) {
        oss << "\"";
        for (size_t i = 0; i < txt->values.size(); i++) {
            if (i > 0) oss << " \"";
            oss << txt->values[i];
            if (i < txt->values.size() - 1) oss << "\"";
        }
        if (txt->values.size() > 1) oss << "\"";
    } else if (auto* soa = std::get_if<SOAData>(&data)) {
        oss << soa->primary_ns.to_string() << " " 
            << soa->admin_mailbox.to_string() << " "
            << soa->serial << " " << soa->refresh << " "
            << soa->retry << " " << soa->expire << " " << soa->minimum;
    } else if (auto* srv = std::get_if<SRVData>(&data)) {
        oss << srv->priority << " " << srv->weight << " " 
            << srv->port << " " << srv->target.to_string();
    } else if (auto* ptr = std::get_if<PTRData>(&data)) {
        oss << ptr->target.to_string();
    }
    
    return oss.str();
}

} // namespace dense
