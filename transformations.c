#include "transformations.h"
#include "vertex.h"

static const float PI = 3.1459265358979323846f;

//Identity Matrix
Matrix identity_matrix(void){
    Matrix mat = {{{1.0f, 0.0f, 0.0f},
                    {0.0f, 1.0f, 0.0f},
                    {0.0f, 0.0f, 1.0f}}};
    return mat;
}

//Translation Matrix
Matrix translate_matrix(float dx, float dy){
    Matrix mat = identity_matrix();
    mat.m[0][2] = dx;
    mat.m[1][2] = dy;
    return mat;
}

//Scaling Matrix
Matrix scale_matrix(float sx, float sy){
    Matrix mat = identity_matrix();
    mat.m[0][0] = sx;
    mat.m[1][1] = sy;
    return mat;
}

//Rotation Matrix
Matrix rotate_matrix(float angle_degrees){
    Matrix mat = identity_matrix();
    float rad = angle_degrees * (PI / 180.0f);
    float c = cosf(rad);
    float s = sinf(rad);

    mat.m[0][0] = c;
    mat.m[0][1] = -s;
    mat.m[1][0] = s;
    mat.m[1][1] = c;
    
    return mat;
}

Matrix reflect_vertical(void){
    Matrix mat = identity_matrix();
    mat.m[0][0] = -1.0f;
    return mat;
}

//Matrix multiplication
Matrix multiply_matrix(Matrix A, Matrix B){
    Matrix C = {{{0.0f, 0.0f, 0.0f},
                 {0.0f, 0.0f, 0.0f},
                 {0.0f, 0.0f, 0.0f}}};
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            for(int k = 0; k < 3; k++){
                C.m[i][j] += A.m[i][j] * B.m[k][j];
            }
        }
    }
    return C;
}

Polygon transform_polygon(Matrix M, const Polygon *tre){
    Polygon out = create_polygon();

    for(int i = 0; i < tre->count; i++){
        float px = tre->vertices[i].x;
        float py = tre->vertices[i].y;
        float pw = tre->vertices[i].w;

        float newX = M.m[0][0] * px + M.m[0][1] * py + M.m[0][2] * pw;
        float newY = M.m[1][0] * px + M.m[1][1] * py + M.m[1][2] * pw;
        float newW = M.m[2][0] * px + M.m[2][1] * py + M.m[2][2] * pw;

        push_point(&out, newX, newY, newW);
    }
    return out;

}
