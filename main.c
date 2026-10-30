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
int FILL = 0;
int TES = 0;
int RES = 0; 
float rotation = 0.0f;
float scale = 1.0f;

//Initializing dynamic tree polygon
Polygon myTree;

//Keyboard function
void keyboard(unsigned char key, int x, int y){
    switch(key) {
        case 's';

    }
}

//Mouse funciton
void mouse(int button, int state, int x, int y){
    if(button == GLUT_DOWN && state == GLUT_DOWN)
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

    //Draw treee with black outline
    if(myTree.vertices != NULL & myTree.count > 0){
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
    }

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
