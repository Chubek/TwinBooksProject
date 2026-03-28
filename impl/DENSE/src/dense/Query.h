#ifndef DENSE_QUERY_H
#define DENSE_QUERY_H

#include "Record.h"

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace dense {

enum class ResponseCode : uint8_t {
    NoError    = 0,
    FormErr    = 1,
    ServFail   = 2,
    NXDomain   = 3,
    NotImp     = 4,
    Refused    = 5,
    YXDomain   = 6,
    YXRRSet    = 7,
    NXRRSet    = 8,
    NotAuth    = 9,
    NotZone    = 10,
};

enum class Opcode : uint8_t {
    Query  = 0,
    IQuery = 1,
    Status = 2,
    Notify = 4,
    Update = 5,
};

struct QueryFlags {
    bool recursion_desired;
    bool recursion_available;
    bool authoritative;
    bool truncated;
    bool checking_disabled;
    bool authenticated_data;
};

struct Question {
    DomainName name;
    RecordType qtype;
    RecordClass qclass;
};

struct DNSQuery {
    uint16_t id;
    Opcode opcode;
    QueryFlags flags;
    std::vector<Question> questions;

    std::string client_address;
    uint16_t client_port;
    std::chrono::steady_clock::time_point received_at;
};

struct DNSResponse {
    uint16_t id;
    ResponseCode rcode;
    QueryFlags flags;
    std::vector<Question> questions;
    std::vector<Record> answers;
    std::vector<Record> authority;
    std::vector<Record> additional;

    bool is_authoritative() const;
    size_t total_records() const;
};

} // namespace dense

#endif // DENSE_QUERY_H
