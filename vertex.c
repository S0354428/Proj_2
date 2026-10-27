//Building our tree
#include "vertex.h"

//Creating empty polygon
Polygon create_polygon(void){
    Polygon p;
    p.vertices = NULL;
    p.count = 0;
    return p;
}

//Expand polygon dynamically
void push_point(Polygon *p, float x, float y, float w){
    p->count++;
    p->vertices = (Point*) realloc(p->vertices, p->count * sizeof(Point));
    p->vertices[p->count - 1] = (Point){x, y, w};
}

//Free memory when done
void free_polygon(Polygon *p){
    if(p->vertices != NULL){
        free(p->vertices);
        p->vertices = NULL;
    }
}

//Building polygon
Polygon build_tree(float centerX, float startY){
    //initialize empty tree polygon
    Polygon tree = create_polygon();

    //Bottom left of trunk
    push_point(&tree, centerX - 150.0f, startY - 30.0f, 1.0f);

    //Bottom right of trunk
    push_point(&tree, centerX + 80.0f, startY - 20.0f, 1.0f);

    //Bottom Concave Notch
    push_point(&tree, centerX + 110.0f, startY - 10.0f, 1.0f);

    //Canopy Arc (Midpoint Circle algorithim from Class)
    float cx = centerX + 150.0f;
    float cy = startY + 150.0f;
    int radius = 120;

    int x = 0;
    int y = radius;
    //Decision variable
    float d = 5.0f / 4.0f - radius;

    //Temporary arrays to store 2nd octant x,y
    Point octant[2000];
    int count =0;

    //Midpoint circle loop
    while(y >= x){
        octant[count] = (Point){(float)x, (float)y, 1.0f};
        count++;

        if(d <= 0){
            d += x * 2.0f + 3.0f;
            x++;
        }else{
            d += (x - y) * 2.0f + 5.0f;
            x++;
            y--;
        }

    }

    //Apply circle ocatant symmetry
    //Octant 1: (cy + x, cx + y) 
    for (int i = 0; i < count; i++) { 
        push_point(&tree, cx + octant[i].y, cy + octant[i].x, 1.0f); 
    } 
    // Octant 2: (cy + y, cx + x) 
    for (int i = count - 1; i >= 0; i--) { 
        push_point(&tree, cx + octant[i].x, cy + octant[i].y, 1.0f); 
    } 
    // Octant 3: (-x, y) 
    for (int i = 0; i < count; i++) { 
        push_point(&tree, cx - octant[i].x, cy + octant[i].y, 1.0f); 
    } 
    // Octant 4: (-y, x) 
    for (int i = count - 1; i >= 0; i--) { 
        push_point(&tree, cx - octant[i].y, cy + octant[i].x, 1.0f); 
    } 

    // 5. Top-Left Notch
    push_point(&tree, centerX + 110.0f, startY + 10.0f, 1.0f);
    push_point(&tree, centerX + 80.0f, startY + 20.0f, 1.0f);
    push_point(&tree, centerX - 150.0f, startY + 30.0f, 1.0f);

    return tree;
}
