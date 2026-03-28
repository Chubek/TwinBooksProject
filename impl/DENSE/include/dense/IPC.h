#ifndef DENSE_PUBLIC_IPC_H
#define DENSE_PUBLIC_IPC_H

#ifdef __cplusplus
extern "C" {
#endif

#include "Dense.h"

typedef struct DenseIPCClient DenseIPCClient;

typedef void (*DenseIPCNotifyCallback)(const char* method, const char* params_json,
                                       void* userdata);

DENSE_API DenseIPCClient* dense_ipc_connect(const char* socket_path);
DENSE_API void dense_ipc_disconnect(DenseIPCClient* client);
DENSE_API int dense_ipc_is_connected(const DenseIPCClient* client);

DENSE_API DenseStatus dense_ipc_send(DenseIPCClient* client, const char* method,
                                     const char* params_json, char** response_json,
                                     size_t* response_len);

DENSE_API DenseStatus dense_ipc_notify(DenseIPCClient* client, const char* method,
                                       const char* params_json);

DENSE_API void dense_ipc_set_notification_callback(DenseIPCClient* client,
                                                    DenseIPCNotifyCallback callback,
                                                    void* userdata);

DENSE_API DenseStatus dense_ipc_reload(DenseIPCClient* client);
DENSE_API DenseStatus dense_ipc_stop(DenseIPCClient* client);

DENSE_API DenseStatus dense_ipc_get_stats(DenseIPCClient* client, char** stats_json,
                                           size_t* stats_len);

DENSE_API DenseStatus dense_ipc_get_zones(DenseIPCClient* client, char** zones_json,
                                           size_t* zones_len);

DENSE_API DenseStatus dense_ipc_flush_cache(DenseIPCClient* client);

DENSE_API DenseStatus dense_ipc_load_zone(DenseIPCClient* client, const char* path);
DENSE_API DenseStatus dense_ipc_remove_zone(DenseIPCClient* client, const char* origin);

DENSE_API DenseStatus dense_ipc_load_plugin(DenseIPCClient* client, const char* path);
DENSE_API DenseStatus dense_ipc_unload_plugin(DenseIPCClient* client, const char* name);

DENSE_API void dense_ipc_free_response(char* response);

#ifdef __cplusplus
}
#endif

#endif // DENSE_PUBLIC_IPC_H
