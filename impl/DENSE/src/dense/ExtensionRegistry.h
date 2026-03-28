#ifndef DENSE_EXTENSION_REGISTRY_H
#define DENSE_EXTENSION_REGISTRY_H

#include "Extension.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace dense {

class ExtensionRegistry {
public:
    ExtensionRegistry();
    ~ExtensionRegistry();

    ExtensionRegistry(const ExtensionRegistry&) = delete;
    ExtensionRegistry& operator=(const ExtensionRegistry&) = delete;

    bool load_extension(const std::string& path);
    bool unload_extension(const std::string& name);
    void unload_all();

    Extension* find(const std::string& name) const;
    bool has(const std::string& name) const;
    std::vector<ExtensionInfo> list() const;

    ExternFunction resolve_function(const std::string& name) const;
    bool has_function(const std::string& name) const;

    bool validate_custom_record(const Record& record) const;
    std::string compile_custom_record(const Record& record) const;

    void set_extension_directory(const std::string& dir);
    std::string extension_directory() const;
    std::vector<std::string> discover_extensions() const;

private:
    struct LoadedExtension {
        std::unique_ptr<ExtensionHandle> handle;
    };

    std::unordered_map<std::string, LoadedExtension> extensions_;
    std::string extension_directory_;
};

} // namespace dense

#endif // DENSE_EXTENSION_REGISTRY_H
