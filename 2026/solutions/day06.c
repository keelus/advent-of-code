#include "../aoc.h"
#include "../utils.h"
#include "../external/khash.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	int light;
	uint16_t connected_lights[4];
} connection_t;

static inline uint8_t connection_len(const connection_t *c) {
	return (c->connected_lights[0] != 0) + (c->connected_lights[1] != 0) +
		   (c->connected_lights[2] != 0) + (c->connected_lights[3] != 0);
}

static inline void connection_append(connection_t *c, uint16_t conn_node) {
	uint8_t l = connection_len(c);
	assert(l < 4 && "Attempted to make a fifth connection to a node.");
	c->connected_lights[l] = conn_node;
}

#define MIN_CONNECTIONS 2
#define MAX_CONNECTIONS 4

typedef struct node_t node_t;
struct node_t {
	uint16_t value;

	size_t i, j;
	bool coord_set;

	uint16_t conns[MAX_CONNECTIONS]; // 0 => unset
};


#define MAX_LIGHT_VALUE 2026
#define MAX_NODES (MAX_LIGHT_VALUE + 1)
node_t nodes[MAX_NODES];
size_t grid_size;

typedef struct {
	connection_t *connections;
	size_t connections_len;
} ParsedInput;

void *day06_parse(const char *input_data, const size_t input_len) {
	memset(nodes, 0, sizeof(nodes));

	size_t lines_len = 0;
	char **lines = split_lines(input_data, input_len, &lines_len);

	connection_t *connections = malloc(sizeof(connection_t) * lines_len);

	for(size_t i = 0; i < lines_len; i++) {
		connection_t cur_connection = {0};
		bool parsing_base = true;
		char *c = lines[i];

		int cur_non_base = 0;

		while(*c) {
			if(*c >= '0' && *c <= '9') {
				if(parsing_base) {
					cur_connection.light =
						cur_connection.light * 10 + ((*c) - '0');
				} else {
					cur_non_base = cur_non_base * 10 + ((*c) - '0');
				}
			} else if(*c == '-') {
				parsing_base = false;
			} else if(*c == ',') {
				connection_append(&cur_connection, cur_non_base);
				cur_non_base = 0;
			}
			c++;
		}

		connection_append(&cur_connection, cur_non_base);

		connections[i] = cur_connection;
		cur_connection = (connection_t){
			.connected_lights = {0},
			.light = 0,
		};
	}

	for(size_t i = 0; i < lines_len; i++) {
		free(lines[i]);
	}
	free(lines);

	ParsedInput *input = malloc(sizeof(ParsedInput));
	*input = (ParsedInput){
		.connections = connections,
		.connections_len = lines_len,
	};

	return input;
}

node_t *create_node(uint16_t value) {
	assert(value <= MAX_LIGHT_VALUE &&
		   "There is a light greater than MAX_LIGHT_VALUE");

	nodes[value] = (node_t){.value = value,

							.coord_set = false,

							.conns = {0}};

	return nodes + value;
}

static inline uint8_t node_len(const node_t *node) {
	return (node->conns[0] != 0) + (node->conns[1] != 0) +
		   (node->conns[2] != 0) + (node->conns[3] != 0);
}

static inline void node_append(node_t *node, uint16_t conn_node) {
	uint8_t l = node_len(node);
	assert(l < 4 && "Attempted to make a fifth connection to a node.");
	node->conns[l] = conn_node;
}

void connect_node(uint16_t from, uint16_t to) {
	node_t *from_node = nodes + from;
	if(!from_node->value) { from_node = create_node(from); }

	node_t *to_node = nodes + to;
	if(!to_node->value) { to_node = create_node(to); }

	node_append(from_node, to);
}

KHASH_MAP_INIT_INT64(VisitedMap, void *)

#define DIR_RIGHT 0
#define DIR_DOWN 1

