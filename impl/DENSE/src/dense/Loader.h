#ifndef DENSE_LOADER_H
#define DENSE_LOADER_H

#include "AST.h"
#include "Module.h"

#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

namespace dense {

struct LoadError {
    std::string message;
    std::string path;
};

class Loader {
public:
    Loader();
    ~Loader();

    Program load_file(const std::string& path);
    Program load_string(const std::string& source, const std::string& filename = "<string>");

    std::shared_ptr<Module> load_module(const std::string& path);
    std::shared_ptr<Module> load_import(const std::string& import_path,
                                        const std::string& relative_to);

    void add_search_path(const std::string& path);
    void set_search_paths(const std::vector<std::string>& paths);

    bool has_errors() const;
    const std::vector<LoadError>& errors() const;

    ModuleGraph& module_graph();
    const ModuleGraph& module_graph() const;

private:
    std::string resolve_path(const std::string& import_path,
                             const std::string& relative_to) const;
    std::string read_file(const std::string& path) const;
    void validate_import_path(const std::string& path) const;

    std::vector<std::string> search_paths_;
    std::unordered_set<std::string> loaded_files_;
    ModuleGraph module_graph_;
    std::vector<LoadError> errors_;
};

} // namespace dense

#endif // DENSE_LOADER_H
