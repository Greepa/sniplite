/* Included by the native CLI in editions that ship the local MCP server. */
#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char *image;
    size_t size;
    char json[65536];
} mcp_result_t;

extern size_t snip_mcp_config(const char *, char *, size_t);
extern bool snip_mcp_line(const char *, size_t, int);

bool snip_mcp_write(const char *text, size_t n) {
    return fwrite(text, 1, n, stdout) == n;
}

static int mcp_serve(const char *exe, int mode) {
    if (mode) return snip_mcp_line(exe, strlen(exe), mode) && !fflush(stdout) ? 0 : 1;
    const size_t limit = 65536;
    char *line = malloc(limit + 1);
    if (!line) return 1;
    int code = 0;
    while (fgets(line, (int)limit + 1, stdin)) {
        size_t n = strlen(line);
        if (n && line[n-1] != '\n' && !feof(stdin)) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            n = 0;
        }
#ifdef __OBJC__
        @autoreleasepool {
#endif
        if (!snip_mcp_line(line, n, 0) || fflush(stdout)) { code = 1; break; }
#ifdef __OBJC__
        }
#endif
    }
    free(line);
    return ferror(stdin) ? 1 : code;
}

static bool mcp_png(mcp_result_t *out, FILE *f) {
    if (!f) return false;
    const char *message = "Could not read PNG";
    if (!fseek(f, 0, SEEK_END)) {
        long size = ftell(f);
        if (size > 32 * 1024 * 1024) message = "Image too large. Supply out or a smaller rect.";
        else if (size > 8 && !fseek(f, 0, SEEK_SET)) {
            out->image = malloc((size_t)size);
            if (out->image && fread(out->image, 1, size, f) == (size_t)size &&
                !memcmp(out->image,"\x89PNG\r\n\x1a\n",8)) out->size = (size_t)size;
        }
    }
    fclose(f);
    strcpy(out->json,out->size ? "Screenshot" : message);
    return out->size != 0;
}
