/* Luis Santana, CSC315
 * Dr. Pounds, PhD
 * Programming Assignemtn 2 - 2D Transformations and Animation
 * Due November 3, 2026
 */

#include <stdio.h>
#include <stdlib.h>
#include <GL/glut.h>
#include "vertex.h"
#include "transformations.h"
#include "tessellation.h"
#include "clipping.h"

//Global variables
//Graphics window width and height
int ww = 1000;
int wh = 1000;

//Viewport Window positioning, width and height
int vxmin = 100;
int vymin = 100;
int vxmax = 900;
int vymax = 900;
int vw = 800;
int vh = 800;

//Global Variables for Transformation
float rotation_angle = 0.0f;
float rotation_speed = 0.0f;
float scale = 1.0f;
int is_animating = 0;
int is_reflected = 0;

//Initializing dynamic tree polygon
Polygon myTree;

//Global variables for setting drawing mode
typedef enum{
    //Original tree
    MODE_OUTLINE,
    //Filled Tree
    MODE_FILLED,
    //Tessellation outline tree
    MODE_TESSELLATED
} DrawMode;

DrawMode currentMode = MODE_OUTLINE;

//Keyboard function
void keyboard(unsigned char key, int x, int y){
    switch(key) {
        case 'F':
        case 'f':
            //Fill
            currentMode = MODE_FILLED;
        break;
        case 'L':
        case 'l':
            //unfilled state
            currentMode = MODE_OUTLINE;
        break;
        case 'T':
        case 't':
            //Tesselated
            currentMode = MODE_TESSELLATED;
        break;
        case 'R':
        case 'r':
            //Reflection, allows for multiple flips
            is_reflected = !is_reflected;
        break;
        case 'S':
        case 's':
            //Stop the animation
            is_animating = 0; 
        break;
        case 'I':
        case 'i':
            //Return the tree to initial position
            is_animating = 0;
            rotation_angle = 0.0f;
            rotation_speed = 0.0f;
            scale = 1.0f;
            is_reflected = 0;
        break;
        case 'Q':
        case 'q':
            //exit the program
            exit(0);
        break;
        default:
            printf("Invalid Input");

    }
    glutPostRedisplay(); 
}

//Mouse funciton
void mouse(int button, int state, int x, int y){
    if(state != GLUT_DOWN){
        return;
    }
    //convert Y's
    int glY = wh -y;

    //Check to see if click is within viewport window
    if(x >= vxmin && x <= vxmax && glY >= vymin && glY <= vymax){
        //begin animation
        is_animating = 1;

        if(button == GLUT_LEFT_BUTTON){
            //Increment rotation by 1
            if(rotation_speed < 10.0f){
                rotation_speed += 1.0f;
            }
        }else if (button == GLUT_RIGHT_BUTTON){
                //Decrement rotation speed by 1
                if(rotation_speed > -10.0f){
                    rotation_speed -= 1.0f;
                }
            
        }
    }else {
            //click is outside the viewport - we scale
            if(button == GLUT_LEFT_BUTTON){
                scale *= 1.05f;
            }else if (button == GLUT_RIGHT_BUTTON){
                scale *= 0.95f;
            }
        }

    glutPostRedisplay();
}

//Idle func
void Idle(void){
    if(is_animating){
        rotation_angle += rotation_speed;

        //angle between 0-360
        if(rotation_angle >= 360.0f){
            rotation_angle -= 360.0f;
        }
        if(rotation_angle < 0.0f){
            rotation_angle += 360.0f;
        }

        glutPostRedisplay();
    }
}

void MyInit(void){

    //Black Graphics Window color, RGBalpha
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  
    //Setting drawing color to black
    glColor3f(1.0f, 1.0f, 1.0f);

    //Setting up coordinate plane
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, (GLdouble)ww, 0.0, (GLdouble)wh);

    //Build Tree
    myTree = build_tree(450.0f, 250.0f);
}

//Bitmapping function
void drawString(GLuint x, GLuint y, void *font, const char* string){
    const char *c;
    glRasterPos2i(x, y);
    for(c=string; *c!='\0';c++)
        glutBitmapCharacter(font, *c);
}

