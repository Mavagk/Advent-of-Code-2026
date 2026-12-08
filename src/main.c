#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>

/// Opens a file or terminates the program if it can't be opened.
FILE *open_file(const char *filename) {
	FILE *file = fopen(filename, "r");
	if (file == NULL) {
		printf("Error: Cannot open file %s\n", filename);
		exit(EXIT_FAILURE);
	}
}

/// Reads a single char from a file or returns '\0' if EOF is encountered.
char read_char(FILE *file) {
	int result = fgetc(file);
	return result == EOF? '\0': result;
}

/// Converts one of the roygbv letters to an id 0-5.
uint_fast8_t color_letter_to_id(char letter) {
	switch (letter) {
		case 'r':
			return 0;
		case 'o':
			return 1;
		case 'y':
			return 2;
		case 'g':
			return 3;
		case 'b':
			return 4;
		case 'v':
			return 5;
	}
}

// Must be a power of two!
#define DAY_1_BUCKET_COUNT 256
#define DAY_1_MAX_IDS_PER_BUCKET 8

void day_1() {
	// Open file
	FILE *file = open_file("day_1_input.txt");
	// Init buckets
	int id_buckets[DAY_1_BUCKET_COUNT][DAY_1_MAX_IDS_PER_BUCKET];
	unsigned count_buckets[DAY_1_BUCKET_COUNT][DAY_1_MAX_IDS_PER_BUCKET];
	for (unsigned x = 0; x < DAY_1_BUCKET_COUNT; x++) count_buckets[x][0] = 0;
	// Read ids into buckets
	while (true) {
		// Read id
		int id;
		int read_result = fscanf(file, "%d", &id);
		if (read_result == EOF) break;
		// Find the buck to put it in
		unsigned bucket = id & (DAY_1_BUCKET_COUNT - 1);
		int *id_bucket = id_buckets[bucket];
		unsigned *count_bucket = count_buckets[bucket];
		// Go through cells in the bucket
		for (unsigned cell_index = 0;; cell_index++) {
			// If we find a cell with no uses, put the id here
			if (count_bucket[cell_index] == 0) {
				if (cell_index == DAY_1_MAX_IDS_PER_BUCKET - 1) {
					puts("Error: Too many inputs");
					return;
				}
				id_bucket[cell_index] = id;
				count_bucket[cell_index] = 1;
				count_bucket[cell_index + 1] = 0; // The next cell should now have no uses
				break;
			}
			// If we find the cell of this id, increment the count
			if (id_bucket[cell_index] == id) {
				count_bucket[cell_index]++;
				break;
			}
		}
	}
	fclose(file);
	// Find top 3 ids
	int top_ids[4];
	unsigned top_id_counts[4] = {0, 0, 0, 0};
	puts("Id, \tcount, \tbucket:");
	for (unsigned bucket = 0; bucket < DAY_1_BUCKET_COUNT; bucket++) {
		int *id_bucket = id_buckets[bucket];
		unsigned *count_bucket = count_buckets[bucket];
		for (unsigned x = 0;; x++) {
			unsigned count = count_bucket[x];
			if (count == 0) break;
			int id_of_cell = id_bucket[x];
			printf("\t%d\t%u\t%u\n", id_of_cell, count, bucket);
			top_id_counts[0] = count;
			top_ids[0] = id_of_cell;
			for (unsigned y = 0; y < 3; y++) {
				if (top_id_counts[y] > top_id_counts[y + 1]) {
					unsigned temp_count = top_id_counts[y + 1];
					top_id_counts[y + 1] = top_id_counts[y];
					top_id_counts[y] = temp_count;
					int temp_id = top_ids[y + 1];
					top_ids[y + 1] = top_ids[y];
					top_ids[y] = temp_id;
				}
			}
		}
	}
	printf("Top 3 id product: \t%d\n", top_ids[3] * top_ids[2] * top_ids[1]);
	// Find bottom 3 ids
	int bottom_ids[4];
	unsigned bottom_id_counts[4] = {UINT_MAX, UINT_MAX, UINT_MAX, UINT_MAX};
	for (unsigned bucket = 0; bucket < DAY_1_BUCKET_COUNT; bucket++) {
		int *id_bucket = id_buckets[bucket];
		unsigned *count_bucket = count_buckets[bucket];
		for (unsigned x = 0;; x++) {
			unsigned count = count_bucket[x];
			if (count == 0) break;
			int id_of_cell = id_bucket[x];
			bottom_id_counts[0] = count;
			bottom_ids[0] = id_of_cell;
			for (unsigned y = 0; y < 3; y++) {
				if (bottom_id_counts[y] < bottom_id_counts[y + 1]) {
					unsigned temp_count = bottom_id_counts[y + 1];
					bottom_id_counts[y + 1] = bottom_id_counts[y];
					bottom_id_counts[y] = temp_count;
					int temp_id = bottom_ids[y + 1];
					bottom_ids[y + 1] = bottom_ids[y];
					bottom_ids[y] = temp_id;
				}
			}
		}
	}
	printf("Bottom 3 id product: \t%d\n", bottom_ids[3] * bottom_ids[2] * bottom_ids[1]);
}

