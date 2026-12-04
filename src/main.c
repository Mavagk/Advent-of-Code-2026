#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

// Must be a power of two!
#define DAY_1_BUCKET_COUNT 64
#define MAX_DAY_1_IDS_PER_BUCKET 128

void day_1() {
	// Open file
	FILE* file = fopen("day_1_input.txt", "r");
	if (file == NULL) {
		puts("Cannot open file");
		return;
	}
	// Init buckets
	int id_buckets[DAY_1_BUCKET_COUNT][MAX_DAY_1_IDS_PER_BUCKET];
	unsigned count_buckets[DAY_1_BUCKET_COUNT][MAX_DAY_1_IDS_PER_BUCKET];
	for (unsigned x = 0; x < DAY_1_BUCKET_COUNT; x++) count_buckets[x][0] = 0;
	// Read ids into buckets
	while (true) {
		int id;
		int read_result = fscanf(file, "%d", &id);
		if (read_result == EOF) break;
		unsigned bucket = id & (DAY_1_BUCKET_COUNT - 1);
		int *id_bucket = id_buckets[bucket];
		unsigned *count_bucket = count_buckets[bucket];
		for (unsigned x = 0;; x++) {
			if (count_bucket[x] == 0) {
				if (x == MAX_DAY_1_IDS_PER_BUCKET - 1) {
					puts("Too many inputs");
					return;
				}
				id_bucket[x] = id;
				count_bucket[x] = 1;
				count_bucket[x + 1] = 0;
				break;
			}
			if (id_bucket[x] == id) {
				count_bucket[x]++;
				break;
			}
		}
	}
	// Find top 3 ids
	int top_ids[4];
	unsigned top_id_counts[4] = {0, 0, 0, 0};
	for (unsigned bucket = 0; bucket < DAY_1_BUCKET_COUNT; bucket++) {
		int *id_bucket = id_buckets[bucket];
		unsigned *count_bucket = count_buckets[bucket];
		for (unsigned x = 0;; x++) {
			unsigned count = count_bucket[x];
			if (count == 0) break;
			int id_of_cell = id_bucket[x];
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
	// Multiply and print
	printf("%d", top_ids[3] * top_ids[2] * top_ids[1]);
}

int main() {
	day_1();
}