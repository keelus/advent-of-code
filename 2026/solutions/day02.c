#include "../aoc.h"
#include "../external/khash.h"
#include <stdlib.h>
#include <stdio.h>

typedef struct {
	const char *line;
	size_t line_len;
} ParsedInput;

void *day02_parse(const char *input_data, const size_t input_len) {
	ParsedInput *input = malloc(sizeof(ParsedInput));
	*input = (ParsedInput){
		.line = input_data,
		.line_len = input_len,
	};
	return input;
}

size_t travel_to(const char *pattern, const size_t pattern_len, size_t *cur_i,
				 char next_c) {
	size_t steps = 0;

	const char *c = (pattern + *cur_i);
	do {
		*cur_i = *cur_i + 1;
		c = pattern + *cur_i;
		steps++;

		if(*cur_i == pattern_len) {
			*cur_i = 0;
			c = pattern;
		}

		if(*c == next_c) { break; }
	} while(1);

	return steps;
}

answer_t day02_part_1(void *vparsed_input) {
	const char pattern[] = {'r', 'o', 'y', 'g', 'b', 'v'};
	size_t pattern_len = 6;

	ParsedInput input = *(ParsedInput *)vparsed_input;

	size_t total_steps = 0;
	size_t cur_i = 0;
	for(size_t i = 0; i < input.line_len - 1; i++) {
		total_steps += travel_to(pattern, pattern_len, &cur_i, input.line[i]);
	}

	return ANSWER_UINT64(total_steps);
}

KHASH_MAP_INIT_INT(ProgramMap, size_t)

typedef struct {
	char c;
	size_t cost;
} CostPair;

bool advance_with_longest(const char *patter, const size_t pattern_len,
						  size_t *cur_i, size_t *total_steps,
						  khash_t(ProgramMap) * m) {
	CostPair *availables = NULL;
	size_t availables_len = 0;

	for(khint_t k = kh_begin(m); k != kh_end(m); k++) {
		if(kh_exist(m, k)) {
			if(kh_val(m, k) > 0) {
				size_t temp_i = *cur_i;
				availables =
					realloc(availables, sizeof(CostPair) * ++availables_len);
				availables[availables_len - 1] =
					(CostPair){.cost = travel_to(patter, pattern_len, &temp_i,
												 kh_key(m, k)),
							   .c = kh_key(m, k)};
			}
		}
	}

	if(availables_len == 0) { return true; }

	CostPair *longest = availables + 0;
	for(size_t i = 1; i < availables_len; i++) {
		if(availables[i].cost > longest->cost) { longest = availables + i; }
	}

	*total_steps += travel_to(patter, pattern_len, cur_i, longest->c);

	khint_t k = kh_get(ProgramMap, m, longest->c);
	kh_val(m, k) = kh_val(m, k) - 1;
	free(availables);
	return false;
}

answer_t day02_part_2(void *vparsed_input) {
	const char pattern[] = {'r', 'o', 'y', 'g', 'b', 'v'};
	size_t pattern_len = 6;

	ParsedInput input = *(ParsedInput *)vparsed_input;

	khash_t(ProgramMap) *map = kh_init(ProgramMap);
	for(size_t i = 0; i < input.line_len - 1; i++) {
		khint_t k = kh_get(ProgramMap, map, input.line[i]);
		if(k != kh_end(map)) {
			size_t v = kh_val(map, k);
			kh_val(map, k) = v + 1;
		} else {
			int ret;
			k = kh_put(ProgramMap, map, input.line[i], &ret);
			kh_val(map, k) = 1;
		}
	}

	size_t cur_i = 0;
	size_t total_steps = 0;
	bool v;
	do {
		v = advance_with_longest(pattern, pattern_len, &cur_i, &total_steps,
								 map);
	} while(!v);

	kh_destroy(ProgramMap, map);

	return ANSWER_UINT64(total_steps);
}

void day02_free(void *vparsed_input) {
	free(vparsed_input);
}

const struct Day day02 = {
	.parse = day02_parse,
	.part_1 = day02_part_1,
	.part_2 = day02_part_2,
	.free = day02_free,
};
