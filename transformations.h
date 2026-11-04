//Transformations programs, Scaling, Rotating, Reflecting
#ifndef TRANSFORMATIONS_H
#define TRANSFORMATIONS_H

#include <math.h>
#include "vertex.h"

//Matrix
typedef struct {
    float m[3][3];
} Matrix;

//Matrix operations
Matrix identity_matrix(void);
Matrix translate_matrix(float dx, float dy);
Matrix scale_matrix(float sx, float sy);
Matrix rotate_matrix(float angle_degrees);
Matrix reflect_vertical(void);

//Matrix multiplication & polygon application
Matrix mutltiply_matrix(Matrix A, Matrix B);
Polygon transform_polygon(Matrix M, const Polygon *tre);

//Transformation pipeline
Polygon transform_tree(const Polygon *src, float pivotX, float pivotY, float scale, float angle_degrees, int is_reflected);

#endif
