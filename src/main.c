#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

// Must be a power of two!
#define DAY_1_BUCKET_COUNT 256
#define DAY_1_MAX_IDS_PER_BUCKET 8

void day_1() {
	// Open file
	FILE* file = fopen("day_1_input.txt", "r");
	if (file == NULL) {
		puts("Cannot open file");
		return;
	}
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
					puts("Too many inputs");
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

int main() {
	day_1();
}