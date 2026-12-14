#include <stdio.h>

#include "../../libC/src/io/io.h"
#include "../../libC/src/logger/logger.h"
#include "../../libC/src/macros.h"
#include "../../libC/src/utils.h"
#include "../../libC/src/containers/vector.h"
#include "../../libC/src/containers/liste.h"

#define MAX_ID 999

typedef enum barcode_elem_t {
	RED = 0,
	ORANGE = 1,
	YELLOW = 2,
	GREEN = 3,
	BLUE = 4,
	VIOLET = 5,
	UNKNWON = 6,
} barcode_elem_t;

typedef struct barcode_elt_test_t {
	barcode_elem_t val;
	bool already_used;
} barcode_elt_test_t;

generic_vector_t(barcode, barcode_elem_t);
generic_vector_t(barcode_test, barcode_elt_test_t);

static int get_barcode_elem_val(char c)
{
	switch (c) {
	case 'r': return RED;
	case 'o': return ORANGE;
	case 'y': return YELLOW;
	case 'g': return GREEN;
	case 'b': return BLUE;
	case 'v': return VIOLET;
	case '?': return UNKNWON;
	}

	logger_fatal("element '%c' does not exist", c);
	return -1;
}

static char get_barcode_elem_from_val(int val)
{
	switch (val) {
	case RED: return 'r';
	case ORANGE: return 'o';
	case YELLOW: return 'y';
	case GREEN: return 'g';
	case BLUE: return 'b';
	case VIOLET: return 'v';
	case UNKNWON: return '?';
	}

	logger_fatal("element with value %d does not exist", val);
	return -1;
}

static int
read_next_barcode(FILE *f, gv_t(barcode) *out, bool stop_at_new_line)
{
	int c;

	while ((c = fgetc(f)) != EOF) {
		barcode_elem_t val;

		if (c == '\n') {
			if (stop_at_new_line) {
				return 0;
			}
			continue;	
		}
		
		val = (barcode_elem_t) get_barcode_elem_val(c);
		gv_append(out, val);
	}

	return EOF;
}

static void
fill_diff_elts_from_barcode(const gv_t(barcode) *barcode,
							gv_t(barcode_test) *diff_elts)
{
	gv_for_each_p(val_p, barcode) {
		barcode_elem_t val = *val_p;
		bool elt_already_added = false;

		if (val == UNKNWON) {
			continue;
		}

		gv_for_each_pos(pos, diff_elts) {
			if (diff_elts->tab[pos].val == val) {
				elt_already_added = true;
				break;
			}
		}
		if (!elt_already_added) {
			barcode_elt_test_t *new_elt = gv_grow1(diff_elts);

			new_elt->val = val;
			new_elt->already_used = false;
		}
	}
}

bool can_inst_generate_barcode(const gv_t(barcode) *barcode,
							   const gv_t(barcode) *inst)
{
	gv_for_each_pos(pos, barcode) {
		long inst_pos;

		if (barcode->tab[pos] == UNKNWON) {
			continue;
		}

		inst_pos = pos % inst->len;
		if (inst->tab[inst_pos] != barcode->tab[pos]) {
			return false;
		}
	}

	return true;
}

static bool is_there_valid_combi(const gv_t(barcode) *aim,
								 gv_t(barcode_test) *barcode_test,
								 gv_t(barcode) *combi_test,
								 int64_t iter_count)
{
	if (iter_count == 0) {
		return can_inst_generate_barcode(aim, combi_test);
	}

	gv_for_each_pos(pos, barcode_test) {
		barcode_elt_test_t *elt_test = &(barcode_test->tab[pos]);

		if (elt_test->already_used) {
			continue;
		}
		gv_append(combi_test, elt_test->val);
		elt_test->already_used = true;

		if (is_there_valid_combi(aim, barcode_test, combi_test, iter_count - 1))
		{
			return true;
		}

		/* can keep the same address. No added elements in 'barcode_test'. */
		elt_test->already_used = false;
		combi_test->len--;
	}

	return false;
}

