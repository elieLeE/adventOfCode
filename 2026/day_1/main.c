#include <stdio.h>

#include "../../libC/src/io/io.h"
#include "../../libC/src/logger/logger.h"
#include "../../libC/src/macros.h"
#include "../../libC/src/utils.h"
#include "../../libC/src/containers/vector.h"

#define MAX_ID 999

typedef struct id_iter_t {
	int32_t counter;
	int val;
} id_iter_t;

generic_vector_t(id_iter, id_iter_t);

static inline int ids_iter_cpm(const void *id1, const void *id2)
{
	const id_iter_t *_id1 = (id_iter_t *)id1;
	const id_iter_t *_id2 = (id_iter_t *)id2;

	return _id1->counter - _id2->counter;
}

static inline int read_file(gv_t(id_iter) *vec)
{
	FILE *f;
	int cur_id, ret;

	f = RETHROW_PN(open_file("input.txt", "r"));

	while ((ret = fscanf(f, "%d", &cur_id)) != EOF) {
		if (cur_id < 0) {
			logger_fatal("negative value: %d", cur_id);
		}

		if (cur_id > MAX_ID) {
			logger_fatal("MAX_ID overtaken: %d", cur_id);
		}

		vec->tab[cur_id].counter++;
		vec->tab[cur_id].val = cur_id;
	}

	close_file(&f);

	return 0;
}

static inline void show_pb1_answer(gv_t(id_iter) *ids_iter)
{
	int res;
	int64_t len = ids_iter->len;

	res = ids_iter->tab[len - 1].val * ids_iter->tab[len - 2].val *
		ids_iter->tab[len - 3].val;
	printf("pb1: %d\n", res);
}

static inline void show_pb2_answer(gv_t(id_iter) *ids_iter)
{
	int res;
	long last_id_pos;

	gv_for_each_pos(pos, ids_iter) {
		if (ids_iter->tab[pos].counter != 0) {
			last_id_pos = pos;
			break;
		}
	}

	res = ids_iter->tab[last_id_pos].val *
		ids_iter->tab[last_id_pos + 1].val *
		ids_iter->tab[last_id_pos + 2].val;
	printf("pb2: %d\n", res);
}

int main()
{
	gv_t(id_iter) ids_iter;

	gv_init_size(&ids_iter, MAX_ID + 1);

	ids_iter.len = MAX_ID + 1;

	if (read_file(&ids_iter) < 0) {
		logger_error("error detected when reading the file");
	}

	gv_sort(&ids_iter, ids_iter_cpm);

	show_pb1_answer(&ids_iter);
	show_pb2_answer(&ids_iter);

	gv_wipe(&ids_iter, NULL);

	return 0;
}
