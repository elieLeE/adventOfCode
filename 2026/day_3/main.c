#include <stdio.h>

#include "../../libC/src/io/io.h"
#include "../../libC/src/logger/logger.h"
#include "../../libC/src/macros.h"
#include "../../libC/src/utils.h"
#include "../../libC/src/containers/vector.h"

typedef struct tree_t {
	int x, y;
} tree_t;

generic_vector_t(trees_line, tree_t);
generic_vector_t(trees_map, gv_t(trees_line));

static void trees_map_wipe(void **_trees_line)
{
	gv_t(trees_line) *trees_line = (gv_t(trees_line) *)_trees_line;
	gv_wipe(trees_line, NULL);
}

static int cmp_tree_col(const void *_t1, const void *_t2)
{
	const tree_t *t1 = (tree_t *)_t1;
	const tree_t *t2 = (tree_t *)_t2;

	return t1->y - t2->y;
}

static void read_map_trees(const char *file_name, gv_t(trees_map) *out)
{
	FILE *f = open_file(file_name, "r");
	char c;
	int line = 0, col = 0;
	gv_t(trees_line) *trees_line = NULL;

	while ((c = fgetc(f)) != EOF) {
		if (c == '\n') {
			line++;
			col = 0;
			trees_line = NULL;

			continue;
		}

		if (trees_line == NULL) {
			trees_line = gv_grow1(out);
			gv_init(trees_line);
		}

		if (c == '#') {
			tree_t *tree = gv_grow1(trees_line);

			tree->x = line;
			tree->y = col;
		}
		col++;
	}
	close_file(&f);
}

static int get_trees_square_count_in_map(const gv_t(trees_map) *in)
{
	int count = 0;

	for (int i = 0; i < in->len - 1; i++) {
		const gv_t(trees_line) *trees_line = &in->tab[i];

		for (int j = 0; j < trees_line->len - 1; j++) {
			const tree_t *tree1 = &trees_line->tab[j];

			for (int k = j + 1; k < trees_line->len; k++) {
				const tree_t *tree2 = &trees_line->tab[k];
				tree_t tpm;
				int square_side = tree2->y - tree1->y;

				tpm.x = i + square_side;

				if (tpm.x >= in->len) {
					continue;
				}

				tpm.y = tree1->y;
				if (gv_find(&(in->tab[tpm.x]), tpm, GV_DICHOTOMY_SEARCH,
							  cmp_tree_col) < 0)
				{
					continue;
				}

				tpm.y = tree2->y;
				if (gv_find(&(in->tab[tpm.x]), tpm, GV_DICHOTOMY_SEARCH,
							  cmp_tree_col) < 0)
				{
					continue;
				}
				count++;;
			}
		}
	}
	
	return count;
}

static void display_pb1_resp(const gv_t(trees_map) *in)
{
	printf("pb1: %d\n", get_trees_square_count_in_map(in));
}

int main()
{
	gv_t(trees_map) trees_map;

	gv_init(&trees_map);

	read_map_trees("input.txt", &trees_map);

	display_pb1_resp(&trees_map);

	gv_wipe(&trees_map, trees_map_wipe);

	return 0;
}
