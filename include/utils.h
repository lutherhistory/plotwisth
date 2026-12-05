#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

#define WIDTH  800
#define HEIGHT 600

#define CHECK_SDL(cond, msg)\
    do {\
	if (!(cond)) {\
	    fprintf(stderr, "ERROR: %s\n", msg);\
	    goto defer;\
	}\
    } while (0)


#define BG 0x212121
#define YELLOW 0xffdd33

#define HEXCOLOR(c, a)\
    ((c >> 16) & 0xff), \
    ((c >>  8) & 0xff), \
    ((c >>  0) & 0xff), \
    ((c >>  0) & 0xff) \

#endif // UTILS_H
