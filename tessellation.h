//tesselating program, using earclipping
#ifndef TESSELLATION_H
#define TESSELLATION_H

#include "vertex.h"

//Single 2D triangle
typedef struct{
	Point v[3];
} Triangle;

//Dynamic array of triangles
typedef struct{
	Triangle *triangles; 
	int count;
} TriangleList;

//Function prototypes
TriangleList create_triangle_list(void);
void push_triangle(TriangleList *list, Point p0, Point p1, Point p2);
void free_triangle_list(TriangleList *list);

//Earclipping
TriangleList tessellate_polygon(const Polygon *poly);

#endif
