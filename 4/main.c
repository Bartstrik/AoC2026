#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// backtracking method
int64_t func(char *line, char *line_it) {

	// when the string starts with '?' chars, we need to try every possibility and choose the option with the smallest instruction size (count
	if (*line_it == '\n' || *line_it == '\0') return -1;


	if (*line_it == '?') {
		char *opts = "roygbv\0";
		int64_t min_count = INT64_MAX;
		for (char *opt = opts; *opt != '\0'; opt++) {
			char temp = *line_it;
			*line_it = *opt;
			int64_t temp_count = func(line, line_it);
			if (temp_count > -1 && temp_count < min_count) min_count = temp_count;

			temp_count = func(line, line_it + 1);
			if (temp_count > -1 && temp_count < min_count) min_count = temp_count;
			*line_it = temp;
		}
		if (min_count == INT64_MAX) return -1;
		else return min_count;
	} else {

		for (size_t i = 1; line[i] != '\0' && line[i] != '\n'; i++) {
			bool valid = true;
			for (size_t j = 0; line[j] != '\0' && line[j] != '\n'; j++) {
				if (line[j] != line[j % i] && line[j] != '?') valid = false;
				if (!valid) break;
			}
			if (valid)  {
				return i;
			}
		}
	}
	return func(line, line_it + sizeof(char));
}

int main(int argc, char **argv) {
	if (argc != 2) {
		printf("Usage: ./main \"input.txt\"");
		return -1;
	}

	FILE *f = fopen(argv[1], "r");
	if (f == NULL) return -1;

	char *line = NULL;
	size_t n;

	int64_t res = 0;


	while(getline(&line, &n, f) != -1) {
		// we start at the first char so line_it == line
		res += func(line, line);
	}

	free(line);

	printf("%ld\n", res);
	return 0;
}
