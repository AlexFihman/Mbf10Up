#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>

#define MAX_TEMP_FILES 1024
#define CHUNK_SIZE_BYTES (100 * 1024 * 1024)  // 100 MB
#define TEMP_FILE_TEMPLATE "chunk_%04d.bin"

typedef struct {
    short* data;
    size_t count;
    size_t capacity;
} RecordBuffer;

typedef struct {
    FILE* file;
    short* record;
    int valid;
    size_t record_size_bytes;
} InputFile;

// Compare function for qsort
int compare_records(const void* a, const void* b, void* record_size_bytes_ptr) {
    size_t size = *(size_t*)record_size_bytes_ptr;
    return memcmp(a, b, size);
}

// Compare wrapper
int compare_wrapper(const void* a, const void* b) {
    extern size_t g_record_size_bytes;
    return memcmp(a, b, g_record_size_bytes);
}

// Read one record
int read_record(FILE* f, short* buffer, size_t record_size_shorts) {
    return fread(buffer, sizeof(short), record_size_shorts, f) == record_size_shorts;
}

// Write one record
void write_record(FILE* f, const short* buffer, size_t record_size_shorts) {
    fwrite(buffer, sizeof(short), record_size_shorts, f);
}

size_t g_record_size_bytes = 0;

// Phase 1: Read chunks, sort, save to temp files
int phase1_chunk_sort(const char* input_file, size_t record_size_shorts, char temp_filenames[MAX_TEMP_FILES][64]) {
    FILE* in = fopen(input_file, "rb");
    if (!in) {
        perror("Open input");
        return -1;
    }

    size_t record_size_bytes = record_size_shorts * sizeof(short);
    g_record_size_bytes = record_size_bytes;

    size_t max_records = CHUNK_SIZE_BYTES / record_size_bytes;
    short* buffer = malloc(max_records * record_size_bytes);
    if (!buffer) {
        perror("malloc");
        fclose(in);
        return -1;
    }

    int chunk_count = 0;
    size_t read;
    while ((read = fread(buffer, record_size_bytes, max_records, in)) > 0) {
        qsort(buffer, read, record_size_bytes, compare_wrapper);

        // Remove duplicates in-place
        size_t unique = 1;
        for (size_t i = 1; i < read; i++) {
            if (memcmp(buffer + i * record_size_shorts,
                       buffer + (unique - 1) * record_size_shorts, record_size_bytes) != 0) {
                memcpy(buffer + unique * record_size_shorts,
                       buffer + i * record_size_shorts, record_size_bytes);
                unique++;
            }
        }

        snprintf(temp_filenames[chunk_count], 64, TEMP_FILE_TEMPLATE, chunk_count);
        FILE* out = fopen(temp_filenames[chunk_count], "wb");
        if (!out) {
            perror("Open temp file");
            fclose(in);
            free(buffer);
            return -1;
        }
        fwrite(buffer, record_size_bytes, unique, out);
        fclose(out);
        chunk_count++;
        if (chunk_count >= MAX_TEMP_FILES) {
            fprintf(stderr, "Too many chunks\n");
            fclose(in);
            free(buffer);
            return -1;
        }
    }

    fclose(in);
    free(buffer);
    return chunk_count;
}

// Phase 2: N-way merge
int phase2_merge(const char* output_file, char temp_filenames[MAX_TEMP_FILES][64], int chunk_count, size_t record_size_shorts) {
    size_t record_size_bytes = record_size_shorts * sizeof(short);
    g_record_size_bytes = record_size_bytes;

    InputFile* inputs = calloc(chunk_count, sizeof(InputFile));
    short* min_record = malloc(record_size_bytes);
    short* last_written = malloc(record_size_bytes);
    int last_written_valid = 0;

    for (int i = 0; i < chunk_count; i++) {
        inputs[i].file = fopen(temp_filenames[i], "rb");
        inputs[i].record = malloc(record_size_bytes);
        inputs[i].record_size_bytes = record_size_bytes;
        inputs[i].valid = read_record(inputs[i].file, inputs[i].record, record_size_shorts);
    }

    FILE* out = fopen(output_file, "wb");
    if (!out) {
        perror("Open output");
        return -1;
    }

    while (1) {
        int min_idx = -1;
        for (int i = 0; i < chunk_count; i++) {
            if (!inputs[i].valid) continue;
            if (min_idx == -1 ||
                compare_wrapper(inputs[i].record, inputs[min_idx].record) < 0) {
                min_idx = i;
            }
        }
        if (min_idx == -1) break;

        if (!last_written_valid ||
            memcmp(inputs[min_idx].record, last_written, record_size_bytes) != 0) {
            write_record(out, inputs[min_idx].record, record_size_shorts);
            memcpy(last_written, inputs[min_idx].record, record_size_bytes);
            last_written_valid = 1;
        }

        inputs[min_idx].valid = read_record(inputs[min_idx].file, inputs[min_idx].record, record_size_shorts);
    }

    for (int i = 0; i < chunk_count; i++) {
        fclose(inputs[i].file);
        free(inputs[i].record);
        remove(temp_filenames[i]);  // Delete temp file
    }

    fclose(out);
    free(inputs);
    free(min_record);
    free(last_written);
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input_file> <output_file> <record_size_in_shorts>\n", argv[0]);
        return 1;
    }

    const char* input_file = argv[1];
    const char* output_file = argv[2];
    int record_size_shorts = atoi(argv[3]);

    if (record_size_shorts <= 0 || record_size_shorts > 1024) {
        fprintf(stderr, "Invalid record size\n");
        return 1;
    }

    char temp_filenames[MAX_TEMP_FILES][64];
    int chunk_count = phase1_chunk_sort(input_file, record_size_shorts, temp_filenames);
    if (chunk_count < 0) return 1;

    if (phase2_merge(output_file, temp_filenames, chunk_count, record_size_shorts) != 0)
        return 1;

    printf("External sort complete: %d chunks merged into '%s'\n", chunk_count, output_file);
    return 0;
}
