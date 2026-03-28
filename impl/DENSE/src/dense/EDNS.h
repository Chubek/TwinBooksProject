#ifndef DENSE_EDNS_H
#define DENSE_EDNS_H

#include "Record.h"

#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>

namespace dense {

enum class EDNSOptionCode : uint16_t {
    NSID            = 3,
    DAU             = 5,
    DHU             = 6,
    N3U             = 7,
    ClientSubnet    = 8,
    Expire          = 9,
    Cookie          = 10,
    TCPKeepalive    = 11,
    Padding         = 12,
    Chain           = 13,
    ExtendedError   = 15,
};

struct ClientSubnetOption {
    uint16_t family;
    uint8_t source_prefix;
    uint8_t scope_prefix;
    std::string address;
};

struct ExtendedErrorOption {
    uint16_t info_code;
    std::string extra_text;
};

struct CookieOption {
    std::string client_cookie;
    std::optional<std::string> server_cookie;
};

struct GenericOption {
    uint16_t code;
    std::vector<uint8_t> data;
};

using EDNSOption = std::variant<
    ClientSubnetOption, ExtendedErrorOption, CookieOption, GenericOption>;

struct EDNS {
    uint16_t udp_payload_size;
    uint8_t extended_rcode;
    uint8_t version;
    bool dnssec_ok;
    std::vector<EDNSOption> options;

    static constexpr uint16_t DEFAULT_UDP_SIZE = 4096;

    EDNS();

    void add_option(EDNSOption option);

    template <typename T>
    std::optional<T> find_option() const {
        for (const auto& opt : options) {
            if (std::holds_alternative<T>(opt)) {
                return std::get<T>(opt);
            }
        }
        return std::nullopt;
    }

    Record to_opt_record() const;
    static EDNS from_opt_record(const Record& record);
};

} // namespace dense

#endif // DENSE_EDNS_H
