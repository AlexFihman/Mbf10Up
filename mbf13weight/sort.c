#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

// Comparator for qsort
int compare_records(const void* a, const void* b, void* size_ptr) {
    size_t size = *(size_t*)size_ptr;
    return memcmp(a, b, size);
}

// Check if two records are equal
int equal_records(const void* a, const void* b, size_t size) {
    return memcmp(a, b, size) == 0;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input_file> <output_file> <record_size_in_shorts>\n", argv[0]);
        return 1;
    }

    const char* input_file = argv[1];
    const char* output_file = argv[2];
    int record_size_shorts = atoi(argv[3]);

    if (record_size_shorts <= 0) {
        fprintf(stderr, "Invalid record size: must be a positive integer.\n");
        return 1;
    }

    size_t record_size_bytes = record_size_shorts * sizeof(short);

    FILE* in = fopen(input_file, "rb");
    if (!in) {
        perror("Failed to open input file");
        return 1;
    }

    // Get file size
    fseek(in, 0, SEEK_END);
    long filesize = ftell(in);
    rewind(in);

    if (filesize % record_size_bytes != 0) {
        fprintf(stderr, "File size is not a multiple of the record size\n");
        fclose(in);
        return 1;
    }

    size_t num_records = filesize / record_size_bytes;
    void* buffer = malloc(filesize);
    if (!buffer) {
        perror("Memory allocation failed");
        fclose(in);
        return 1;
    }

    if (fread(buffer, record_size_bytes, num_records, in) != num_records) {
        perror("Failed to read records");
        free(buffer);
        fclose(in);
        return 1;
    }
    fclose(in);

    // Sort with qsort_r if available, fallback to wrapper
    #ifdef _GNU_SOURCE
    qsort_r(buffer, num_records, record_size_bytes, compare_records, &record_size_bytes);
    #else
    // Fallback: define a wrapper using global variable
    size_t g_record_size;
    int wrapper_compare(const void* a, const void* b) {
        return memcmp(a, b, g_record_size);
    }
    g_record_size = record_size_bytes;
    qsort(buffer, num_records, record_size_bytes, wrapper_compare);
    #endif

    // Write unique records
    FILE* out = fopen(output_file, "wb");
    if (!out) {
        perror("Failed to open output file");
        free(buffer);
        return 1;
    }

    char* current = (char*)buffer;
    char* next;
    size_t unique_count = 0;

    for (size_t i = 0; i < num_records; i++) {
        next = current + record_size_bytes;
        if (i == 0 || !equal_records(current, current - record_size_bytes, record_size_bytes)) {
            fwrite(current, 1, record_size_bytes, out);
            unique_count++;
        }
        current = next;
    }

    printf("Processed %zu records, wrote %zu unique records to '%s'\n", num_records, unique_count, output_file);

    fclose(out);
    free(buffer);
    return 0;
}