node_t *traverse_to_corner(node_t *prev, node_t *cur, uint8_t direction,
						   khash_t(VisitedMap) * *visited_map) {
	if(!cur) return NULL;

	khint_t k = kh_get(VisitedMap, *visited_map, (khint64_t)cur);
	if(k != kh_end(*visited_map)) { return NULL; }

	int ret;
	k = kh_put(VisitedMap, *visited_map, (khint64_t)cur, &ret);

	cur->coord_set = true;
	cur->i = prev->i;
	cur->j = prev->j;

	if(direction == DIR_RIGHT) {
		cur->j++;
	} else {
		cur->i++;
	}

	if(node_len(cur) == 2) return cur;

	for(size_t i = 0; i < node_len(cur); i++) {
		uint16_t next_i = cur->conns[i];
		node_t *next = nodes + next_i;

		if(next == prev) continue;

		if(node_len(next) == 2 || node_len(next) == 3) {
			node_t *corner =
				traverse_to_corner(cur, next, direction, visited_map);

			if(corner) return corner;
		}
	}

	return NULL;
}

void traverse_right_and_propagate_down(node_t *prev, node_t *cur) {
	if(prev == cur) { return; }

	for(size_t i = 0; i < node_len(cur); i++) {
		uint16_t next_i = cur->conns[i];
		node_t *next = nodes + next_i;
		if(next == cur || next == prev) { continue; }

		if(!next->coord_set) {
			// Bottom node
			next->coord_set = true;
			next->i = cur->i + 1;
			next->j = cur->j;
		} else if(next->j > cur->j) {
			// Right node
			traverse_right_and_propagate_down(cur, next);
		}
	}
}

void build_nodes(connection_t *connections, size_t connections_len) {
	for(size_t i = 0; i < connections_len; i++) {
		for(size_t j = 0; j < connection_len(connections + i); j++) {
			connect_node(connections[i].light,
						 connections[i].connected_lights[j]);
			connect_node(connections[i].connected_lights[j],
						 connections[i].light);
		}
	}
}

answer_t day06_part_1(void *vparsed_input) {
	ParsedInput *input = vparsed_input;

	build_nodes(input->connections, input->connections_len);

	node_t *top_left = NULL;
	for(size_t i = 0; i < MAX_NODES; i++) {
		if(!nodes[i].value) { continue; }

		if(node_len(nodes + i) == MIN_CONNECTIONS) {
			top_left = nodes + i;
			break;
		}
	}
	top_left->coord_set = true;
	top_left->i = 0;
	top_left->j = 0;

	khash_t(VisitedMap) *visited_map = kh_init(VisitedMap);
	node_t *top_right = traverse_to_corner(top_left, nodes + top_left->conns[0],
										   DIR_RIGHT, &visited_map);
	kh_destroy(VisitedMap, visited_map);

	visited_map = kh_init(VisitedMap);
	node_t *bottom_left = traverse_to_corner(
		top_left, nodes + top_left->conns[1], DIR_DOWN, &visited_map);
	kh_destroy(VisitedMap, visited_map);


	for(size_t i = 0; i <= bottom_left->i; i++) {
		for(size_t node_i = 0; node_i < MAX_NODES; node_i++) {
			if(!nodes[node_i].value) { continue; }

			if(nodes[node_i].coord_set && nodes[node_i].i == i &&
			   nodes[node_i].j == 0) {
				traverse_right_and_propagate_down(NULL, nodes + node_i);
				break;
			}
		}
	}


	node_t *bottom_right = NULL;
	for(size_t i = 0; i < MAX_NODES; i++) {
		if(!nodes[i].value) { continue; }

		if(node_len(nodes + i) == 2) {
			if(nodes + i != top_left && nodes + i != top_right &&
			   nodes + i != bottom_left) {
				bottom_right = nodes + i;
				break;
			}
		}
	}
	bottom_right->coord_set = true;
	bottom_right->i = bottom_left->i;
	bottom_right->j = top_right->j;


	size_t width = top_right->j + 1;
	size_t height = bottom_left->i + 1;
	assert(width == height && "Width and height were not equal.");

	size_t size = width;

	uint16_t middle_light = 0;

	for(size_t i = 0; i < MAX_NODES; i++) {
		if(!nodes[i].value) { continue; }

		if(nodes[i].i == size / 2 && nodes[i].j == size / 2) {
			middle_light = nodes[i].value;
		}
	}

	grid_size = width;

	return ANSWER_UINT64(middle_light);
}

void rotate_position_90_right(uint8_t s, size_t i, size_t j, size_t *out_i,
							  size_t *out_j) {
	*out_i = j;
	*out_j = s - 1 - i;
}

