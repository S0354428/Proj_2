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
            //Reflection
            is_reflected = 1;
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
    myTree = build_tree(500.0f, 250.0f);
}

void Display(void){

    //Clear screen with background color
    glClear(GL_COLOR_BUFFER_BIT);

    //Worldview window
    glViewport(0,0,ww,wh);

    //Setting white background for viewport
    glColor3f(1.0f, 1.0f, 1.0f);
    glRectf(vxmin,vymin, vxmax, vymax);

    //Setting up our viewport window
    glViewport(vxmin, vymin, vw, vh);

    //Working on a new tree to not mess up original
    Polygon tempTree = transform_tree(&myTree, pivotX, pivotY, scale, rotation_angle, is_reflected);

    //Draw tree according to keyboard press

    //If  mode_outline
    //Draw treee with black outline
    if(currentMode == MODE_OUTLINE){
        //black tree outline
        glColor3f(0.0f, 0.0f, 0.0f);
        glLineWidth(2.0f);

        glBegin(GL_LINE_LOOP);
        for(int i = 0; i < myTree.count; i++){
            //using homogenous w
            float drawX = myTree.vertices[i].x / myTree.vertices[i].w;
            float drawY = myTree.vertices[i].y / myTree.vertices[i].w;
            glVertex2f(drawX, drawY);
        }
        glEnd();
    }else {
        //Filled tesselated triangle
        TriangleList triangles = tessellate_polygon();

    }

    //Free previous 
    //Tree manipulatoin using trasnformations.c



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
    glutMainLoop();

    return 0;

}
