/* Luis Santana, CSC315
 * Dr. Pounds, PhD
 * Programming Assignemtn 2 - 2D Transformations and Animation
 * Due November 3, 2026
 */

#include <stdio.h>
#include <GL/glut.h>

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

void MyInit(void){

    //Black Graphics Window color, RGBalpha
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  
    //Setting drawing color to black
    glColor3f(1.0f, 1.0f, 1.0f);

    //Setting up coordinate plane
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, (GLdouble)ww, 0.0, (GLdouble)wh);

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
