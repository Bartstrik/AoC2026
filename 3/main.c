#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
	if (argc != 2) {
		printf("Usage: ./main \"input.txt\"");
		return -1;
	}

	FILE *f = fopen(argv[1], "r");
	if (f == NULL) return -1;

	char *line = NULL;
	size_t n;
	size_t num_lines = 0;
	size_t line_len = 0;

	while (getline(&line, &n, f) != -1) {
		if (line_len == 0) line_len = strlen(line);
		num_lines++;
	}

	rewind(f);

	// 2D matrix init
	char **text = malloc(num_lines * sizeof(char*));
	for (size_t i = 0; i < num_lines; i++) {
		text[i] = malloc((line_len + 1) * sizeof(char));
		getline(&text[i], &n, f);
	}

	uint64_t res = 0;
	for (size_t y = 0; y < num_lines; y++) {
		for (size_t x = 0; x < line_len; x++) {
			if (text[y][x] == '#') {
				for (size_t x_it = x + 1; x_it < line_len; x_it++) {
					if (text[y][x_it] == '#') {
						size_t dist = x_it - x;
						// ensuring we don't go over max y
						if (y + dist >= num_lines) continue;	

						if (text[y + dist][x] == '#' && text[y + dist][x_it] == '#') {
							res++;
						}
					}
				}
			}
		}
	}


	for (size_t i = 0; i < num_lines; i++) {
		free(text[i]);
	}
	free(text);
	free(line);

	printf("%lu\n", res);

	return 0;
}
