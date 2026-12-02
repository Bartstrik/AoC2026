#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>


int main(int argc, char** argv) {
	if (argc != 2) {
		printf("Usage: ./main \"input.txt\"");
		return -1;
	}
	
	FILE *f = fopen(argv[1], "r");
	if (f == NULL) return -1;

	char *line = NULL;
	size_t n;

	char *colors = "roygbv\0";
	char *pos = colors;
	uint64_t res;
	
	while(getline(&line, &n, f) != -1) {
		for (char *line_it = line; *line_it != '\n'; line_it++) {
			uint8_t dist = 0;
			do {	
				pos++;
				if (*pos == '\0') pos = colors;
				dist++;
			} while(*line_it != *pos);
			res += dist;	
		}
	}

	free(line);

	printf("%lu\n", res);
	return 0;
}
