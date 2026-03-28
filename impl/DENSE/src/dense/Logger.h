#ifndef DENSE_LOGGER_H
#define DENSE_LOGGER_H

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <string_view>

namespace dense {

enum class LogLevel : uint8_t {
    Trace,
    Debug,
    Info,
    Warn,
    Error,
    Fatal,
};

LogLevel log_level_from_string(const std::string& level);
std::string log_level_to_string(LogLevel level);

using LogSink = std::function<void(LogLevel, const std::string&)>;

class Logger {
public:
    static Logger& instance();

    void set_level(LogLevel level);
    LogLevel level() const;

    void set_sink(LogSink sink);
    void set_output_file(const std::string& path);

    void log(LogLevel level, const std::string& message);
    void trace(const std::string& message);
    void debug(const std::string& message);
    void info(const std::string& message);
    void warn(const std::string& message);
    void error(const std::string& message);
    void fatal(const std::string& message);

    void log_query(const std::string& client, const std::string& name,
                   const std::string& type, const std::string& result);

    bool is_enabled(LogLevel level) const;

private:
    Logger();
    ~Logger();
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    LogLevel level_;
    LogSink sink_;
    bool log_queries_;
};

} // namespace dense

#endif // DENSE_LOGGER_H
