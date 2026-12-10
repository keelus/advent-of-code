#include "../aoc.h"
#include "../external/khash.h"
#include <stdlib.h>
#include <stdio.h>

KHASH_MAP_INIT_INT64(IdMap, size_t)

struct Pair {
	int64_t id;
	size_t len;
};

typedef struct {
	struct Pair *pairs;
	size_t pairs_len;
} ParsedInput;

int cmp_pair(const void *a, const void *b) {
	struct Pair x = *(const struct Pair *)a;
	struct Pair y = *(const struct Pair *)b;

	if(x.len < y.len) return 1;
	if(x.len > y.len) return -1;
	return 0;
}

void *day01_parse(const char *input_data, const size_t input_len) {
	khash_t(IdMap) *map = kh_init(IdMap);

	const char *c = input_data;
	size_t id = 0;
	while(*c) {
		if(*c >= '0' && *c <= '9') {
			id = id * 10 + (*c - '0');
		} else {
			khint_t k = kh_get(IdMap, map, id);
			if(k != kh_end(map)) {
				size_t val = kh_val(map, k);
				kh_val(map, k) = val + 1;
			} else {
				int ret;
				k = kh_put(IdMap, map, id, &ret);
				kh_val(map, k) = 1;
			}

			id = 0;
		}
		c++;
	}

	struct Pair *pairs = NULL;
	size_t pairs_len = 0;

	size_t i = 0;
	for(khint_t k = kh_begin(map); k != kh_end(map); k++) {
		if(kh_exist(map, k)) {
			pairs = realloc(pairs, sizeof(struct Pair) * ++pairs_len);
			pairs[i++] = (struct Pair){
				.id = kh_key(map, k),
				.len = kh_val(map, k),
			};
		}
	}
	kh_destroy(IdMap, map);

	ParsedInput *input = malloc(sizeof(ParsedInput));
	*input = (ParsedInput){
		.pairs = pairs,
		.pairs_len = pairs_len,
	};

	return input;
}

answer_t day01_part_1(void *vparsed_input) {
	ParsedInput *parsed_input = vparsed_input;
	qsort(parsed_input->pairs, parsed_input->pairs_len, sizeof(struct Pair),
		  cmp_pair);

	return ANSWER_UINT64(parsed_input->pairs[0].id * parsed_input->pairs[1].id *
						 parsed_input->pairs[2].id);
}

answer_t day01_part_2(void *vparsed_input) {
	ParsedInput *parsed_input = vparsed_input;
	return ANSWER_UINT64(parsed_input->pairs[parsed_input->pairs_len - 1].id *
						 parsed_input->pairs[parsed_input->pairs_len - 2].id *
						 parsed_input->pairs[parsed_input->pairs_len - 3].id);
}

void day01_free(void *vparsed_input) {
	ParsedInput *parsed_input = vparsed_input;
	free(parsed_input->pairs);
	free(parsed_input);
}

const struct Day day01 = {
	.parse = day01_parse,
	.part_1 = day01_part_1,
	.part_2 = day01_part_2,
	.free = day01_free,
};
