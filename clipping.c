#include <stdio.h>
#include <stdlib.h>
#include "clipping.h"

//Build Helpers 
//intersection with vertical edge x = edgex
Point intersect_x(Point p1, Point p2, float edgeX){
	Point result;
	float dx = p2.x - p1.x;
	//prevent division by zero
	if(dx == 0){
		dx = 0.00001f;
	}

	float t = (edgeX - p1.x) / dx;
	result.x = edgeX;
	result.y = p1.y + t * (p2.y - p1.y);
	result.w = 1.0f;
	return result;
}

//intersect with horizontal edge y = edgeY
Point intersect_y(Point p1, Point p2, float edgeY){
	Point result;
	float dy = p2.y - p2.y;
	//Protect against div by 0
	if(dy == 0){
		dy = 0.00001f;
	}

	float t = (p2.y - p1.y) / dy;
	result.x = p1.x + t * (p2.x - p1.x);
	result.y = edgeY;
	result.w = 1.0f;

	return result;
}

//Copy pasting four times for the four edges, changing condition
//1.) Clip the left: x >= xmin
Polygon clip_left(const Polygon *in, float xmin){
	Polygon out = create_polygon();
	//empty
	if(in == NULL || in->count == 0){
		return out;
	}

	for(int i = 0; i < in->count; i++){
		Point pCurr = in->vertices[i];
		//protect agains -1
		Point pPrev = in->vertices[(i - 1 + in->count) % in->count];

		//Determine if a point is inside the left boundar
		int currIn = (pCurr.x >= xmin);
		int prevIn = (pPrev.x >= xmin);

		//Both prev and curr are in
		if(currIn && prevIn){
			push_point(&out, pCurr.x, pCurr.y, pCurr.w);
		//Move from inside to outside boundary, In->out
		}else if(prevIn && !currIn){
			Point I = intersect_x(pPrev, pCurr, xmin);
			push_point(&out, I.x, I.y, I.w);
		//Move from outside to inside boundary, out->in
		}else if(!prevIn && currIn){
			Point I = intersect_x(pPrev, pCurr, xmin);
			push_point(&out, I.x, I.y, I.w);
			push_point(&out, pCurr.x, pCurr.y, pCurr.w);
		//Already outside the boundary, do nothing
		}

	}
	return out;
}

//2.) Clip right, x <= xmax
Polygon clip_right(const Polygon *in, float xmax){
	Polygon out = create_polygon();
	//empty
	if(in == NULL || in->count == 0){
		return out;
	}

	for(int i = 0; i < in->count; i++){
		Point pCurr = in->vertices[i];
		//protect agains -1
		Point pPrev = in->vertices[(i - 1 + in->count) % in->count];

		//Determine if a point is inside the left boundar
		int currIn = (pCurr.x <= xmin);
		int prevIn = (pPrev.x <= xmin);

		//Both prev and curr are in
		if(currIn && prevIn){
			push_point(&out, pCurr.x, pCurr.y, pCurr.w);
		//Move from inside to outside boundary, In->out
		}else if(prevIn && !currIn){
			Point I = intersect_x(pPrev, pCurr, xmin);
			push_point(&out, I.x, I.y, I.w);
		//Move from outside to inside boundary, out->in
		}else if(!prevIn && currIn){
			Point I = intersect_x(pPrev, pCurr, xmin);
			push_point(&out, I.x, I.y, I.w);
			push_point(&out, pCurr.x, pCurr.y, pCurr.w);
		//Already outside the boundary, do nothing
		}

	}
	return out;
}

//3.) Clip Bottom, y >= ymin
Polygon clip_bottom(const Polygon *in, float ymin){
	Polygon out = create_polygon();
	//empty
	if(in == NULL || in->count == 0){
		return out;
	}

	for(int i = 0; i < in->count; i++){
		Point pCurr = in->vertices[i];
		//protect agains -1
		Point pPrev = in->vertices[(i - 1 + in->count) % in->count];

		//Determine if a point is inside the left boundar
		int currIn = (pCurr.y >= ymin);
		int prevIn = (pPrev.y >= ymin);

		//Both prev and curr are in
		if(currIn && prevIn){
			push_point(&out, pCurr.x, pCurr.y, pCurr.w);
		//Move from inside to outside boundary, In->out
		}else if(prevIn && !currIn){
			Point I = intersect_y(pPrev, pCurr, xmin);
			push_point(&out, I.x, I.y, I.w);
		//Move from outside to inside boundary, out->in
		}else if(!prevIn && currIn){
			Point I = intersect_y(pPrev, pCurr, xmin);
			push_point(&out, I.x, I.y, I.w);
			push_point(&out, pCurr.x, pCurr.y, pCurr.w);
		//Already outside the boundary, do nothing
		}

	}
	return out;
}

//4.) Clip top, y <= ymax
Polygon clip_top(const Polygon *in, float ymax){
	Polygon out = create_polygon();
	//empty
	if(in == NULL || in->count == 0){
		return out;
	}

	for(int i = 0; i < in->count; i++){
		Point pCurr = in->vertices[i];
		//protect agains -1
		Point pPrev = in->vertices[(i - 1 + in->count) % in->count];

		//Determine if a point is inside the left boundar
		int currIn = (pCurr.y <= ymax);
		int prevIn = (pPrev.y <= ymax);

		//Both prev and curr are in
		if(currIn && prevIn){
			push_point(&out, pCurr.x, pCurr.y, pCurr.w);
		//Move from inside to outside boundary, In->out
		}else if(prevIn && !currIn){
			Point I = intersect_y(pPrev, pCurr, xmin);
			push_point(&out, I.x, I.y, I.w);
		//Move from outside to inside boundary, out->in
		}else if(!prevIn && currIn){
			Point I = intersect_y(pPrev, pCurr, xmin);
			push_point(&out, I.x, I.y, I.w);
			push_point(&out, pCurr.x, pCurr.y, pCurr.w);
		//Already outside the boundary, do nothing
		}

	}
	return out;
}

