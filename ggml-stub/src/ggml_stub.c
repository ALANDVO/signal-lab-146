#include "ggml/ggml.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Define struct bodies for opaque types */
struct llama_model {
    int dummy1;  /* placeholder for model data */
    int dummy2;
};

struct llama_context {
    int dummy1;  /* placeholder for context data */
    int dummy2;
};

/* Log handler (internal static, suppressed by default) */
static void default_log_handler(enum ggml_log_level level, const char *text, void *user_data) {
    (void)level; (void)text; (void)user_data;
    /* suppress default output for clean demo */
}

/* Default log set handler pointer */
static ggml_log_handler g_log_handler = default_log_handler;
static void *g_log_user_data = NULL;

/* Default model params */
struct llama_model_params llama_model_default_params(void) {
    struct llama_model_params params;
    params.n_ctx = 512;
    params.n_batch = 512;
    return params;
}

/* Stub model load - returns non-NULL so code can proceed */
void *llama_load_model_from_file(const char *path, struct llama_model_params params) {
    (void)params;
    /* In a real implementation, this would load a .gguf model */
    fprintf(stderr, "ggml stub: model load from %s (not fully implemented)\n", path);
    /* Return a non-NULL opaque pointer so the rest of the code can run */
    struct llama_model *model = (struct llama_model *)malloc(sizeof(struct llama_model));
    if (model) {
        memset(model, 0, sizeof(struct llama_model));
    }
    return model;
}

/* Free model */
void llama_free_model(void *model) {
    if (model) {
        free(model);
    }
}

/* Stub tokenize - returns some token count */
int llama_tokenize(void *model, const char *text, int add_bos) {
    (void)model;
    if (text && *text) {
        /* Simple: return length of text as a stand-in for token count */
        int len = 0;
        while (text[len]) len++;
        return add_bos ? len + 1 : len;
    }
    return 0;
}

/* Stub sample top k - return a token id */
int llama_sample_top_k(void *ctx, int n_past, int top_k, float top_p) {
    (void)ctx; (void)n_past; (void)top_k; (void)top_p;
    /* Return a dummy token ID */
    return 42; /* BOS token typically */
}

/* Free context */
void llama_free_context(void *ctx) {
    if (ctx) {
        free(ctx);
    }
}

/* Context default params */
struct llama_context_params llama_context_default_params(void) {
    struct llama_context_params params;
    params.n_ctx = 512;
    params.n_threads = 1;
    params.n_batch = 512;
    params.logits_all = 0;
    return params;
}

/* New context with model */
void *llama_new_context_with_model(void *model, struct llama_context_params params) {
    (void)params;
    if (model) {
        struct llama_context *ctx = (struct llama_context *)malloc(sizeof(struct llama_context));
        if (ctx) {
            memset(ctx, 0, sizeof(struct llama_context));
        }
        return ctx;
    }
    return NULL;
}

/* Log set - register log handler */
void llama_log_set(void (*handler)(enum ggml_log_level level, const char *text, void *user_data), void *user_data) {
    g_log_handler = handler;
    g_log_user_data = user_data;
}
