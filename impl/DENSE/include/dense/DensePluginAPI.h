#ifndef DENSE_PLUGIN_API_H
#define DENSE_PLUGIN_API_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Dense.h"

#define DENSE_PLUGIN_API_VERSION 1

typedef struct DensePluginContext DensePluginContext;
typedef struct DenseQuery DenseQuery;
typedef struct DenseResponse DenseResponse;

typedef struct {
    const char* name;
    const char* version;
    const char* author;
    const char* description;
    uint32_t api_version;
} DensePluginInfo;

typedef struct {
    DensePluginInfo (*get_info)(void);
    DenseStatus (*initialize)(DensePluginContext* ctx, int argc, const char* const* argv);
    void (*shutdown)(DensePluginContext* ctx);
    DenseStatus (*on_query)(DensePluginContext* ctx, const DenseQuery* query,
                            DenseResponse* response);
    void (*on_response)(DensePluginContext* ctx, const DenseQuery* query,
                        DenseResponse* response);
    void (*on_zone_update)(DensePluginContext* ctx, const char* zone_name);
    void (*on_reload)(DensePluginContext* ctx);
} DensePluginVTable;

DENSE_API const char* dense_query_client_addr(const DenseQuery* query);
DENSE_API uint16_t dense_query_client_port(const DenseQuery* query);
DENSE_API uint16_t dense_query_id(const DenseQuery* query);
DENSE_API size_t dense_query_question_count(const DenseQuery* query);
DENSE_API const char* dense_query_question_name(const DenseQuery* query, size_t index);
DENSE_API const char* dense_query_question_type(const DenseQuery* query, size_t index);

DENSE_API void dense_response_set_rcode(DenseResponse* response, uint8_t rcode);
DENSE_API DenseStatus dense_response_add_answer(DenseResponse* response, const char* name,
                                                 const char* type, uint32_t ttl,
                                                 const char* data);
DENSE_API DenseStatus dense_response_add_authority(DenseResponse* response, const char* name,
                                                    const char* type, uint32_t ttl,
                                                    const char* data);
DENSE_API DenseStatus dense_response_add_additional(DenseResponse* response, const char* name,
                                                     const char* type, uint32_t ttl,
                                                     const char* data);

DENSE_API void dense_plugin_log(DensePluginContext* ctx, const char* level, const char* message);

DENSE_API DenseStatus dense_plugin_get_config(DensePluginContext* ctx, const char* key,
                                               char** value);

DENSE_API DenseStatus dense_plugin_zone_lookup(DensePluginContext* ctx, const char* zone,
                                                const char* name, const char* type,
                                                DenseRecord** records, size_t* count);

DENSE_API DenseStatus dense_plugin_cache_get(DensePluginContext* ctx, const char* name,
                                              const char* type, DenseRecord** records,
                                              size_t* count);
DENSE_API DenseStatus dense_plugin_cache_put(DensePluginContext* ctx, const char* name,
                                              const char* type, uint32_t ttl,
                                              const DenseRecord* records, size_t count);
DENSE_API DenseStatus dense_plugin_cache_invalidate(DensePluginContext* ctx, const char* name,
                                                     const char* type);

#define DENSE_PLUGIN_EXPORT(vtable_var)                                      \
    DENSE_API const DensePluginVTable* dense_plugin_entry(void) {            \
        return &(vtable_var);                                                \
    }

typedef const DensePluginVTable* (*DensePluginEntryFunc)(void);

#ifdef __cplusplus
}
#endif

#endif // DENSE_PLUGIN_API_H
