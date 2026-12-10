#include "../aoc.h"
#include "../utils.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
	const char *data;
	size_t len;
} barcode_t;

typedef struct {
	const barcode_t *barcodes;
	size_t barcodes_len;

	barcode_t unified_barcode;
} ParsedInput;

barcode_t unify_barcodes(const barcode_t *barcodes, size_t barcodes_len) {
	size_t total_len = 0;
	for(size_t i = 0; i < barcodes_len; i++) {
		total_len += barcodes[i].len;
	}

	char *appended_lines = malloc(sizeof(char) * total_len);
	size_t appended_i = 0;
	for(size_t i = 0; i < barcodes_len; i++) {
		size_t l = barcodes[i].len;
		memcpy(appended_lines + appended_i, barcodes[i].data, sizeof(char) * l);
		appended_i += l;
	}

	return (barcode_t){.data = appended_lines, .len = total_len};
}

void *day04_parse(const char *input_data, const size_t input_len) {
	size_t lines_len = 0;
	const char **lines =
		(const char **)split_lines(input_data, input_len, &lines_len);

	barcode_t *barcodes = malloc(sizeof(barcode_t) * lines_len);
	for(size_t i = 0; i < lines_len; i++) {
		barcodes[i] = (barcode_t){.data = lines[i], .len = strlen(lines[i])};
	}
	free(lines);

	ParsedInput *input = malloc(sizeof(ParsedInput));
	*input = (ParsedInput){
		.barcodes = barcodes,
		.barcodes_len = lines_len,

		.unified_barcode = unify_barcodes(barcodes, lines_len),
	};

	return input;
}

bool try_n(const barcode_t *barcode, char *cur_pattern, size_t n) {
	size_t n_groups = ceil(barcode->len / (float)n);

	for(size_t i_group = 0; i_group < n_groups; i_group++) {
		size_t group_begin_i = i_group * n;
		size_t group_end_i = i_group * n + n - 1;
		if(group_end_i >= barcode->len) { group_end_i = barcode->len - 1; }

		size_t pat_i = 0;
		for(size_t i = group_begin_i; i <= group_end_i; i++) {
			if(cur_pattern[pat_i] == '?') {
				cur_pattern[pat_i] = barcode->data[i];
			} else if(barcode->data[i] != '?' &&
					  cur_pattern[pat_i] != barcode->data[i]) {
				return false;
			}
			pat_i++;
		}
	}

	return true;
}

size_t min_instructions(const barcode_t *barcode) {
	char *cur_pattern = malloc(sizeof(char) * barcode->len);
	for(size_t n = 1; n < barcode->len; n++) {
		memset(cur_pattern, '?', sizeof(char) * n);
		if(try_n(barcode, cur_pattern, n)) {
			free(cur_pattern);
			return n;
		}
	}

	free(cur_pattern);
	return barcode->len;
}

answer_t day04_part_1(void *vparsed_input) {
	ParsedInput *input = vparsed_input;

	size_t total_instructions = 0;
	for(size_t i = 0; i < input->barcodes_len; i++) {
		size_t n = min_instructions(input->barcodes + i);
		total_instructions += n;
	}

	return ANSWER_UINT64(total_instructions);
}

answer_t day04_part_2(void *vparsed_input) {
	ParsedInput *input = vparsed_input;
	return ANSWER_UINT64(min_instructions(&input->unified_barcode));
}

void day04_free(void *vparsed_input) {
	ParsedInput *input = vparsed_input;

	for(size_t i = 0; i < input->barcodes_len; i++) {
		free((char *)input->barcodes[i].data);
	}
	free((barcode_t *)input->barcodes);
	free((char *)input->unified_barcode.data);

	free(input);
}

const struct Day day04 = {
	.parse = day04_parse,
	.part_1 = day04_part_1,
	.part_2 = day04_part_2,
	.free = day04_free,
};
