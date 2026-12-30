#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "json.h"
#include "context.h"

static int has_suffix(const char *text, const char *suffix) {
    size_t text_length = strlen(text);
    size_t suffix_length = strlen(suffix);
    return text_length >= suffix_length &&
        strcmp(text + text_length - suffix_length, suffix) == 0;
}

static char *read_file(const char *path, size_t *length) {
    FILE *file = fopen(path, "rb");
    long size;
    char *data;
    if (file == NULL) return NULL;
    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return NULL;
    }
    size = ftell(file);
    if (size < 0 || fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return NULL;
    }
    data = (char *)malloc((size_t)size + 1);
    if (data == NULL) {
        fclose(file);
        return NULL;
    }
    if (fread(data, 1, (size_t)size, file) != (size_t)size) {
        free(data);
        fclose(file);
        return NULL;
    }
    data[size] = '\0';
    fclose(file);
    *length = (size_t)size;
    return data;
}

static double elapsed_microseconds(clock_t start, clock_t end) {
    return (double)(end - start) * 1000000.0 / (double)CLOCKS_PER_SEC;
}

static void conformance_case(const char *checker_dir, const char *name) {
    char path[4096];
    size_t length;
    char *data;
    Context context;
    clock_t start;
    clock_t end;
    int expected_valid = strncmp(name, "pass", 4) == 0;
    int actual_valid;

    snprintf(path, sizeof(path), "%s/%s", checker_dir, name);
    data = read_file(path, &length);
    if (data == NULL) {
        fprintf(stderr, "could not read %s\n", path);
        exit(1);
    }

    start = clock();
    actual_valid = json_lex_validate(data, length);
    if (actual_valid) {
        actual_valid = context_parse_json(&context, data, length);
    }
    end = clock();

    printf("conformance,%s,%s,%s,%.3f\n",
        name,
        expected_valid ? "valid" : "invalid",
        actual_valid ? "valid" : "invalid",
        elapsed_microseconds(start, end));
    free(data);
}

static void lexical_case(const char *root, const char *name) {
    char path[4096];
    size_t length;
    char *data;
    clock_t start;
    clock_t end;
    int actual_valid = 0;
    int iteration;

    snprintf(path, sizeof(path), "%s/data/%s", root, name);
    data = read_file(path, &length);
    if (data == NULL) {
        fprintf(stderr, "could not read %s\n", path);
        exit(1);
    }

    start = clock();
    for (iteration = 0; iteration < 3; ++iteration) {
        actual_valid = json_lex_validate(data, length);
    }
    end = clock();

    printf("lexical,%s,valid,%s,%.3f\n",
        name,
        actual_valid ? "valid" : "invalid",
        elapsed_microseconds(start, end) / 3.0);
    free(data);
}

int main(int argc, char **argv) {
    const char *root = argc > 1 ? argv[1] : ".";
    char checker_dir[4096];
    struct dirent **entries;
    int count;
    int index;

    snprintf(checker_dir, sizeof(checker_dir), "%s/data/jsonchecker", root);
    printf("suite,case,expected,actual,elapsed_us\n");
    count = scandir(checker_dir, &entries, NULL, alphasort);
    if (count < 0) {
        fprintf(stderr, "could not scan %s\n", checker_dir);
        return 1;
    }

    for (index = 0; index < count; ++index) {
        const char *name = entries[index]->d_name;
        if (has_suffix(name, ".json") && !has_suffix(name, "_EXCLUDE.json")) {
            conformance_case(checker_dir, name);
        }
        free(entries[index]);
    }
    free(entries);

    lexical_case(root, "canada.json");
    lexical_case(root, "citm_catalog.json");
    lexical_case(root, "twitter.json");
    return 0;
}