uint_fast8_t day_2_distance_between_points(uint_fast8_t a, uint_fast8_t b) {
	return b > a? b - a: 5 - a + b + 1;
}

void day_2() {
	// Open file
	FILE *file = open_file("day_2_input.txt");
	// Read file and get total distance
	uint_fast8_t current_waypoint_id = 0;
	unsigned total_distance = 0;
	unsigned counts[6] = {1, 0, 0, 0, 0, 0};
	while (true) {
		char letter = read_char(file);
		if (letter == '\0') break;
		uint_fast8_t waypoint_id = color_letter_to_id(letter);
		counts[waypoint_id]++;
		total_distance += day_2_distance_between_points(current_waypoint_id, waypoint_id);
		current_waypoint_id = waypoint_id;
	}
	fclose(file);
	printf("Distance: %u\n", total_distance);
	// Get rearranged total distance
	unsigned rearranged_total_distance = 0;
	for (uint_fast8_t x = 0; x < 6; x++) rearranged_total_distance += counts[x] != 0? (counts[x] - 1) * 6: 0;
	uint_fast8_t last_x = 0;
	for (uint_fast8_t x = 6; x > 0; x--) {
		if (counts[x] == 0) continue;
		rearranged_total_distance += day_2_distance_between_points(last_x, x);
		last_x = x;
	}
	printf("Rearranged distance: %u\n", rearranged_total_distance);
}

void day_3() {
	// Open file
	FILE *file = open_file("day_3_input.txt");
	// Read map
	uint_fast8_t width = 0;
	bool map[0x10000];
	for (uint_fast16_t x = 0;;) {
		switch (read_char(file)) {
			case '\0':
				goto read_map_end;
			case '\n':
				if (width == 0) width = x;
				break;
			case '.':
				map[x] = false;
				x++;
				break;
			case '#':
				map[x] = true;
				x++;
				break;
		}
	}
	read_map_end:
	fclose(file);
	printf("Width: %" PRIuFAST8 "\n", width);
	// Count squares
	uint_fast32_t square_count = 0;
	for (uint_fast8_t x = 0; x < width - 1; x++) {
		for (uint_fast8_t y = 0; y < width - 1; y++) {
			if (!map[(uint_fast32_t)y * width + x]) continue;
			uint_fast8_t max_box_width = width - (x > y? x: y) - 1;
			for (uint_fast8_t box_width = 1; box_width <= max_box_width; box_width++) {
				if (map[(uint_fast32_t)y * width + x + box_width] && map[(uint_fast32_t)(y + box_width) * width + x] && map[(uint_fast32_t)(y + box_width) * width + x + box_width])
					square_count++;
			}
		}
	}
	printf("Square count: %" PRIuFAST32 "\n", square_count);
	// Count rotated squares
	uint_fast32_t rotated_square_count = 0;
	for (uint_fast8_t top_left_x = 0; top_left_x < width - 1; top_left_x++) {
		for (uint_fast8_t top_left_y = 0; top_left_y < width - 1; top_left_y++) {
			// Make sure the top left cell is a tree
			if (!map[(uint_fast32_t)top_left_y * width + top_left_x]) continue;
			for (uint_fast8_t top_right_x = top_left_x + 1; top_right_x < width; top_right_x++) {
				for (uint_fast8_t top_right_y = top_left_y; top_right_y < width; top_right_y++) {
					// Make sure the top right cell is a tree
					if (!map[(uint_fast32_t)top_right_y * width + top_right_x]) continue;
					uint_fast8_t offset_x = top_right_x - top_left_x;
					uint_fast8_t offset_y = top_right_y - top_left_y;
					// Make sure the bottom left cell is a tree
					int_fast16_t bottom_left_x = (int_fast16_t)top_left_x - (int_fast16_t)offset_y;
					uint_fast16_t bottom_left_y = (uint_fast16_t)top_left_y + offset_x;
					if (bottom_left_x < 0 || bottom_left_x >= width || bottom_left_y >= width || !map[(uint_fast32_t)bottom_left_y * width + (uint_fast32_t)bottom_left_x]) continue;
					// Make sure the bottom right cell is a tree
					uint_fast8_t bottom_right_x = top_right_x - offset_y;
					uint_fast16_t bottom_right_y = (uint_fast16_t)top_right_y + offset_x;
					if (bottom_right_x >= width || bottom_right_y >= width || !map[(uint_fast32_t)bottom_right_y * width + (uint_fast32_t)bottom_right_x]) continue;
					// Increment count if this is a square
					rotated_square_count++;
				}
			}
		}
	}
	printf("Rotated square count: %" PRIuFAST32 "\n", rotated_square_count);
}

