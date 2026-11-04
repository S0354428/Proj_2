#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "clipping.h"
#include "vertex.h"

//Build Helpers, using parametric line segment logic
//intersection with vertical edge x = edgex
Point intersect_x(Point p1, Point p2, float edgeX){
	Point result;
    result.x = edgeX;
	float dx = p2.x - p1.x;
	//prevent division by zero
	if(fabsf(dx) > 1e-6f){
		result.y = p1.y + (edgeX - p1.x) * (p2.y - p1.y) / dx;
	}else {
        result.y = p1.y;
    }
	result.w = 1.0f;
	return result;
}

//intersect with horizontal edge y = edgeY
Point intersect_y(Point p1, Point p2, float edgeY){
	Point result;
	float dy = p2.y - p1.y;
	//Protect against div by 0
	if(fabsf(dy) > 1e-6f){
        result.x = p1.x + (edgeY - p1.y) *  (p2.x - p1.x) / dy;
	}else{
        result.x = p1.x;
    }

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

    //starting at last vertex
    Point s = in->vertices[in->count - 1];

	for(int i = 0; i < in->count; i++){
		Point p = in->vertices[i];

		//Determine if a point is inside the left boundar
		int pIn = (p.x >= xmin);
		int sIn = (s.x >= xmin);

        if(pIn){
            if(sIn){
                //case 1: both inside -> output p
                push_point(&out, p.x, p.y, p.w);
            }else {
                //Case 4: s outside, p inside, output intersection, then p
                Point i = intersect_x(s, p, xmin);
                push_point(&out, i.x, i.y, i.w);
                push_point(&out, p.x, p.y, p.w);
            }
        }else if (sIn){
            //Case 2: s inside, p outside, output interesection
            Point i = intersect_x(s, p, xmin);
            push_point(&out, i.x, i.y, i.w);
        }
        //Both outside, no output

        s = p;

	}
	return out;
}

//2.) Clip the right: x <= xmax
Polygon clip_right(const Polygon *in, float xmax){
	Polygon out = create_polygon();
	//empty
	if(in == NULL || in->count == 0){
		return out;
	}

    //starting at last vertex
    Point s = in->vertices[in->count - 1];

	for(int i = 0; i < in->count; i++){
		Point p = in->vertices[i];

		//Determine if a point is inside the right boundar
		int pIn = (p.x <= xmax);
		int sIn = (s.x <= xmax);

        if(pIn){
            if(sIn){
                //case 1: both inside -> output p
                push_point(&out, p.x, p.y, p.w);
            }else {
                //Case 4: s outside, p inside, output intersection, then p
                Point i = intersect_x(s, p, xmax);
                push_point(&out, i.x, i.y, i.w);
                push_point(&out, p.x, p.y, p.w);
            }
        }else if (sIn){
            //Case 2: s inside, p outside, output interesection
            Point i = intersect_x(s, p, xmax);
            push_point(&out, i.x, i.y, i.w);
        }
        //Both outside, no output

        s = p;

	}
	return out;
}

//3.) Clip the bottom: y >= ymin
Polygon clip_bottom(const Polygon *in, float ymin){
	Polygon out = create_polygon();
	//empty
	if(in == NULL || in->count == 0){
		return out;
	}

    //starting at last vertex
    Point s = in->vertices[in->count - 1];

	for(int i = 0; i < in->count; i++){
		Point p = in->vertices[i];

		//Determine if a point is inside the left boundar
		int pIn = (p.y >= ymin);
		int sIn = (s.y >= ymin);

        if(pIn){
            if(sIn){
                //case 1: both inside -> output p
                push_point(&out, p.x, p.y, p.w);
            }else {
                //Case 4: s outside, p inside, output intersection, then p
                Point i = intersect_y(s, p, ymin);
                push_point(&out, i.x, i.y, i.w);
                push_point(&out, p.x, p.y, p.w);
            }
        }else if (sIn){
            //Case 2: s inside, p outside, output interesection
            Point i = intersect_y(s, p, ymin);
            push_point(&out, i.x, i.y, i.w);
        }
        //Both outside, no output

        s = p;

	}
	return out;
}

//4.) Clip the top: y <= ymax
Polygon clip_top(const Polygon *in, float ymax){
	Polygon out = create_polygon();
	//empty
	if(in == NULL || in->count == 0){
		return out;
	}

    //starting at last vertex
    Point s = in->vertices[in->count - 1];

	for(int i = 0; i < in->count; i++){
		Point p = in->vertices[i];

		//Determine if a point is inside the left boundar
		int pIn = (p.y <= ymax);
		int sIn = (s.y <= ymax);

        if(pIn){
            if(sIn){
                //case 1: both inside -> output p
                push_point(&out, p.x, p.y, p.w);
            }else {
                //Case 4: s outside, p inside, output intersection, then p
                Point i = intersect_y(s, p, ymax);
                push_point(&out, i.x, i.y, i.w);
                push_point(&out, p.x, p.y, p.w);
            }
        }else if (sIn){
            //Case 2: s inside, p outside, output interesection
            Point i = intersect_y(s, p, ymax);
            push_point(&out, i.x, i.y, i.w);
        }
        //Both outside, no output

        s = p;

	}
	return out;
}

//Putting it all together
Polygon clip_polygon(const Polygon *poly, float xmin, float xmax, float ymin, float ymax){
    //1.) clip aginast the left edge
    Polygon left = clip_left(poly, xmin);

    //2.) Clip left clipped polygon against right edge, then free
    Polygon right = clip_right(&left, xmax);
    free_polygon(&left);

    //3.) Clip left-right clipped polygon against the bottom edge, then free
    Polygon bottom = clip_bottom(&right, ymin);
    free_polygon(&right);

    //4.) Clip left-right-bottom clipped polygon against top edge, then free
    Polygon top = clip_top(&bottom, ymax);
    free_polygon(&bottom);

    //Return the final fully four sided clipped polygon. 
    return top;
}
