#include "../aoc.h"
#include "../utils.h"
#include "../external/khash.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	int light;

	int *connected_lights;
	size_t connected_lights_len;
} connection_t;

typedef struct {
	int **data;
	size_t s;
} matrix_t;

matrix_t *calloc_matrix(size_t s) {
	matrix_t *b = malloc(sizeof(matrix_t));
	*b = (matrix_t){
		.data = malloc(sizeof(int *) * s),
		.s = s,
	};
	for(size_t i = 0; i < s; i++) {
		b->data[i] = malloc(sizeof(int) * s);
		memset(b->data[i], 0, sizeof(int) * s);
	}

	return b;
}

void free_matrix(matrix_t *matrix) {
	for(size_t i = 0; i < matrix->s; i++) {
		free(matrix->data[i]);
	}
	free(matrix->data);
	free(matrix);
}

typedef struct {
	connection_t *connections;
	size_t connections_len;

	matrix_t *base_matrix;
} ParsedInput;

void *day06_parse(const char *input_data, const size_t input_len) {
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
				cur_connection.connected_lights = realloc(
					cur_connection.connected_lights,
					sizeof(int) * ++cur_connection.connected_lights_len);
				cur_connection
					.connected_lights[cur_connection.connected_lights_len - 1] =
					cur_non_base;
				cur_non_base = 0;
			}
			c++;
		}

		cur_connection.connected_lights =
			realloc(cur_connection.connected_lights,
					sizeof(int) * ++cur_connection.connected_lights_len);
		cur_connection
			.connected_lights[cur_connection.connected_lights_len - 1] =
			cur_non_base;

		connections[i] = cur_connection;
		cur_connection = (connection_t){
			.connected_lights = NULL,
			.connected_lights_len = 0,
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

typedef struct node_t node_t;
struct node_t {
	uint16_t value;

	size_t i, j;
	bool coord_set;

	node_t **conns;
	size_t conns_len;
};

node_t *create_node(node_t ***nodes, size_t *nodes_len, uint16_t value) {
	node_t *new_node = malloc(sizeof(node_t));

	node_t **tmp = realloc(*nodes, sizeof(node_t *) * (*nodes_len + 1));
	tmp[*nodes_len] = new_node;

	*new_node = (node_t){.value = value,

						 .coord_set = false,

						 .conns = NULL,
						 .conns_len = 0};

	(*nodes_len)++;

	*nodes = tmp;

	return new_node;
}

node_t *find_node(node_t **nodes, size_t nodes_len, uint16_t value) {
	for(size_t i = 0; i < nodes_len; i++) {
		if(nodes[i]->value == value) { return nodes[i]; }
	}

	return NULL;
}

void connect_node(node_t ***nodes, size_t *nodes_len, uint16_t from,
				  uint16_t to) {
	node_t *from_node = find_node(*nodes, *nodes_len, from);
	if(!from_node) { from_node = create_node(nodes, nodes_len, from); }

	node_t *to_node = find_node(*nodes, *nodes_len, to);
	if(!to_node) { to_node = create_node(nodes, nodes_len, to); }

	from_node->conns = realloc(from_node->conns,
							   sizeof(connection_t *) * ++from_node->conns_len);
	from_node->conns[from_node->conns_len - 1] = to_node;
}

KHASH_MAP_INIT_INT64(VisitedMap, void *)

#define DIR_RIGHT 0
#define DIR_DOWN 1

node_t *traverse_to_corner(node_t *prev, node_t *cur, uint8_t direction,
						   khash_t(VisitedMap) * *visited_map, size_t nodes_len,
						   node_t **nodes) {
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

	if(cur->conns_len == 2) return cur;

	for(size_t i = 0; i < cur->conns_len; i++) {
		node_t *next = cur->conns[i];

		if(next == prev) continue;

		if(next->conns_len == 2 || next->conns_len == 3) {
			node_t *corner = traverse_to_corner(cur, next, direction,
												visited_map, nodes_len, nodes);

			if(corner) return corner;
		}
	}

	return NULL;
}

void traverse_right_and_propagate_down(node_t *prev, node_t *cur) {
	if(prev == cur) { return; }

	for(size_t i = 0; i < cur->conns_len; i++) {
		node_t *next = cur->conns[i];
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

node_t **build_nodes(connection_t *connections, size_t connections_len,
					 size_t *out_nodes_len) {
	node_t **nodes = NULL;
	size_t nodes_len = 0;

	for(size_t i = 0; i < connections_len; i++) {
		for(size_t j = 0; j < connections[i].connected_lights_len; j++) {
			connect_node(&nodes, &nodes_len, connections[i].light,
						 connections[i].connected_lights[j]);
			connect_node(&nodes, &nodes_len, connections[i].connected_lights[j],
						 connections[i].light);
		}
	}

	*out_nodes_len = nodes_len;
	return nodes;
}

void free_nodes(node_t **nodes, size_t nodes_len) {
	for(size_t i = 0; i < nodes_len; i++) {
		free(nodes[i]->conns);
		free(nodes[i]);
	}
	free(nodes);
}

answer_t day06_part_1(void *vparsed_input) {
	ParsedInput *input = vparsed_input;

	size_t nodes_len;
	node_t **nodes =
		build_nodes(input->connections, input->connections_len, &nodes_len);

	uint64_t min_connections = UINT64_MAX;
	uint64_t max_connections = 0;

	for(size_t i = 0; i < nodes_len; i++) {
		if(nodes[i]->conns_len < min_connections) {
			min_connections = nodes[i]->conns_len;
		}
		if(nodes[i]->conns_len > max_connections) {
			max_connections = nodes[i]->conns_len;
		}
	}

	assert(min_connections == 2 && "Min connections for the grid was not 2.");
	assert(max_connections == 4 && "Max connections for the grid was not 4.");


	node_t *top_left = NULL;
	for(size_t i = 0; i < nodes_len; i++) {
		if(nodes[i]->conns_len == min_connections) {
			top_left = nodes[i];
			break;
		}
	}
	top_left->coord_set = true;
	top_left->i = 0;
	top_left->j = 0;

	khash_t(VisitedMap) *visited_map = kh_init(VisitedMap);
	node_t *top_right =
		traverse_to_corner(top_left, top_left->conns[0], DIR_RIGHT,
						   &visited_map, nodes_len, nodes);
	kh_destroy(VisitedMap, visited_map);

	visited_map = kh_init(VisitedMap);
	node_t *bottom_left = traverse_to_corner(
		top_left, top_left->conns[1], DIR_DOWN, &visited_map, nodes_len, nodes);
	kh_destroy(VisitedMap, visited_map);


	for(size_t i = 0; i <= bottom_left->i; i++) {
		for(size_t node_i = 0; node_i < nodes_len; node_i++) {
			if(nodes[node_i]->coord_set && nodes[node_i]->i == i &&
			   nodes[node_i]->j == 0) {
				traverse_right_and_propagate_down(NULL, nodes[node_i]);
				break;
			}
		}
	}


	node_t *bottom_right = NULL;
	for(size_t i = 0; i < nodes_len; i++) {
		if(nodes[i]->conns_len == 2) {
			if(nodes[i] != top_left && nodes[i] != top_right &&
			   nodes[i] != bottom_left) {
				bottom_right = nodes[i];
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

	matrix_t *base_matrix = calloc_matrix(size);
	for(size_t i = 0; i < size; i++) {
		for(size_t j = 0; j < size; j++) {
			for(size_t node_i = 0; node_i < nodes_len; node_i++) {
				if(nodes[node_i]->i == i && nodes[node_i]->j == j) {
					base_matrix->data[i][j] = nodes[node_i]->value;
				}
			}
		}
	}

	input->base_matrix = base_matrix;

	uint16_t middle_light = 0;

	for(size_t i = 0; i < nodes_len; i++) {
		if(nodes[i]->i == size / 2 && nodes[i]->j == size / 2) {
			middle_light = nodes[i]->value;
		}
	}

	free_nodes(nodes, nodes_len);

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

bool get_light_position(const matrix_t *matrix, uint16_t light, size_t *out_i,
						size_t *out_j) {
	for(size_t i = 0; i < matrix->s; i++) {
		for(size_t j = 0; j < matrix->s; j++) {
			if(matrix->data[i][j] == light) {
				*out_i = i;
				*out_j = j;
				return true;
			}
		}
	}

	return false;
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
	ParsedInput *input = vparsed_input;

	size_t transformations_1[8][2] = {0};
	size_t transformations_2[8][2] = {0};
	size_t transformations_3[8][2] = {0};
	size_t transformations_2026[8][2] = {0};

	get_light_position(input->base_matrix, 1, &transformations_1[0][0],
					   &transformations_1[0][1]);
	get_light_position(input->base_matrix, 2, &transformations_2[0][0],
					   &transformations_2[0][1]);
	get_light_position(input->base_matrix, 3, &transformations_3[0][0],
					   &transformations_3[0][1]);
	get_light_position(input->base_matrix, 2026, &transformations_2026[0][0],
					   &transformations_2026[0][1]);

#define ROT(light, i_a, i_b)                                                   \
	do {                                                                       \
		rotate_position_90_right(                                              \
			input->base_matrix->s, transformations_##light[i_a][0],            \
			transformations_##light[i_a][1], &transformations_##light[i_b][0], \
			&transformations_##light[i_b][1]);                                 \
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
		flip_position_horizontal(                                              \
			input->base_matrix->s, transformations_##light[i_a][0],            \
			transformations_##light[i_a][1], &transformations_##light[i_b][0], \
			&transformations_##light[i_b][1]);                                 \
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

	for(size_t i = 0; i < input->connections_len; i++) {
		free(input->connections[i].connected_lights);
	}
	free(input->connections);

	free_matrix(input->base_matrix);
	free(input);
}

const struct Day day06 = {
	.parse = day06_parse,
	.part_1 = day06_part_1,
	.part_2 = day06_part_2,
	.free = day06_free,
};
