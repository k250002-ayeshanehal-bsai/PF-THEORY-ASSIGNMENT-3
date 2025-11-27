#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define initcapacity 4      
#define Readingchunk 128     

typedef struct {
    char **lines;
    size_t size;
    size_t capacity;
} Buffer;

static void alloc_fail(const char *msg) {
    fprintf(stderr, "Memory error: %s\n", msg);
    exit(EXIT_FAILURE);
}

void initBuffer(Buffer *buf) {
    buf->size = 0;
    buf->capacity = initcapacity;   
    buf->lines = malloc(buf->capacity * sizeof(char*));
    if (!buf->lines) alloc_fail("malloc lines array");
}

void ensureCapacity(Buffer *buf, size_t minCapacity) {
    if (buf->capacity >= minCapacity) return;
    size_t newCap = buf->capacity ? buf->capacity : 1;
    while (newCap < minCapacity) newCap *= 2;
    char **tmp = realloc(buf->lines, newCap * sizeof(char*));
    if (!tmp) alloc_fail("realloc lines array");
    buf->lines = tmp;
    buf->capacity = newCap;
}

void insertLine(Buffer *buf, size_t index, const char *text) {
    if (index > buf->size) return;
    ensureCapacity(buf, buf->size + 1);
    if (index < buf->size)
        memmove(&buf->lines[index + 1], &buf->lines[index], (buf->size - index) * sizeof(char*));
    size_t len = strlen(text);
    char *copy = malloc(len + 1);
    if (!copy) alloc_fail("malloc for new line");
    memcpy(copy, text, len + 1);
    buf->lines[index] = copy;
    buf->size++;
}

void deleteLine(Buffer *buf, size_t index) {
    if (index >= buf->size) return;
    free(buf->lines[index]);
    if (index + 1 < buf->size)
        memmove(&buf->lines[index], &buf->lines[index + 1], (buf->size - index - 1) * sizeof(char*));
    buf->size--;
}

void printAllLines(const Buffer *buf) {
    for (size_t i = 0; i < buf->size; ++i)
        printf("%4zu: %s\n", i + 1, buf->lines[i]);
}

void shrinkToFit(Buffer *buf) {
    if (buf->capacity == buf->size) return;
    char **tmp = realloc(buf->lines, buf->size * sizeof(char*));
    if (!tmp) alloc_fail("realloc shrinkToFit");
    buf->lines = tmp;
    buf->capacity = buf->size;
}

void freeAll(Buffer *buf) {
    for (size_t i = 0; i < buf->size; ++i) free(buf->lines[i]);
    free(buf->lines);
    buf->lines = NULL;
    buf->size = buf->capacity = 0;
}

char *readLineDynamic(FILE *f) {
    if (!f) return NULL;
    size_t cap = Readingchunk;   
    size_t len = 0;
    char *buf = malloc(cap);
    if (!buf) alloc_fail("malloc readLineDynamic");
    int ch;
    while ((ch = fgetc(f)) != EOF) {
        if (ch == '\n') break;
        if (len + 1 >= cap) {
            char *tmp = realloc(buf, cap * 2);
            if (!tmp) { free(buf); alloc_fail("realloc readLineDynamic"); }
            buf = tmp;
            cap *= 2;
        }
        buf[len++] = (char)ch;
    }
    if (len == 0 && ch == EOF) { free(buf); return NULL; }
    buf[len] = '\0';
    return realloc(buf, len + 1); 
}

int saveToFile(const Buffer *buf, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return -1;
    for (size_t i = 0; i < buf->size; ++i) fprintf(f, "%s\n", buf->lines[i]);
    fclose(f);
    return 0;
}

int loadFromFile(Buffer *buf, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return -1;
    for (size_t i = 0; i < buf->size; ++i) free(buf->lines[i]);
    buf->size = 0;
    char *line;
    while ((line = readLineDynamic(f)) != NULL) buf->lines[buf->size++] = line;
    fclose(f);
    return 0;
}

