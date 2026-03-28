#ifndef DENSE_MODULE_H
#define DENSE_MODULE_H

#include "AST.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace dense {

struct ModuleExport {
    std::string name;
    NodeKind kind;
    ASTNodePtr node;
};

class Module {
public:
    Module(const std::string& name, const std::string& path);
    ~Module();

    const std::string& name() const;
    const std::string& path() const;
    const Program& program() const;

    bool load();
    bool is_loaded() const;

    std::vector<ModuleExport> exports() const;
    ASTNodePtr resolve_export(const std::string& name) const;
    bool has_export(const std::string& name) const;

    const std::vector<std::string>& dependencies() const;

private:
    std::string name_;
    std::string path_;
    Program program_;
    bool loaded_;
    std::vector<ModuleExport> exports_;
    std::vector<std::string> dependencies_;
};

class ModuleGraph {
public:
    void add_module(std::shared_ptr<Module> module);
    std::shared_ptr<Module> find(const std::string& name) const;

    std::vector<std::shared_ptr<Module>> topological_order() const;
    bool has_cycles() const;

private:
    std::unordered_map<std::string, std::shared_ptr<Module>> modules_;
};

} // namespace dense

#endif // DENSE_MODULE_H
