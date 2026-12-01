#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void usage(void) {
    fprintf(stdout, "usage: main <input>\n");
}

typedef struct {
    int number;
    size_t count;
} entry;

int find_most_common(entry entries[], size_t n, int ignored[],
                     size_t ignored_count) {
    size_t max = 0;
    int most_common_number = 0;

    for (size_t i = 0; i < n; i++) {
        bool ignore = false;
        entry e = entries[i];

        for (size_t j = 0; j < ignored_count; j++) {
            if (e.number == ignored[j]) {
                ignore = true;
                break;
            }
        }

        if (ignore) {
            continue;
        }

        if (max < e.count) {
            max = e.count;
            most_common_number = e.number;
        }
    }

    return most_common_number;
}

int find_least_common(entry entries[], size_t n, int ignored[],
                      size_t ignored_count) {
    size_t min = SIZE_MAX;
    int least_common_number = 0;

    for (size_t i = 0; i < n; i++) {
        bool ignore = false;
        entry e = entries[i];

        for (size_t j = 0; j < ignored_count; j++) {
            if (e.number == ignored[j]) {
                ignore = true;
                break;
            }
        }

        if (ignore || e.number == 0) {
            continue;
        }

        if (min > e.count) {
            min = e.count;
            least_common_number = e.number;
        }
    }

    return least_common_number;
}

int create_entries(int input[], size_t n, entry **entries) {

    *entries = (entry *)malloc(sizeof(entry) * n);
    if (*entries == NULL) {
        fprintf(stderr, "failed to allocate buffer for entries\n");
        return -1;
    }
    memset(*entries, 0, sizeof(entry) * n);

    for (size_t i = 0; i < n; i++) {
        bool found = false;
        size_t j = 0;
        for (; j < n; j++) {
            if ((*entries)[j].number == input[i]) {
                (*entries)[j].count++;
                found = true;
                break;
            }

            if ((*entries)[j].number == 0) {
                break;
            }
        }
        if (found) {
            continue;
        }

        (*entries)[j].number = input[i];
        (*entries)[j].count++;
    }

#ifdef DEBUG
    for (size_t i = 0; i < n; i++) {
        if ((*entries)[i].number == 0) {
            break;
        }

        printf("entries[%zu].number = %i\n", i, (*entries)[i].number);
        printf("entries[%zu].count = %zu\n", i, (*entries)[i].count);
    }
#endif

    return 0;
}

int64_t solve_first(int input[], size_t n) {
    entry *entries = NULL;
    int ret = create_entries(input, n, &entries);
    if (ret < 0) {
        fprintf(stderr, "failed to create entries\n");
        return -1;
    }

    size_t to_find = 3;

    int *most_common_numbers = (int *)malloc(sizeof(int) * to_find);
    if (most_common_numbers == NULL) {
        fprintf(stderr, "failed to allocate buffer for most common numbers\n");
        free(entries);
        return -1;
    }

    for (size_t i = 0; i < to_find; i++) {
        int most_common_number =
            find_most_common(entries, n, most_common_numbers, i);
        most_common_numbers[i] = most_common_number;
    }

#ifdef DEBUG
    for (size_t i = 0; i < to_find; i++) {
        printf("%zu. most common number: %i\n", i + 1, most_common_numbers[i]);
    }
#endif

    int64_t product = 1;
    for (size_t i = 0; i < to_find; i++) {
        product *= most_common_numbers[i];
    }

    free(entries);
    free(most_common_numbers);

    return product;
}

int64_t solve_second(int input[], size_t n) {
    entry *entries = NULL;
    int ret = create_entries(input, n, &entries);
    if (ret < 0) {
        fprintf(stderr, "failed to create entries\n");
        return -1;
    }

    size_t to_find = 3;

    int *least_common_numbers = (int *)malloc(sizeof(int) * to_find);
    if (least_common_numbers == NULL) {
        fprintf(stderr, "failed to allocate buffer for least common numbers\n");
        free(entries);
        return -1;
    }

    for (size_t i = 0; i < to_find; i++) {
        int least_common_number =
            find_least_common(entries, n, least_common_numbers, i);
        least_common_numbers[i] = least_common_number;
    }

#ifdef DEBUG
    for (size_t i = 0; i < to_find; i++) {
        printf("%zu. least common number: %i\n", i + 1,
               least_common_numbers[i]);
    }
#endif

    int64_t product = 1;
    for (size_t i = 0; i < to_find; i++) {
        product *= least_common_numbers[i];
    }

    free(entries);
    free(least_common_numbers);

    return product;
}
int parse_input(const char *filename, int **array, size_t *n) {
    FILE *f = fopen(filename, "r");

    char ch = fgetc(f);
    while (ch != EOF) {
        if (ch == '\n') {
            (*n)++;
        }
        ch = fgetc(f);
    }

    int ret = fseek(f, 0, SEEK_SET);
    if (ret < 0) {
        perror("fseek failed");
        return -1;
    }

    *array = (int *)malloc(sizeof(int) * (*n));
    memset(*array, 0, (sizeof(int) * (*n)));

    for (size_t i = 0; i < *n; i++) {
        char buffer[64];
        fgets(buffer, 64, f);
        (*array)[i] = atoi(buffer);
    }

    fclose(f);

    return 0;
}

int main(int argc, char **argv) {
    argc--;
    argv++;

    if (argc != 1) {
        fprintf(stderr, "bad input\n");
        usage();
        return 1;
    }

    int *array = NULL;
    size_t n = 0;

    int ret = parse_input(argv[0], &array, &n);
    if (ret < 0) {
        fprintf(stderr, "failed to parse input\n");
        return 1;
    }

    int64_t solution = solve_first(array, n);
    if (solution < 0) {
        fprintf(stderr, "could not find most common number\n");
        return 1;
    }

    printf("solution part one: %zu\n", solution);

    solution = solve_second(array, n);
    if (solution < 0) {
        fprintf(stderr, "could not find most common number\n");
        return 1;
    }

    printf("solution part two: %zu\n", solution);

    return 0;
}
