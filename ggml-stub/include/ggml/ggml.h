#ifndef GGML_H
#define GGML_H

/* Standard integer types */
#include <stdint.h>

/* Basic types */
typedef int8_t ggml_int8;
typedef int16_t ggml_int16;
typedef int32_t ggml_int32;
typedef int64_t ggml_int64;
typedef uint8_t ggml_uint8;
typedef float ggml_fp32_t;
typedef double ggml_fp16_t;

/* Log level enum (matching llama.h) */
enum ggml_log_level {
    GGML_LOG_ERROR = 0,
    GGML_LOG_WARN,
    GGML_LOG_INFO,
    GGML_LOG_DEBUG,
};

/* Log handler type */
typedef void (*ggml_log_handler)(enum ggml_log_level level, const char *text, void *user_data);

/* Model params */
struct llama_model_params {
    int n_ctx;
    int n_batch;
};

struct llama_model_params llama_model_default_params(void);

/* Opaque model type */
typedef struct llama_model llama_model;

/* Opaque context type */
typedef struct llama_context llama_context;

/* Model loading - stub implementation */
void *llama_load_model_from_file(const char *path, struct llama_model_params params);

/* Model operations */
void llama_free_model(void *model);

/* Context operations */
int llama_tokenize(void *model, const char *text, int add_bos);
int llama_sample_top_k(void *ctx, int n_past, int top_k, float top_p);
void llama_free_context(void *ctx);

/* Context params */
struct llama_context_params {
    int n_ctx;
    int n_threads;
    int n_batch;
    int logits_all;
};

struct llama_context_params llama_context_default_params(void);

/* New context with model */
void *llama_new_context_with_model(void *model, struct llama_context_params params);

/* Log set - register log handler */
void llama_log_set(void (*handler)(enum ggml_log_level level, const char *text, void *user_data), void *user_data);

#endif /* GGML_H */
