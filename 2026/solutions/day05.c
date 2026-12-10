#include "../aoc.h"
#include "../external/khash.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

typedef enum {
	BUTTON_UNDEFINED,
	BUTTON_APPEND,
	BUTTON_MULTIPLY,
	BUTTON_DIVIDE,
	BUTTON_REPLACE,
	BUTTON_OCTAL,
	BUTTON_BACKSPACE,
} button_type_t;

KHASH_MAP_INIT_INT64(DisplayMap, bool)

typedef struct {
	button_type_t type;

	uint8_t data_a;
	uint8_t data_b; // For REPLACE(to)
} button_t;

typedef struct {
	const button_t *buttons;
	size_t buttons_len;
} ParsedInput;

void *day05_parse(const char *input_data, const size_t input_len) {
	ParsedInput *input = malloc(sizeof(ParsedInput));

	button_t *buttons = NULL;
	size_t buttons_len = 0;

	const char *c = input_data;

	bool parsing = false;
	button_type_t button_type;
	size_t data_a, data_b;
	while(*c) {
		if(*c == '[') {
			assert(!parsing && "Got '[', but was already parsing.");
			parsing = true;
			button_type = BUTTON_UNDEFINED;
			data_a = 0;
			data_b = 0;
		} else if(*c == ']') {
			assert(parsing && "Got ']' but was not parsing.");
			parsing = false;
			buttons = realloc(buttons, sizeof(button_t) * ++buttons_len);
			buttons[buttons_len - 1] = (button_t){
				.data_a = data_a,
				.data_b = data_b,

				.type = button_type == BUTTON_UNDEFINED ? BUTTON_APPEND
														: button_type,
			};
		} else {
			if(*c == '*') {
				assert(button_type == BUTTON_UNDEFINED &&
					   "Got '*', but button type was already determined.");
				button_type = BUTTON_MULTIPLY;
			} else if(*c == '/') {
				assert(button_type == BUTTON_UNDEFINED &&
					   "Got '/', but button type was already determined.");
				button_type = BUTTON_DIVIDE;
			} else if(*c == '-') {
				assert(button_type == BUTTON_UNDEFINED &&
					   "Got '-', but button type was already determined.");
				button_type = BUTTON_REPLACE;
			} else if(*c == '>') {
				assert(button_type == BUTTON_REPLACE &&
					   "Got '>', but button type was not BUTTON_REPLACE. "
					   "Malformed arrow?.");
			} else if(*c >= '0' && *c <= '9') {
				size_t *data = &data_a;
				if(button_type == BUTTON_REPLACE) { data = &data_b; }
				*data = *data * 10 + ((*c) - '0');
			} else if(*c >= 'a' && *c <= 'z') {
				if(strncmp(c, "oct", 3) == 0) {
					c += 2;
					assert(
						button_type == BUTTON_UNDEFINED &&
						"Got \"oct\", but button type was already determined.");
					button_type = BUTTON_OCTAL;
				} else if(strncmp(c, "bksp", 4) == 0) {
					c += 3;
					assert(button_type == BUTTON_UNDEFINED &&
						   "Got \"bksp\", but button type was already "
						   "determined.");
					button_type = BUTTON_BACKSPACE;
				}
			} else if(*c == ' ' || *c == '\n') {
			} else {
				printf("Got unexpected character '%c'\n", *c);
			}
		}

		c++;
	}

	*input = (ParsedInput){
		.buttons = buttons,
		.buttons_len = buttons_len,
	};

	return input;
}

uint64_t replace_digit(uint64_t old_n, uint64_t from, uint64_t to) {
	uint64_t n = 0;
	uint64_t multiplier = 1;

	do {
		uint64_t digit = old_n % 10;

		if(digit == from) { digit = to; }

		n += digit * multiplier;
		multiplier *= 10;

		old_n /= 10;
	} while(old_n > 0);

	return n;
}

uint64_t to_octal(uint64_t old_n) {
	uint64_t n = 0, m = 1;

	while(old_n > 0) {
		n += (old_n % 8) * m;
		m *= 10;
		old_n /= 8;
	}

	return n;
}

size_t update_display(const button_t *button, size_t display) {
	if(!button) { return display; }
	switch(button->type) {
	case BUTTON_APPEND: return display * 10 + button->data_a;
	case BUTTON_MULTIPLY: return display * button->data_a;
	case BUTTON_DIVIDE: return floor(display / (float)button->data_a);
	case BUTTON_REPLACE:
		return replace_digit(display, button->data_a, button->data_b);
	case BUTTON_OCTAL: return to_octal(display);
	case BUTTON_BACKSPACE: return display / 10;
	default: assert("unreachable.");
	}

	return 0;
}

void try_button(khash_t(DisplayMap) * display_map, const button_t *buttons,
				size_t buttons_len, size_t display, size_t n, size_t max_n) {
	int ret;
	khint_t k = kh_put(DisplayMap, display_map, display, &ret);
	if(max_n == 0 && !ret) { return; }
	kh_value(display_map, k) = true;

	if(max_n != 0 && n == max_n) { return; }

	for(size_t i = 0; i < buttons_len; i++) {
		size_t new_display = update_display(buttons + i, display);
		if(max_n == 0 && new_display > 9999) { continue; }
		try_button(display_map, buttons, buttons_len, new_display, n + 1,
				   max_n);
	}
}


size_t sum_numbers(ParsedInput *input, size_t max_n,
				   khash_t(DisplayMap) * display_map) {
	try_button(display_map, input->buttons, input->buttons_len, 0, 0, max_n);

	size_t sum = 0;
	for(khint_t k = kh_begin(part_1_display_map); k != kh_end(display_map);
		k++) {
		if(kh_exist(display_map, k)) {
			size_t value = kh_key(display_map, k);
			sum += value;
		}
	}

	return sum;
}

khash_t(DisplayMap) * part_1_display_map;
answer_t day05_part_1(void *vparsed_input) {
	ParsedInput *input = vparsed_input;
	part_1_display_map = kh_init(DisplayMap);
	return ANSWER_UINT64(sum_numbers(input, 3, part_1_display_map));
}

khash_t(DisplayMap) * part_2_display_map;
answer_t day05_part_2(void *vparsed_input) {
	ParsedInput *input = vparsed_input;
	part_2_display_map = kh_init(DisplayMap);
	return ANSWER_UINT64(sum_numbers(input, 0, part_2_display_map));
}

void day05_free(void *vparsed_input) {
	ParsedInput *input = vparsed_input;
	free((button_t *)input->buttons);
	kh_destroy(DisplayMap, part_1_display_map);
	kh_destroy(DisplayMap, part_2_display_map);
	free(input);
}

const struct Day day05 = {
	.parse = day05_parse,
	.part_1 = day05_part_1,
	.part_2 = day05_part_2,
	.free = day05_free,
};
