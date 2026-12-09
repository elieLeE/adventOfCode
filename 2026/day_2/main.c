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

int main()
{
	pb1();

	return 0;
}
