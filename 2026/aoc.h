#ifndef _AOC_H
#define _AOC_H

#include <stddef.h>
#include <stdint.h>

typedef enum { ANSWER_TYPE_UINT64, ANSWER_TYPE_UINT64_TUPLE } answer_type_t;

typedef struct {
	union {
		uint64_t uint64;
		struct {
			uint64_t a, b;
		} uint64_tuple;
	} data;

	answer_type_t answer_type;
} answer_t;

#define ANSWER_UINT64(value)                                                   \
	(answer_t) {                                                               \
		.answer_type = ANSWER_TYPE_UINT64, .data.uint64 = (value)              \
	}
#define ANSWER_UINT64_TUPLE(value_a, value_b)                                  \
	(answer_t) {                                                               \
		.answer_type = ANSWER_TYPE_UINT64_TUPLE,                               \
		.data.uint64_tuple.a = (value_a), .data.uint64_tuple.b = (value_b)     \
	}

struct Day {
	void *(*parse)(const char *, const size_t);
	answer_t (*part_1)(void *);
	answer_t (*part_2)(void *);
	void (*free)(void *);
};

#endif
