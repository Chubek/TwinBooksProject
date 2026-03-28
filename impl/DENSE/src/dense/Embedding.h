#ifndef DENSE_EMBEDDING_H
#define DENSE_EMBEDDING_H

#include "AST.h"
#include "Config.h"
#include "Record.h"
#include "Zone.h"

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace dense {

class Engine;

using EmbedCallback = std::function<void(const std::string&)>;
using EmbedRecordCallback = std::function<void(const Record&)>;
using EmbedErrorCallback = std::function<void(const std::string&, int, int)>;

class EmbeddingContext {
public:
    EmbeddingContext();
    explicit EmbeddingContext(const Config& config);
    ~EmbeddingContext();

    EmbeddingContext(const EmbeddingContext&) = delete;
    EmbeddingContext& operator=(const EmbeddingContext&) = delete;

    bool initialize();
    void shutdown();

    bool compile(const std::string& source, std::string& output);
    bool compile_file(const std::string& input_path, const std::string& output_path);

    bool validate(const std::string& source);
    bool validate_file(const std::string& path);

    std::string format(const std::string& source);

    std::vector<Zone> parse_zones(const std::string& source);
    std::vector<Record> parse_records(const std::string& source,
                                      const std::string& origin);

    void register_extern_function(const std::string& name,
                                  std::function<std::string(const std::vector<std::string>&)> func);

    void set_error_callback(EmbedErrorCallback callback);
    void set_output_callback(EmbedCallback callback);

    bool has_errors() const;
    std::vector<std::string> errors() const;

    Engine& engine();

private:
    std::unique_ptr<Engine> engine_;
    EmbedErrorCallback error_callback_;
    EmbedCallback output_callback_;
    std::vector<std::string> error_log_;
    bool initialized_;
};

} // namespace dense

#endif // DENSE_EMBEDDING_H