void flip_position_horizontal(uint8_t s, size_t i, size_t j, size_t *out_i,
							  size_t *out_j) {
	*out_i = i;
	*out_j = s - j - 1;
}

bool check_if_valid(size_t t1[2], size_t t2[2], size_t t3[2],
					size_t *out_offset_h, size_t *out_offset_v) {
	size_t i_1 = t1[0], j_1 = t1[1];
	size_t i_2 = t2[0], j_2 = t2[1];
	size_t i_3 = t3[0], j_3 = t3[1];

	// Assume A should be j=47 ,i=30
	size_t offset_h = 47 - j_1;
	size_t offset_v = 30 - i_1;
	i_2 += offset_v, j_2 += offset_h;
	i_3 += offset_v, j_3 += offset_h;

	if(i_2 == 59 && j_2 == 29 && i_3 == 35 && j_3 == 56) {
		*out_offset_h = offset_h;
		*out_offset_v = offset_v;
		return true;
	}
	return false;
}

answer_t day06_part_2(void *vparsed_input) {
	size_t transformations_1[8][2] = {0};
	size_t transformations_2[8][2] = {0};
	size_t transformations_3[8][2] = {0};
	size_t transformations_2026[8][2] = {0};

	transformations_1[0][0] = nodes[1].i;
	transformations_1[0][1] = nodes[1].j;

	transformations_2[0][0] = nodes[2].i;
	transformations_2[0][1] = nodes[2].j;

	transformations_3[0][0] = nodes[3].i;
	transformations_3[0][1] = nodes[3].j;

	transformations_2026[0][0] = nodes[2026].i;
	transformations_2026[0][1] = nodes[2026].j;

#define ROT(light, i_a, i_b)                                                   \
	do {                                                                       \
		rotate_position_90_right(grid_size, transformations_##light[i_a][0],   \
								 transformations_##light[i_a][1],              \
								 &transformations_##light[i_b][0],             \
								 &transformations_##light[i_b][1]);            \
	} while(0);

#define ROT_FOUR(i_a, i_b)                                                     \
	do {                                                                       \
		ROT(1, i_a, i_b);                                                      \
		ROT(2, i_a, i_b);                                                      \
		ROT(3, i_a, i_b);                                                      \
		ROT(2026, i_a, i_b);                                                   \
	} while(0);

#define FLIP(light, i_a, i_b)                                                  \
	do {                                                                       \
		flip_position_horizontal(grid_size, transformations_##light[i_a][0],   \
								 transformations_##light[i_a][1],              \
								 &transformations_##light[i_b][0],             \
								 &transformations_##light[i_b][1]);            \
	} while(0);

#define FLIP_FOUR(i_a, i_b)                                                    \
	do {                                                                       \
		FLIP(1, i_a, i_b);                                                     \
		FLIP(2, i_a, i_b);                                                     \
		FLIP(3, i_a, i_b);                                                     \
		FLIP(2026, i_a, i_b);                                                  \
	} while(0);

	ROT_FOUR(0, 1);	 // R
	ROT_FOUR(1, 2);	 // R^2
	ROT_FOUR(2, 3);	 // R^3
	FLIP_FOUR(0, 4); // H
	FLIP_FOUR(2, 5); // R^2 H
	FLIP_FOUR(1, 6); // R H
	FLIP_FOUR(3, 7); // R^3 H

	for(size_t ti = 0; ti < 8; ti++) {
		size_t offset_h, offset_v;
		if(check_if_valid(transformations_1[ti], transformations_2[ti],
						  transformations_3[ti], &offset_h, &offset_v)) {
			return ANSWER_UINT64_TUPLE(transformations_2026[ti][1] + offset_h,
									   transformations_2026[ti][0] + offset_v

			);
		}
	}

	return ANSWER_UINT64_TUPLE(0, 0);
}

void day06_free(void *vparsed_input) {
	ParsedInput *input = vparsed_input;
	free(input->connections);
	free(input);
}

const struct Day day06 = {
	.parse = day06_parse,
	.part_1 = day06_part_1,
	.part_2 = day06_part_2,
	.free = day06_free,
};
