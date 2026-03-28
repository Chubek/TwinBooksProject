#ifndef DENSE_EXTENSION_API_H
#define DENSE_EXTENSION_API_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Dense.h"

#define DENSE_EXTENSION_API_VERSION 1

typedef struct DenseExtensionContext DenseExtensionContext;

typedef struct {
    const char* name;
    const char* version;
    const char* author;
    const char* description;
    uint32_t api_version;
} DenseExtensionInfo;

typedef const char* (*DenseExternFunc)(int argc, const char* const* argv);

typedef struct {
    const char* name;
    DenseExternFunc function;
} DenseExternEntry;

typedef struct {
    const char* type_name;
    DenseStatus (*validate)(DenseExtensionContext* ctx, const DenseRecord* record);
    DenseStatus (*compile)(DenseExtensionContext* ctx, const DenseRecord* record,
                           char** output, size_t* output_len);
} DenseCustomRecordType;

typedef struct {
    DenseExtensionInfo (*get_info)(void);
    DenseStatus (*initialize)(DenseExtensionContext* ctx);
    void (*shutdown)(DenseExtensionContext* ctx);

    const DenseExternEntry* (*get_extern_functions)(size_t* count);
    const DenseCustomRecordType* (*get_custom_record_types)(size_t* count);
} DenseExtensionVTable;

DENSE_API void dense_extension_log(DenseExtensionContext* ctx, const char* level,
                                   const char* message);

DENSE_API DenseStatus dense_extension_register_function(DenseExtensionContext* ctx,
                                                         const char* name,
                                                         DenseExternFunc func);

DENSE_API DenseStatus dense_extension_register_record_type(DenseExtensionContext* ctx,
                                                            const DenseCustomRecordType* type);

DENSE_API DenseStatus dense_extension_get_zone(DenseExtensionContext* ctx, const char* origin,
                                                DenseZone** zone);

DENSE_API DenseStatus dense_extension_add_record(DenseExtensionContext* ctx,
                                                  const char* zone_origin,
                                                  const char* name, const char* type,
                                                  uint32_t ttl, const char* data);

DENSE_API const char* dense_extension_resolve_variable(DenseExtensionContext* ctx,
                                                        const char* name);

#define DENSE_EXTENSION_EXPORT(vtable_var)                                        \
    DENSE_API const DenseExtensionVTable* dense_extension_entry(void) {           \
        return &(vtable_var);                                                     \
    }

typedef const DenseExtensionVTable* (*DenseExtensionEntryFunc)(void);

#ifdef __cplusplus
}
#endif

#endif // DENSE_EXTENSION_API_H