void day_4() {
	uint_fast32_t sum = 0;
	// Open file
	FILE *file = open_file("day_4_input.txt");
	// For each line
	int_fast8_t all_ids[0x10000];
	uint_fast16_t all_ids_length = 0;
	while (true) {
		// Read line
		int_fast8_t line_ids[256];
		uint_fast8_t line_length;
		bool is_last_line = false;
		for (line_length = 0;;) {
			char chr = read_char(file);
			switch(chr) {
				case '\0':
					is_last_line = true;
					goto read_line_end;
				case '\n':
					goto read_line_end;
				case '?':
					line_ids[line_length] = -1;
					all_ids[all_ids_length] = -1;
					line_length++;
					all_ids_length++;
					break;
				default:
					all_ids[all_ids_length] = line_ids[line_length] = color_letter_to_id(chr);
					line_length++;
					all_ids_length++;
					break;
			}
		}
		read_line_end:
		// For each instruction length
		if (line_length != 0) for (uint_fast8_t instruction_length = 1;; instruction_length++) {
			
			bool did_succeed = true;
			int_fast8_t instructions[256];
			for (uint_fast8_t x = 0; x < instruction_length; x++) instructions[x] = -1;
			for (uint_fast8_t x = 0; x < line_length; x++) {
				uint_fast8_t instruction_index = x % instruction_length;
				if (instructions[instruction_index] == -1) instructions[instruction_index] = line_ids[x];
				else if (line_ids[x] != -1 && instructions[instruction_index] != line_ids[x]) {
					did_succeed = false;
					break;
				}
			}
			if (did_succeed) {
				sum += instruction_length;
				break;
			}
		}
		//
		if (is_last_line) break;
	}
	fclose(file);
	printf("Total instructions: %" PRIuFAST32 "\n", sum);
	// Get total instructions for the combined barcode
	uint_fast16_t all_ids_instruction_length;
	for (uint_fast16_t instruction_length = 1;; instruction_length++) {
		bool did_succeed = true;
		int_fast8_t instructions[0x10000];
		for (uint_fast16_t x = 0; x < instruction_length; x++) instructions[x] = -1;
		for (uint_fast16_t x = 0; x < all_ids_length; x++) {
			uint_fast16_t instruction_index = x % instruction_length;
			if (instructions[instruction_index] == -1) instructions[instruction_index] = all_ids[x];
			else if (all_ids[x] != -1 && instructions[instruction_index] != all_ids[x]) {
				did_succeed = false;
				break;
			}
		}
		if (did_succeed) {
			all_ids_instruction_length = instruction_length;
			break;
		}
	}
	printf("Total instructions for combined barcode: %" PRIuFAST32 "\n", all_ids_instruction_length);
}

int main() {
	day_4();
}