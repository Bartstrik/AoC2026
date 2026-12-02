#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define VEC_INIT_RESERVE 64

typedef struct {
	uint64_t *values;
	uint64_t size;
	uint64_t reserve;
} uint64_vector;
	
void uint64_vector_init(uint64_vector *vec) {
	vec->values = malloc(VEC_INIT_RESERVE * sizeof(uint64_t));
	vec->reserve = VEC_INIT_RESERVE;
}

void uint64_vector_grow(uint64_vector *vec) {
	vec->reserve *= 2;
	vec->values = realloc(vec->values, vec->reserve * sizeof(uint64_t));
}

void uint64_vector_add(uint64_vector *vec, uint64_t val) {
	if (vec->size >= vec->reserve) uint64_vector_grow(vec);
	vec->values[vec->size++] = val;
}
	

int main(int argc, char **argv) {
	if (argc != 2) {
		printf("Usage: ./main \"input_file\"");
		return -1;
	}

	FILE *f = fopen(argv[1], "r");
	if (f == NULL) return -1;

	uint64_vector ids = {0};
	uint64_vector_init(&ids);

	// indices reflect indices of ids ^
	uint64_vector counts = {0};
	uint64_vector_init(&counts);
	
	char *line = NULL;
	size_t n = 0;
	
	while (getline(&line, &n, f) != -1) {
		uint64_t num = atol(line);
		size_t found_id = SIZE_MAX;
		for (size_t i = 0; i < ids.size; i++) {
			if (ids.values[i] == num) {
				found_id = i;
				break;
			}
		}

		if (found_id == SIZE_MAX) {
			// adding as new number
			uint64_vector_add(&ids, num);
			uint64_vector_add(&counts, 0);
		} else {
			// incrementing count
			counts.values[found_id]++;
		}
	}

	size_t highest_id[3] = {SIZE_MAX};

	for (size_t i = 0; i < counts.size; i++) {
		if (highest_id[0] == SIZE_MAX || counts.values[i] < counts.values[highest_id[0]]) {
			highest_id[2] = highest_id[1];
			highest_id[1] = highest_id[0];
			highest_id[0] = i;

		} else if (highest_id[1] == SIZE_MAX || counts.values[i] < counts.values[highest_id[1]]) {
			highest_id[2] = highest_id[1];
			highest_id[1] = i;

		} else if (highest_id[2] == SIZE_MAX || counts.values[i] < counts.values[highest_id[2]]) {
			highest_id[2] = i;

		}
	}

	uint64_t res = 1;
	for (size_t i = 0; i < 3; i++) {
		res *= ids.values[highest_id[i]];
	}

	printf("%lu\n", res);

	return 0;
}
