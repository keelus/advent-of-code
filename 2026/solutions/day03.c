#include "../aoc.h"
#include "../utils.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	const char **lines;
	size_t lines_len;
} ParsedInput;

void *day03_parse(const char *input_data, const size_t input_len) {
	ParsedInput *input = malloc(sizeof(ParsedInput));

	size_t lines_len = 0;
	char **lines = split_lines(input_data, input_len, &lines_len);

	*input =
		(ParsedInput){.lines = (const char **)lines, .lines_len = lines_len};
	return input;
}

size_t find_squares(ParsedInput *input, size_t i, size_t j) {
	if(input->lines[i][j] != '#') { return 0; }

	size_t grid_size = input->lines_len;
	size_t max_s = grid_size - (i < j ? j : i) - 1;

	size_t squares = 0;
	for(size_t s = 1; s <= max_s; s++) {
		size_t ni = i + s, nj = j + s;

		if(input->lines[i][nj] == '#' && input->lines[ni][nj] == '#' &&
		   input->lines[ni][j] == '#') {
			squares++;
		}
	}

	return squares;
}

answer_t day03_part_1(void *vparsed_input) {
	ParsedInput *input = (ParsedInput *)vparsed_input;

	size_t total_squares = 0;
	for(size_t j = 0; j < input->lines_len; j++) {
		for(size_t i = 0; i < input->lines_len; i++) {
			total_squares += find_squares(input, i, j);
		}
	}

	return ANSWER_UINT64(total_squares);
}

size_t find_rotated_squares(ParsedInput *input, int16_t i, int16_t j) {
	if(input->lines[i][j] != '#') { return 0; }

	size_t grid_size = input->lines_len;
	size_t max_s = (grid_size - (i > j ? j : i) - 1) * 2;

	size_t squares = 0;
	for(size_t s = 1; s < max_s; s++) {
		for(size_t add_i = 1; add_i < s; add_i++) {
			size_t add_j = s - add_i;

			size_t b_i = i + add_i, b_j = j + add_j;
			size_t c_i = i + add_i + add_j, c_j = j + add_j - add_i;
			size_t d_i = i + add_j, d_j = j - add_i;

			if(b_i >= grid_size || c_i >= grid_size || d_i >= grid_size ||
			   b_j >= grid_size || c_j >= grid_size || d_j >= grid_size) {
				continue;
			}

			if(input->lines[b_i][b_j] == '#' && input->lines[c_i][c_j] == '#' &&
			   input->lines[d_i][d_j] == '#') {
				squares++;
			}
		}
	}

	return squares;
}

answer_t day03_part_2(void *vparsed_input) {
	ParsedInput *input = vparsed_input;

	size_t total_squares = 0;
	for(size_t j = 0; j < input->lines_len; j++) {
		for(size_t i = 0; i < input->lines_len; i++) {
			total_squares +=
				find_squares(input, i, j) + find_rotated_squares(input, i, j);
		}
	}

	return ANSWER_UINT64(total_squares);
}

void day03_free(void *vparsed_input) {
	ParsedInput *input = vparsed_input;
	for(size_t i = 0; i < input->lines_len; i++) {
		free((void *)input->lines[i]);
	}
	free(input);
}

const struct Day day03 = {
	.parse = day03_parse,
	.part_1 = day03_part_1,
	.part_2 = day03_part_2,
	.free = day03_free,
};
