#include "../aoc.h"
#include "../utils.h"
#include "../external/khash.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { STATE_SET, STATE_OFFSET, STATE_BETWEEN } location_state_t;

typedef struct {
	location_state_t state;
	union {
		struct {
			int64_t x, y;
		} set;
		struct {
			int64_t offset_x, offset_y;
			const char *reference;
		} offset;
		struct {
			const char *a, *b;
		} between;
	};
} location_t;

KHASH_MAP_INIT_STR(LocationMap, location_t)

int64_t parse_number(const char *s) {
	int64_t n = 0;
	bool is_neg = s[0] == '-';
	n = atol(s + 1);
	return n * (is_neg ? -1 : 1);
}

void parse_offset(char *s, int64_t *x, int64_t *y) {
	const char *x_str = s;
	char *y_str = strchr(s, ',');
	*y_str = '\0';

	char *next_space = strchr(y_str + 1, ' ');
	*next_space = '\0';

	*x = parse_number(x_str);
	*y = parse_number(y_str);
}

typedef struct {
	khash_t(LocationMap) * map;
	char **lines;
	size_t lines_len;
} ParsedInput;

void *day07_parse(const char *input_data, const size_t input_len) {
	size_t lines_len;
	char **lines = split_lines(input_data, input_len, &lines_len);

	khash_t(LocationMap) *map = kh_init(LocationMap);

	for(size_t i = 0; i < lines_len; i++) {
		char *l = lines[i];
		char *first_space = strchr(l, ' ');
		*first_space = '\0';
		first_space++;
		if(strstr(first_space, "is at ") != NULL) {
			first_space += 6;
			char *x = first_space;
			char *y = strchr(first_space, ',');
			*y = '\0';

			location_t location = {
				.state = STATE_SET,
				.set = {
						.x = atol(x),
						.y = atol(y + 1),
						}
			 };

			int ret;
			khint_t k = kh_put(LocationMap, map, l, &ret);
			kh_value(map, k) = location;
		} else if(strstr(first_space, "is between ") != NULL) {
			first_space += 11;
			char *a = first_space;
			char *b = strchr(first_space, ' ');
			*b = '\0';
			b = strchr(b + 1, ' ') + 1;

			location_t location = {
				.state = STATE_BETWEEN, .between = {.a = a, .b = b}
			   };

			int ret;
			khint_t k = kh_put(LocationMap, map, l, &ret);
			kh_value(map, k) = location;
		} else if(strstr(first_space, "from")) {
			first_space += 3;
			int64_t x, y;

			char *relative = strstr(first_space, "from");
			relative = strchr(relative, ' ') + 1;

			parse_offset(first_space, &x, &y);

			location_t location = {
				.state = STATE_OFFSET,
				.offset = {
						   .offset_x = x,
						   .offset_y = y,
						   .reference = relative,
						   }
			 };

			int ret;
			khint_t k = kh_put(LocationMap, map, l, &ret);
			kh_value(map, k) = location;
		} else {
			printf("unreachable\n");
			exit(1);
		}
	}


	ParsedInput *input = malloc(sizeof(ParsedInput));
	*input = (ParsedInput){
		.map = map,
		.lines = lines,
		.lines_len = lines_len,
	};

	return input;
}

location_t *get_location(khash_t(LocationMap) * map, const char *key) {
	khint_t k = kh_get(LocationMap, map, key);
	if(k == kh_end(map)) {
		fprintf(stderr, "get_location could not find the key \"%s\"\n", key);
		exit(1);
	}
	return &kh_val(map, k);
}

void solve_location(khash_t(LocationMap) * map, const char *key) {
	location_t *loc = get_location(map, key);
	if(loc->state == STATE_SET) { return; }

	if(loc->state == STATE_OFFSET) {
		solve_location(map, loc->offset.reference);
		const location_t *ref_loc = get_location(map, loc->offset.reference);
		assert(ref_loc->state == STATE_SET &&
			   "offset reference called to be solved, but was not solved.");

		loc->set.x = ref_loc->set.x + loc->offset.offset_x;
		loc->set.y = ref_loc->set.y + loc->offset.offset_y;
		loc->state = STATE_SET;
	} else if(loc->state == STATE_BETWEEN) {
		solve_location(map, loc->between.a);
		solve_location(map, loc->between.b);

		const location_t *a_loc = get_location(map, loc->between.a);
		const location_t *b_loc = get_location(map, loc->between.b);

		assert(a_loc->state == STATE_SET &&
			   "between A called to be solved, but was not solved.");
		assert(b_loc->state == STATE_SET &&
			   "between B called to be solved, but was not solved.");

		loc->set.x = (a_loc->set.x + b_loc->set.x) / 2;
		loc->set.y = (a_loc->set.y + b_loc->set.y) / 2;
		loc->state = STATE_SET;
	}
}

answer_t day07_part_1(void *vparsed_input) {
	ParsedInput *parsed_input = vparsed_input;
	khash_t(LocationMap) *map = parsed_input->map;

	const char *target = "SHOVEL";
	solve_location(map, target);
	location_t *shovel = get_location(map, target);
	return ANSWER_UINT64_TUPLE(shovel->set.x, shovel->set.y);
}

answer_t day07_part_2(void *vparsed_input) {
	return ANSWER_UINT64(0);
}

void day07_free(void *vparsed_input) {
	ParsedInput *parsed_input = vparsed_input;

	for(size_t i = 0; i < parsed_input->lines_len; i++) {
		free(parsed_input->lines[i]);
	}
	free(parsed_input->lines);

	kh_destroy(LocationMap, parsed_input->map);
	free(parsed_input);
}

const struct Day day07 = {
	.parse = day07_parse,
	.part_1 = day07_part_1,
	.part_2 = day07_part_2,
	.free = day07_free,
};
