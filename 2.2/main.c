#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>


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
	char *colors_ordered = "rvbgyo";
	char *pos = colors;

	uint64_t *count;
	uint64_t res;
	uint64_t len = 0;

	// simply gonna count the amount each number occurs and rearrange
	while(getline(&line, &n, f) != -1) {
		if (!len) {
			len = strlen(line) - 1; //minus newline
			count = malloc(len * sizeof(uint64_t));
		}

		for (char *line_it = line; *line_it != '\n'; line_it++) {
			switch (*line_it) {
				case 'r':
				count[0]++;
				break;

				case 'v':
				count[1]++;
				break;

				case 'b':
				count[2]++;
				break;

				case 'g':
				count[3]++;
				break;

				case 'y':
				count[4]++;
				break;

				case 'o':
				count[5]++;
				break;
			}
		}
	}

	char *rearranged = malloc((len + 1) * sizeof(char));
	rearranged[len] = '\0';
	char *rearranged_it = rearranged;

	for (size_t i = 0; i < len; i++) {
		while (count[i] != 0) {
			*rearranged_it++ = colors_ordered[i];
			count[i]--;
		}	
	}

	for (rearranged_it = rearranged; *rearranged_it  != '\0'; rearranged_it++) {
		uint8_t dist = 0;
		do {	
			pos++;
			if (*pos == '\0') pos = colors;
			dist++;
		} while(*rearranged_it != *pos);
		res += dist;	
	}

	free(rearranged);
	free(line);

	printf("%lu\n", res);
	return 0;
}
