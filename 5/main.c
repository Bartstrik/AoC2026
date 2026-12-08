#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>


// For part 2 I will try a recursive function that in the recursive part:
// Loops through each button and calls the recursive function 
// And the base case occurs when the value has already occured before in the history of button presses

typedef struct {
	uint64_t* values;
	size_t size;
	size_t capacity;
} vec;

vec *vec_init() {
	// starting with 64 elements
	vec *vect = malloc(sizeof(vec));
	vect->size = 0;
	vect->capacity = 64;
	vect->values = malloc(vect->capacity * sizeof(uint64_t));
	return vect;
}

void vec_increase(vec *vec) {
	vec->capacity *= 2;
	vec->values = realloc(vec->values, vec->capacity * sizeof(uint64_t));
}

void vec_add(vec *vec, uint64_t val) {
	if (vec->size >= vec->capacity) vec_increase(vec);
	vec->values[vec->size++] = val;
}

void vec_pop(vec *vec) {
	if (vec->size > 0) vec->size--;
}

void append(   uint64_t *val, char ch);
void replace(  uint64_t *val, char from, char to);
void multiply( uint64_t *val, uint64_t n);
void divide(   uint64_t *val, uint64_t n);
void octal(    uint64_t *val);
void backspace(uint64_t *val);

uint64_t comp_button(char *button, uint64_t val) {
	char first_char = button[1];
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
			if (button[2] == ']') append(&val, first_char);
			else replace(&val, button[1], button[4]);
			break;
		
		case '*':
			multiply(&val, button[2] - 48);
			break;

		case '/':
			divide(&val, button[2] - 48);
			break;
		
		case 'o':
			octal(&val);
			break;

		case 'b':
			backspace(&val);
			break;
	}
	return val;
}



void append(uint64_t *val, char ch) {
	char val_str[21] = {'\0'};	// UINT_64_MAX is 20 chars
	sprintf(val_str, "%lu", *val);
	if (*val_str == '0') {
		*val_str = ch;
	} else {
		char *it = val_str;
		while (*it != '\0') it++;
		*it = ch;
	}

	*val = atoll(val_str);
}

void replace(uint64_t *val, char from, char to) {
	char val_str[21] = {'\0'};	// UINT_64_MAX is 20 chars
	sprintf(val_str, "%lu", *val);

	for (char *it = val_str; *it != '\0'; it++) {
		if (*it == from) *it = to;
	}

	*val = atoll(val_str);
}

void multiply(uint64_t *val, uint64_t n) {
	*val *= n;
}

void divide(uint64_t *val, uint64_t n) {
	*val /= n;
}

void octal(uint64_t *val) {
	char val_str[21] = {'\0'};	// UINT_64_MAX is 20 chars
	sprintf(val_str, "%lu", *val);

	// zeroing output
	for (char *it = val_str; *it != '\0'; it++) *it = '\0';
	sprintf(val_str, "%o", (int) *val);
	
	*val = atoll(val_str);
	return;

}

void backspace(uint64_t *val) {
	char val_str[21] = {'\0'};	// UINT_64_MAX is 20 chars
	sprintf(val_str, "%lu", *val);

	char *it = val_str;
	while (*(it) != '\0') it++;
	if (it - 1 == val_str) *(it - 1) = '0';
	else *(it - 1) = '\0';

	*val = atoll(val_str);
	return;
}

//  press_button(button) {
// 		new_value = comp_button(button, value)
// 	 	if (new_value > 9999) return
// 	 	if (new_value not in history) {
// 	 		history.append(value)
// 			res += value
//
// 	 		for (new_button in button_opts) {
// 	 			press_button(new_button, value)
// 	 		}
// 	 		history.pop()
// 	 	}
// 	 	return
//	}
// recursive function start
void press_button(char **buttons, size_t num_buttons, size_t button_idx, vec *hist, uint64_t *res, uint64_t val) {
	uint64_t new_val = comp_button(buttons[button_idx], val);
	if (new_val > 9999) return;	
	
	bool val_in_hist = false;
	for (size_t i = 0; i < hist->size; i++) {
		if (new_val == hist->values[i]) val_in_hist = true;
	}

	if (!val_in_hist) {
		vec_add(hist, new_val);
		*res += new_val;

		for (size_t i = 0; i < num_buttons; i++) {
			press_button(buttons, num_buttons, i, hist, res, new_val);
		}
		//vec_pop(hist);
	}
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

	uint64_t res = 0;
	vec *history = vec_init();
	for (size_t i = 0; i < num_buttons; i++) {
		press_button(buttons, num_buttons, i, history, &res, 0);
	}


	printf("%lu\n", res);

	free(history->values);
	free(history);
	free(buttons);
	free(line);
	return 0;
}
