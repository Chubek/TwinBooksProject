#ifndef DENSE_EMBEDDING_API_H
#define DENSE_EMBEDDING_API_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Dense.h"

#define DENSE_EMBEDDING_API_VERSION 1

typedef struct DenseContext DenseContext;

typedef void (*DenseOutputCallback)(const char* output, size_t length, void* userdata);
typedef void (*DenseRecordCallback)(const char* name, const char* type, uint32_t ttl,
                                    const char* data, void* userdata);
typedef const char* (*DenseExternCallback)(int argc, const char* const* argv, void* userdata);

DENSE_API DenseContext* dense_context_create(void);
DENSE_API DenseContext* dense_context_create_with_config(const DenseConfig* config);
DENSE_API void dense_context_destroy(DenseContext* ctx);

DENSE_API DenseStatus dense_context_initialize(DenseContext* ctx);
DENSE_API void dense_context_shutdown(DenseContext* ctx);

DENSE_API DenseStatus dense_context_compile(DenseContext* ctx, const char* source,
                                            char** output, size_t* output_len);
DENSE_API DenseStatus dense_context_compile_file(DenseContext* ctx, const char* input_path,
                                                  const char* output_path);

DENSE_API DenseStatus dense_context_validate(DenseContext* ctx, const char* source);
DENSE_API DenseStatus dense_context_validate_file(DenseContext* ctx, const char* path);

DENSE_API DenseStatus dense_context_format(DenseContext* ctx, const char* source,
                                           char** output, size_t* output_len);

DENSE_API DenseStatus dense_context_parse_zones(DenseContext* ctx, const char* source,
                                                DenseZone*** zones, size_t* count);
DENSE_API void dense_context_free_zones(DenseZone** zones, size_t count);

DENSE_API DenseStatus dense_context_register_extern(DenseContext* ctx, const char* name,
                                                     DenseExternCallback callback,
                                                     void* userdata);

DENSE_API void dense_context_set_error_callback(DenseContext* ctx, DenseErrorCallback callback,
                                                void* userdata);
DENSE_API void dense_context_set_output_callback(DenseContext* ctx, DenseOutputCallback callback,
                                                 void* userdata);
DENSE_API void dense_context_set_record_callback(DenseContext* ctx, DenseRecordCallback callback,
                                                 void* userdata);

DENSE_API DenseStatus dense_context_load_plugin(DenseContext* ctx, const char* path);
DENSE_API DenseStatus dense_context_load_extension(DenseContext* ctx, const char* path);

DENSE_API DenseStatus dense_context_add_search_path(DenseContext* ctx, const char* path);

DENSE_API const char* dense_context_last_error(const DenseContext* ctx);
DENSE_API size_t dense_context_error_count(const DenseContext* ctx);
DENSE_API const char* dense_context_error_at(const DenseContext* ctx, size_t index);

DENSE_API void dense_context_clear_errors(DenseContext* ctx);

#ifdef __cplusplus
}
#endif

#endif // DENSE_EMBEDDING_API_H
