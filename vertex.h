//Vertex.h for our dynamic vertex data structure
#ifndef VERTEX_H
#define VERTEX_H

#include<stdio.h>
#include<stdlib.h>
#include<math.h>

//Homogenous strucutre
typedef struct {
    float x;
    float y;
    float w;
} Point;

//Polygon Building
typedef struct{
    Point *vertices; //dynamically allocated points
    int count; // How many points in our polygon
} Polygon;

//memory handling
Polygon create_polygon(void);
void push_point(Polygon *p, float x, float y, float w);
void free_polygon(Polygon *p);

//Tree building
Polygon build_tree(float centerX, float startY);

#endif
