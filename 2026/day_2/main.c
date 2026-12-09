#include <stdio.h>

#include "../../libC/src/io/io.h"
#include "../../libC/src/logger/logger.h"
#include "../../libC/src/macros.h"

typedef enum way_point_t {
	RED 	= 0,
	ORANGE 	= 1,
	YELLOW 	= 2,
	GREEN 	= 3,
	BLUE 	= 4,
	VIOLET 	= 5,
} way_point_t;

static way_point_t get_way_point_value(char way_point)
{
	switch (way_point) {
	case 'r': return RED;
	case 'o': return ORANGE;
	case 'y': return YELLOW;
	case 'g': return GREEN;
	case 'b': return BLUE;
	case 'v': return VIOLET;
	}

	logger_fatal("Incorrect way point: '%c'", way_point);
	return 0;
}

static int get_distance(way_point_t orig, way_point_t dest)
{
	if (dest > orig) {
		return dest - orig;
	}
	return 6 - (orig - dest);
}

static void pb1(void)
{
	FILE *f;
	int way_point;
	way_point_t current_way_point = RED;
	int res = 0;

	f = open_file("input.txt", "r");
	if (f == NULL) {
		logger_error("error when trying to open file");
		return;
	}

	while ((way_point = fgetc(f)) != EOF) {
		if (way_point == '\n') {
			continue;
		}

		way_point_t way_point_val = get_way_point_value(way_point);
		res += get_distance(current_way_point, way_point_val);
		current_way_point = way_point_val;
	}

	close_file(&f);

	printf("pb1: %d\n", res);
}

typedef struct way_point_counter_t {
	way_point_t val;
	int counts;
} way_point_counter_t;

static void
set_way_points_tab_dist_max(way_point_t starting_wp,
							way_point_counter_t wps_conters[6])
{
	wps_conters[0].val = starting_wp;
	wps_conters[1].val = (starting_wp + 5) % 6;
	wps_conters[2].val = (starting_wp + 4) % 6;
	wps_conters[3].val = (starting_wp + 3) % 6;
	wps_conters[4].val = (starting_wp + 2) % 6;
	wps_conters[5].val = (starting_wp + 1) % 6;
}

static way_point_t
get_way_point_place(way_point_t starting_wp, way_point_t new_wp)
{
	return (starting_wp + (6 - new_wp)) % 6;
}

static int get_distance_wp_rearranged(way_point_counter_t wps[6])
{
	int res = 0;
	way_point_t previous_wp = RED;

	for (int i = 0; i < 6; i++) {
		if (wps[i].counts != 0) {
			res += get_distance(previous_wp, wps[i].val);
			res += (wps[i].counts - 1) * 6;
			previous_wp = wps[i].val;
		}
	}

	return res;
}

static void pb2(void)
{
	FILE *f;
	int way_point;
	way_point_counter_t wps[6] = {0};
	int res = 0;

	f = open_file("input.txt", "r");
	if (f == NULL) {
		logger_error("error when trying to open file");
		return;
	}

	set_way_points_tab_dist_max(RED, wps);

	while ((way_point = fgetc(f)) != EOF) {
		if (way_point == '\n') {
			continue;
		}
		way_point_t way_point_val = get_way_point_value(way_point);
		wps[get_way_point_place(RED, way_point_val)].counts++;
	}

	close_file(&f);

	res = get_distance_wp_rearranged(wps);

	printf("pb2: %d\n", res);
}

int main()
{
	pb1();
	pb2();

	return 0;
}
