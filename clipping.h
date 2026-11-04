//Sutherland-Hodgman polygon clipping from class
#ifndef CLIPPING_H
#define CLIPPING_H

#include "vertex.h"

//Whole clipping function, against all of our borders
Polygon clip_polygon(const Polygon *poly, float xmin, float xmax, float ymin, float ymax);

#endif
