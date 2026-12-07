#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>


// hardcoded number of button presses (idk how to do this otherwise, probably using a heap allocated array)
//typedef struct {
//	size_t first;
//	size_t second;
//	size_t third;
//} sequence;

void append(char *output, char ch);
void replace(char *output, char from, char to);
void multiply(char *output, uint64_t n);
void divide(char *output, uint64_t n);
void octal(char *output);
void backspace(char *output);

void press_sequence(ssize_t *seq, char *output, char** buttons, size_t n) {
	for (size_t i = 0; i < n; i++) {
		size_t idx = *(seq + i);
		if (idx == -1) return;

	  	char first_char = buttons[idx][1];
		switch (first_char) {
			case '0':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
				if (buttons[idx][2] == ']') append(output, first_char);
				else replace(output, buttons[idx][1], buttons[idx][4]);
				break;
			
			case '*':
				multiply(output, buttons[idx][2] - 48);
				break;

			case '/':
				divide(output, buttons[idx][2] - 48);
				break;
			
			case 'o':
				octal(output);
				break;

			case 'b':
				backspace(output);
				break;
		}
	}
	return;
}

void append(char *output, char ch) {
	if (*output == '0') {
		*output = ch;
		return;
	}

	char *output_it = output;
	while (*output_it != '\0') output_it++;
	*output_it = ch;
	return;
}

void replace(char *output, char from, char to) {
	for (char *output_it = output; *output_it != '\0'; output_it++) {
		if (*output_it == from) *output_it = to;
	}
	return;
}

void multiply(char *output, uint64_t n) {
	uint64_t out = atol(output);
	out *= n;
	// zeroing output
	for (char *output_it = output; *output_it != '\0'; output_it++) *output_it = '\0';
	sprintf(output, "%lu", out);
	return;
}

void divide(char *output, uint64_t n) {
	uint64_t out = atol(output);
	out /= n;
	// zeroing output
	for (char *output_it = output; *output_it != '\0'; output_it++) *output_it = '\0';
	sprintf(output, "%lu", out);
	return;
}

void octal(char *output) {
	uint64_t out = atol(output);
	// zeroing output
	for (char *output_it = output; *output_it != '\0'; output_it++) *output_it = '\0';
	sprintf(output, "%o", (int) out); // check if this works
	return;

}

void backspace(char *output) {
	char *output_it = output;
	while (*(output_it) != '\0') output_it++;
	if (output_it - 1 == output) *(output_it - 1) = '0';
	else *(output_it - 1) = '\0';
	return;
}

int main(int argc, char **argv) {
	if (argc != 2) {
		printf("Usage: ./main \"input.txt\"");
		return -1;
	}	

	FILE *f = fopen (argv[1], "r");
	if (f == NULL) return -1;

	char *line = NULL;
	size_t n;

	if (getline(&line, &n, f) == -1) return -1;

	size_t num_buttons = 0;

	// counting number of buttons
	for (char *line_it = line; *line_it != '\0'; line_it++) {
		if (*line_it == ' ') num_buttons++;

		if (*line_it == '\n') {
			num_buttons++;
			*line_it = '\0';
		}
	}

	char **buttons = malloc(num_buttons * sizeof(char*));
	size_t button_idx = 0;

	// storing buttons
	char delim = ' ';
	char last_char = '\0';
	for(char *line_it = line; *line_it != '\0'; line_it++) {
		if (last_char == '\0') {
			buttons[button_idx++] = line_it;
		}
		
		if (*line_it == ' ') *line_it = '\0';
		last_char = *line_it;
	}

	size_t num_presses = 3;
	size_t num_output_opts = 0;
	// since we also have the option to only press the button once or twice:
	for (size_t i = 1; i <= num_presses; i++) {
		num_output_opts += pow(num_buttons, i);
	}

	// output init (storing as strings)
	char **output = malloc(num_output_opts * sizeof(char*));
	for (size_t i = 0; i < num_output_opts; i++) {
		//hopefully 20 characters is enough
		size_t output_str_len = 21;
		output[i] = malloc(output_str_len * sizeof(char));	
		// initializing output with 0
		output[i][0] = '0';
		for (size_t j = 1; j < output_str_len; j++) output[i][j] = '\0';
	}

	// for every output we store the sequence of indexes
	ssize_t **sequences = malloc(num_output_opts * sizeof(ssize_t*));
	for (size_t i = 0; i < num_output_opts; i++) sequences[i] = malloc(num_presses * sizeof(ssize_t));
	size_t sequence_idx = 0;

	// storing each sequence (hardcoded number of loops currently
	for (size_t i = 0; i < num_buttons; i++) {
		for (size_t j = 0; j < num_buttons; j++) {
			for (size_t k = 0; k < num_buttons; k++) {
				ssize_t *seq = sequences[sequence_idx++];
				*seq 	   = i;
				*(seq + 1) = j;
				*(seq + 2) = k;
			}
			ssize_t *seq = sequences[sequence_idx++];
			*seq 	   = i;
			*(seq + 1) = j;
			*(seq + 2) = -1;
		}
		ssize_t *seq = sequences[sequence_idx++];
		*seq 	   = i;
		*(seq + 1) = -1;
		*(seq + 2) = -1;
	}

	// looping through each sequence and storing output
	for (size_t i = 0; i < num_output_opts; i++) {
		press_sequence(sequences[i], output[i], buttons, num_presses);

	}

	uint64_t res = 0;
	// loop through outputs and multiyply each option unless we already had the output
	for (size_t i = 0; i < num_output_opts; i++) {
		char *out = output[i];
		if (*out == '\0') continue;

		res += atol(out);
		for (size_t j = i + 1; j < num_output_opts; j++) {
			if (strcmp(output[i], output[j]) == 0) {
				for (char *outputj_it = output[j]; *outputj_it != '\0'; outputj_it++) *outputj_it = '\0';
			}
		}
	}

	printf("%lu\n", res);

	for (size_t i = 0; i < num_output_opts; i++) {
		free(output[i]);
		free(sequences[i]);
	}
	free(sequences);
	free(output);
	free(buttons);
	free(line);
	return 0;
}
