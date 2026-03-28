#ifndef DENSE_EXTENSION_H
#define DENSE_EXTENSION_H

#include "AST.h"
#include "Record.h"

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace dense {

struct ExtensionInfo {
    std::string name;
    std::string version;
    std::string author;
    std::string description;
    uint32_t api_version;
};

using ExternFunction = std::function<std::string(const std::vector<std::string>&)>;

class Extension {
public:
    virtual ~Extension() = default;

    virtual ExtensionInfo info() const = 0;
    virtual bool initialize() = 0;
    virtual void shutdown() = 0;

    virtual std::vector<std::string> provided_functions() const;
    virtual std::vector<RecordType> provided_record_types() const;

    virtual bool has_function(const std::string& name) const;
    virtual ExternFunction get_function(const std::string& name) const;

    virtual bool validate_custom_record(const Record& record) const;
    virtual std::string compile_custom_record(const Record& record) const;

    bool is_initialized() const;

protected:
    bool initialized_ = false;
    std::unordered_map<std::string, ExternFunction> functions_;
};

class ExtensionHandle {
public:
    ExtensionHandle(const std::string& path);
    ~ExtensionHandle();

    ExtensionHandle(const ExtensionHandle&) = delete;
    ExtensionHandle& operator=(const ExtensionHandle&) = delete;

    bool load();
    void unload();
    bool is_loaded() const;

    Extension* extension() const;
    const std::string& path() const;

private:
    std::string path_;
    void* dl_handle_;
    std::unique_ptr<Extension> extension_;
};

} // namespace dense

#endif // DENSE_EXTENSION_H
