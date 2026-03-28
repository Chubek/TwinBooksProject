#ifndef DENSE_PACKET_H
#define DENSE_PACKET_H

#include "Query.h"

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

namespace dense {

constexpr size_t DNS_HEADER_SIZE = 12;
constexpr size_t DNS_MAX_UDP_SIZE = 512;
constexpr size_t DNS_MAX_EDNS_SIZE = 4096;
constexpr size_t DNS_MAX_NAME_LENGTH = 253;
constexpr size_t DNS_MAX_LABEL_LENGTH = 63;

class PacketReader {
public:
    explicit PacketReader(std::span<const uint8_t> data);

    uint8_t read_u8();
    uint16_t read_u16();
    uint32_t read_u32();
    std::string read_name();
    std::vector<uint8_t> read_bytes(size_t count);

    size_t position() const;
    size_t remaining() const;
    void seek(size_t pos);

    DNSQuery parse_query();
    DNSResponse parse_response();

private:
    std::span<const uint8_t> data_;
    size_t pos_;
};

class PacketWriter {
public:
    PacketWriter();

    void write_u8(uint8_t value);
    void write_u16(uint16_t value);
    void write_u32(uint32_t value);
    void write_name(const DomainName& name);
    void write_bytes(std::span<const uint8_t> data);

    void write_query(const DNSQuery& query);
    void write_response(const DNSResponse& response);
    void write_record(const Record& record);

    std::vector<uint8_t> finish();
    size_t size() const;

private:
    std::vector<uint8_t> buffer_;
    std::unordered_map<std::string, uint16_t> name_compression_;
};

} // namespace dense

#endif // DENSE_PACKET_H
