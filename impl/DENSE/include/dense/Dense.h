#ifndef DENSE_PUBLIC_API_H
#define DENSE_PUBLIC_API_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>

#ifdef _WIN32
#  ifdef DENSE_BUILDING
#    define DENSE_API __declspec(dllexport)
#  else
#    define DENSE_API __declspec(dllimport)
#  endif
#else
#  define DENSE_API __attribute__((visibility("default")))
#endif

#define DENSE_API_VERSION 1

typedef struct DenseEngine DenseEngine;
typedef struct DenseZone DenseZone;
typedef struct DenseRecord DenseRecord;
typedef struct DenseConfig DenseConfig;

typedef enum {
    DENSE_OK = 0,
    DENSE_ERR_INVALID_ARG = -1,
    DENSE_ERR_PARSE = -2,
    DENSE_ERR_VALIDATE = -3,
    DENSE_ERR_COMPILE = -4,
    DENSE_ERR_IO = -5,
    DENSE_ERR_PLUGIN = -6,
    DENSE_ERR_EXTENSION = -7,
    DENSE_ERR_RUNTIME = -8,
    DENSE_ERR_OOM = -9,
} DenseStatus;

DENSE_API const char* dense_version(void);
DENSE_API uint32_t dense_api_version(void);
DENSE_API const char* dense_status_string(DenseStatus status);

DENSE_API DenseConfig* dense_config_create(void);
DENSE_API DenseConfig* dense_config_load(const char* path);
DENSE_API void dense_config_destroy(DenseConfig* config);
DENSE_API DenseStatus dense_config_set(DenseConfig* config, const char* key, const char* value);
DENSE_API const char* dense_config_get(const DenseConfig* config, const char* key);

DENSE_API DenseEngine* dense_engine_create(const DenseConfig* config);
DENSE_API void dense_engine_destroy(DenseEngine* engine);
DENSE_API DenseStatus dense_engine_initialize(DenseEngine* engine);
DENSE_API DenseStatus dense_engine_start(DenseEngine* engine);
DENSE_API DenseStatus dense_engine_stop(DenseEngine* engine);
DENSE_API DenseStatus dense_engine_reload(DenseEngine* engine);

DENSE_API DenseStatus dense_compile(DenseEngine* engine, const char* input_path,
                                    const char* output_path);
DENSE_API DenseStatus dense_compile_string(DenseEngine* engine, const char* source,
                                           char** output, size_t* output_len);
DENSE_API DenseStatus dense_validate(DenseEngine* engine, const char* path);
DENSE_API DenseStatus dense_validate_string(DenseEngine* engine, const char* source);
DENSE_API DenseStatus dense_format(DenseEngine* engine, const char* source,
                                   char** output, size_t* output_len);

DENSE_API DenseStatus dense_load_zone(DenseEngine* engine, const char* path);
DENSE_API DenseZone* dense_get_zone(DenseEngine* engine, const char* origin);
DENSE_API size_t dense_zone_count(const DenseEngine* engine);
DENSE_API void dense_zone_destroy(DenseZone* zone);

DENSE_API const char* dense_zone_origin(const DenseZone* zone);
DENSE_API size_t dense_zone_record_count(const DenseZone* zone);
DENSE_API DenseRecord* dense_zone_get_records(const DenseZone* zone, const char* name,
                                               const char* type, size_t* count);
DENSE_API void dense_records_destroy(DenseRecord* records, size_t count);

DENSE_API const char* dense_record_name(const DenseRecord* record);
DENSE_API const char* dense_record_type(const DenseRecord* record);
DENSE_API uint32_t dense_record_ttl(const DenseRecord* record);
DENSE_API const char* dense_record_data(const DenseRecord* record);

DENSE_API DenseStatus dense_load_plugin(DenseEngine* engine, const char* path);
DENSE_API DenseStatus dense_unload_plugin(DenseEngine* engine, const char* name);

DENSE_API DenseStatus dense_load_extension(DenseEngine* engine, const char* path);
DENSE_API DenseStatus dense_unload_extension(DenseEngine* engine, const char* name);

typedef void (*DenseErrorCallback)(const char* message, int line, int column, void* userdata);
DENSE_API void dense_set_error_callback(DenseEngine* engine, DenseErrorCallback callback,
                                        void* userdata);

DENSE_API void dense_free_string(char* str);

DENSE_API const char* dense_last_error(const DenseEngine* engine);

#ifdef __cplusplus
}
#endif

#endif // DENSE_PUBLIC_API_H
