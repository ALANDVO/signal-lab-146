#ifndef LLAMA_H
#define LLAMA_H

enum ggml_log_level {
    GGML_LOG_ERROR = 0,
    GGML_LOG_WARN,
    GGML_LOG_INFO,
    GGML_LOG_DEBUG,
};

typedef void (*ggml_log_handler)(enum ggml_log_level level, const char *text, void *user_data);

void llama_log_set(ggml_log_handler handler, void *user_data);

struct llama_model_params {
    int n_ctx;
    int n_batch;
};

struct llama_model_params llama_model_default_params(void);

void *llama_load_model_from_file(const char *path, struct llama_model_params params);

void llama_free_model(void *model);

struct llama_context_params {
    int n_ctx;
    int n_threads;
    int n_batch;
    int logits_all;
};

struct llama_context_params llama_context_default_params(void);

void *llama_new_context_with_model(void *model, struct llama_context_params params);

void llama_free_context(void *ctx);

int llama_tokenize(void *model, const char *text, int add_bos);

int llama_sample_top_k(void *ctx, int n_past, int top_k, float top_p);

void llama_log_set_v2(ggml_log_handler handler, void *user_data);

#endif /* LLAMA_H */
