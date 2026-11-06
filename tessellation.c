//tessellation program
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "tessellation.h"
#include "vertex.h"

TriangleList create_triangle_list(void){
	TriangleList list;
	list.triangles = NULL;
	list.count = 0;
	return list;
}

void push_triangle(TriangleList *list, Point p0, Point p1, Point p2){
	list->count++;
	list->triangles = (Triangle*)realloc(list->triangles, list->count * sizeof(Triangle));

	Triangle t;
	t.v[0] = p0;
	t.v[1] = p1;
	t.v[2] = p2;

	list->triangles[list->count - 1] = t;
}

void free_triangle_list(TriangleList *list){
	if(list->triangles != NULL){
		free(list->triangles);
		list->triangles = NULL;
	}
}

//Cross product for CCW check
static float cross_product(Point pPrev, Point pCurr, Point pNext){
    //Vector 1, edge from prev-> curr
	float l1x = pCurr.x - pPrev.x;
	float l1y = pCurr.y - pPrev.y;

    //Vector 2, edge from curr->next
	float l2x = pNext.x - pCurr.x;
	float l2y = pNext.y - pCurr.y;

    //z
	return (l1x * l2y) - (l1y * l2x);
}

//is point P inside triangle ABC using barycentric area test
static int is_point_inside(Point P, Point A, Point B, Point C){
	float area_orig = fabsf(cross_product(A,B,C));
	float area1 = fabsf(cross_product(P, A, B));
	float area2 = fabsf(cross_product(P, B, C));
	float area3 = fabsf(cross_product(P, C, A));

	return fabsf(area_orig - (area1 + area2 + area3)) < 0.01f;
}

//Tesselation
TriangleList tessellate_polygon(const Polygon *poly){
	TriangleList triList = create_triangle_list();

	if(poly == NULL || poly->count <3){
		return triList;
	}

	//working on duplicate
	int vCount = poly->count;
	Point *workVerts = (Point*)malloc(vCount * sizeof(Point));
	for(int i = 0; i < vCount; i++){
		workVerts[i] = poly->vertices[i];
	}

	int curr = 0;
	int loop_check = 0;
	
	while(vCount >3 && loop_check < vCount * 2){
		int prev = (curr - 1 + vCount) % vCount;
		int next = (curr + 1) % vCount;

		Point pPrev = workVerts[prev];
		Point pCurr = workVerts[curr];
		Point pNext = workVerts[next];

		//1.) Check CCW winding
		float zCross = cross_product(pPrev, pCurr, pNext);

		if(zCross > 0.0f){
			//2.) Check to see if any other vertex is insiide our prev curr next triangle
			int isEar = 1;
			for(int i = 0; i < vCount; i++){
				if(i == prev || i == curr || i == next){
					continue;
				}
				if (is_point_inside(workVerts[i], pPrev, pCurr, pNext)){
					isEar = 0;
					break;
				}
			}
			if(isEar){
				//3.) Clip ear and save triangle
				push_triangle(&triList, pPrev, pCurr, pNext);

				//Remove pCurr form array
				for(int i = curr; i <vCount - 1; i++){
					workVerts[i] = workVerts[i + 1];
				}
				vCount--;
				curr = (prev + vCount) % vCount;
				loop_check = 0;
				continue;
			}
		}
		curr = (curr + 1) % vCount;
		loop_check++;
	}
	//4.) Final remaining triangle
	if(vCount == 3){
		push_triangle(&triList, workVerts[0], workVerts[1], workVerts[2]);
	}

	free(workVerts);
	return triList;
}

