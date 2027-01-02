/*
 * llama_main.c - minimal LLM inference entry point
 * part of signal-lab-146
 *
 * Copyright (c) 2026 Alan Vo
 *
 * SPDX-License-Identifier: MIT
 */

#include "llama.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* Minimal log handler to avoid spam */
static void handle_log(enum ggml_log_level level, const char *text, void *user_data) {
    (void)level; (void)user_data;
    /* suppress default output for clean demo */
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <model.gguf> <prompt>\n", argv[0]);
        return 1;
    }

    /* Handle --version flag */
    if (argc == 2 && strcmp(argv[1], "--version") == 0) {
        FILE *f = fopen("VERSION", "r");
        if (f) {
            int c;
            while ((c = fgetc(f)) != EOF) putchar(c);
            fclose(f);
            putchar('\n');
        } else {
            fprintf(stderr, "version 1.2.0 (VERSION file not found)\n");
        }
        return 0;
    }

    /* Redirect log to our handler */
    llama_log_set(handle_log, 0);

    const char *model_path = argv[1];
    const char *prompt = argv[2];

    /* Default model params */
    struct llama_model_params params = llama_model_default_params();
    params.n_ctx = 512;        /* context window */
    params.n_batch = 512;      /* batch size */

    struct llama_model *model = llama_load_model_from_file(model_path, params);
    if (!model) {
        fprintf(stderr, "error: failed to load model %s\n", model_path);
        return 1;
    }

    struct llama_context_params ctx_params = llama_context_default_params();
    ctx_params.n_ctx = 512;
    ctx_params.n_threads = 1;
    ctx_params.n_batch = 512;
    ctx_params.logits_all = 0;

    struct llama_context *ctx = llama_new_context_with_model(model, ctx_params);
    if (!ctx) {
        fprintf(stderr, "error: failed to create context\n");
        llama_free_model(model);
        return 1;
    }

    /* Tokenize prompt - add_bos=1 for beginning-of-sentence */
    int n_prompt = llama_tokenize(model, prompt, 1);

    /* Simple generation - sample next token */
    int n_past = 0;
    int token = llama_sample_top_k(ctx, n_past, 40, 1.0f);

    printf("sampled token id: %d\n", token);

    llama_free_context(ctx);
    llama_free_model(model);

    return 0;
}