static void gv_wipe_barcode_test(void *_barcode_test)
{
	gv_t(barcode_test) *barcode_test = (gv_t(barcode_test) *)_barcode_test;
	gv_delete(barcode_test, NULL);
}

static void build_barcode_test_list(gv_t(barcode_test) *in,
									generic_liste_t *out)
{
	int elt_count_to_add;
	generic_liste_t last_before_adding;

	if (out->len == 0) {
		gv_t(barcode_test) *new;
		new = gv_new(barcode_test);

		gv_init_size(new, in->len);

		gv_copy_all(in, new);

		gl_append(out, new);
	}

	elt_count_to_add = ((gv_t(barcode_test) *)(out->end->data))->len;

	last_before_adding = *out;
	gl_for_each_rev(elt, last_before_adding.end) {
		gv_t(barcode_test) *tmp = (gv_t(barcode_test) *)(elt->data);

		if (tmp->len < elt_count_to_add - 1) {
			continue;
		}

		gv_for_each_pos(pos, in) {
			gv_t(barcode_test) *new;
			new = gv_new(barcode_test);
			gv_init_size(new, tmp->len);

			gv_copy_all(tmp, new);

			barcode_elt_test_t *elt = gv_grow1(new);
			elt->val = in->tab[pos].val;
			elt->already_used = false;

			gl_append(out, new);
		}
	}
}

int get_barcode_min_instructions(const gv_t(barcode) *barcode,
								 gv_t(barcode_test) *barcode_min_elts)
{
	int res = -1;
	int nb_elt_to_add = 0;
	gv_t(barcode) sol;
	generic_liste_t barcode_test_list;

	if (barcode_min_elts->len == 0 || barcode_min_elts->len == 1) {
		return 1;
	}

	gv_init(&sol);

	if (is_there_valid_combi(barcode, barcode_min_elts, &sol,
							 barcode_min_elts->len))
	{
		res = barcode_min_elts->len;
	}

	gl_init(&barcode_test_list);

	while (res == -1) {
		/* barcode_elt_test_t *elt_test; */
		gv_t(barcode_test) *last_elt;

		build_barcode_test_list(barcode_min_elts, &barcode_test_list);

		gl_for_each(elt_list, barcode_test_list.first) {
			gv_t(barcode_test) *barcode_test =
				(gv_t(barcode_test) *)elt_list->data;

			if (is_there_valid_combi(barcode, barcode_test, &sol,
									 barcode_test->len))
			{
				res = barcode_test->len;
				break;
			}
		}

		last_elt = (gv_t(barcode_test) *)(barcode_test_list.end->data);
		if (last_elt->len > barcode->len) {
			printf("SOLUTION NOT FOUND\n");
			assert(false);
		}
		nb_elt_to_add++;
	}

	gv_wipe(&sol, NULL);
	gl_wipe(&barcode_test_list, gv_wipe_barcode_test);

	return res;
}

static int get_pb1_sol(void)
{
	int count = 0;
	FILE *f;
	gv_t(barcode) barcode;
	gv_t(barcode_test) barcode_min_elts;

	gv_init(&barcode);
	gv_init(&barcode_min_elts);

	f = open_file("input.txt", "r");

	while (read_next_barcode(f, &barcode, true) != EOF) {
		fill_diff_elts_from_barcode(&barcode, &barcode_min_elts);
		count += get_barcode_min_instructions(&barcode, &barcode_min_elts);

		gv_fast_clear(&barcode);
		gv_fast_clear(&barcode_min_elts);
	}

	close_file(&f);

	gv_wipe(&barcode_min_elts, NULL);
	gv_wipe(&barcode, NULL);

	return count;
}

int main()
{
	printf("pb1: %d\n", get_pb1_sol());

	return 0;
}