void Display(void){

    //Clear screen with background color
    glClear(GL_COLOR_BUFFER_BIT);

    //Worldview window
    glViewport(0,0,ww,wh);
    
    //Variables for bitmapping
    char charString[40];
    sprintf(charString, "Rotation Angle: %6.2f", rotation_angle);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawString(15, 10, GLUT_BITMAP_HELVETICA_12, charString);

    //Setting white background for viewport
    glColor3f(1.0f, 1.0f, 1.0f);
    glRectf(vxmin,vymin, vxmax, vymax);

    //Center pivot point for rotation(500,500)
    float pivotX = 500.0f;
    float pivotY = 500.0f;
    //Setting point as per your example
    glBegin(GL_POINTS);
        glVertex2f(pivotX, pivotY);
    glEnd();

    //1.)Transform before you clip
    //Working on a new tree to not mess up original
    Polygon tempTree = transform_tree(&myTree, pivotX, pivotY, scale, rotation_angle, is_reflected);

    //2.) Clip before we tessellate
    Polygon clippedTree = clip_polygon(&tempTree, vxmin, vxmax, vymin, vymax);


    //3.) Tessellate then render, accodring to key presses
    if(clippedTree.vertices != NULL && clippedTree.count >= 3){

        //Normal tree outline mode
        if(currentMode == MODE_OUTLINE){
            glColor3f(0.0f, 0.0f, 0.0f);
            glLineWidth(2.0f);
            glBegin(GL_LINE_LOOP);
            for(int i = 0; i < clippedTree.count; i++){
                glVertex2f(clippedTree.vertices[i].x, clippedTree.vertices[i].y);
            }
            glEnd();
        //Ear clipped tessellation
        }else{
            //Tessellating our transformed -> clipped tree polygon
            TriangleList tris = tessellate_polygon(&clippedTree);

            //Filled tessellated tree
            if(currentMode == MODE_FILLED){
                glColor3f(1.0f, 0.0f, 0.0f);
                glBegin(GL_TRIANGLES);
                for(int i =0; i < tris.count; i++){
                    glVertex2f(tris.triangles[i].v[0].x, tris.triangles[i].v[0].y);                    
                    glVertex2f(tris.triangles[i].v[1].x, tris.triangles[i].v[1].y);
                    glVertex2f(tris.triangles[i].v[2].x, tris.triangles[i].v[2].y);
                }
                glEnd();

            }

            //Outlined triangles, no fill
            if(currentMode == MODE_TESSELLATED){
                for(int i = 0; i<tris.count; i++){
                    glBegin(GL_LINE_LOOP);
                    glColor3f(1.0f, 0.0f, 0.0f);
                    glVertex2f(tris.triangles[i].v[0].x, tris.triangles[i].v[0].y);
                    glVertex2f(tris.triangles[i].v[1].x, tris.triangles[i].v[1].y);
                    glVertex2f(tris.triangles[i].v[2].x, tris.triangles[i].v[2].y);
                    glEnd();
                }
            }
            //freeing triangles
            free_triangle_list(&tris);
        }
    }

    //freeing temp and clipped trees
    free_polygon(&tempTree);
    free_polygon(&clippedTree);

    //Using double buffers as requested
    glutSwapBuffers();

}

int main(int argc, char** argv){

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(ww,wh);
    glutInitWindowPosition(100,100);
    glutCreateWindow("2D Transformations and Animation");
    
    MyInit();

    glutDisplayFunc(Display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutIdleFunc(Idle);

    //Commands list
    printf("Commands for 2D Transformation and Clipping Program\n");
    printf("F / f = Filled Tree\n");
    printf("T / t = Unfilled Tessellated Tree\n");
    printf("L / l = Unfilled Tree\n");
    printf("R / r = Reflect Image About Vertical Axis\n");
    printf("S / s = Stop Animation\n");
    printf("I / i = Stop any animation and return tree to initial position\n");
    printf("Q / q = Exit Program\n");
    printf("Left mouse click within viewport = Increment CCW rotation\n");
    printf("Right mouse click within viewport = Decrement CCW rotation\n");
    printf("Left mouse click outside viewport = Increase Scale by 10\%\n");
    printf("Right mouse click outside viewport = Decrease Scale by 10\%\n");
    fflush(stdout);


    glutMainLoop();

    return 0;

}
