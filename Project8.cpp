// Project 8
// Nathan Kennedy, Asagai Barbee 
// 11/13/2025

#include <GL/glut.h>
#include <cmath>

float angle=0.0f, timeVal=0.0f;
float posX=0.0f, posY=0.0f, posZ=0.0f;   // sphere position

// Maze wall structure
struct Wall{ float x,y,z,sx,sy,sz; };
Wall mazeWalls[]={
    {0,0,-1,2,0.5f,0.5f}, {1,0,0,0.5f,0.5f,2}, {-1,0,0,0.5f,0.5f,2},
    {0,0,1,2,0.5f,0.5f}, {0,1,0,2,0.5f,0.5f}
};
int numWalls=5;

// Draw pulsating sphere
void drawSphere(){
    int lats=50,longs=50; float baseR=0.2f;
    for(int i=0;i<=lats;i++){
        float lat0=M_PI*(-0.5+(float)(i-1)/lats),z0=sin(lat0),zr0=cos(lat0);
        float lat1=M_PI*(-0.5+(float)i/lats),z1=sin(lat1),zr1=cos(lat1);
        glBegin(GL_QUAD_STRIP);
        for(int j=0;j<=longs;j++){
            float lng=2*M_PI*(float)(j-1)/longs;
            float x=cos(lng),y=sin(lng);
            for(int k=0;k<2;k++){
                float z=(k==0)?z0:z1,zr=(k==0)?zr0:zr1;
                float nx=x*zr,ny=y*zr,nz=z;
                float wave=0.05f*sinf(6*nx+4*ny+timeVal*3.0f);
                float r=baseR+wave;
                glColor3f(0.5f+0.5f*sinf(nx*4+timeVal),
                          0.5f+0.5f*cosf(ny*4-timeVal),
                          0.5f+0.5f*sinf(nz*4+timeVal));
                glVertex3f(r*nx,r*ny,r*nz);
            }
        }
        glEnd();
    }
}

// Draw a single wall cube
void drawWall(float x,float y,float z,float sx,float sy,float sz){
    glPushMatrix(); glTranslatef(x,y,z); glScalef(sx,sy,sz);
    glColor3f(0.3f,0.3f,0.8f); glutSolidCube(1.0f); glPopMatrix();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    for(int i=0;i<numWalls;i++)
        drawWall(mazeWalls[i].x,mazeWalls[i].y,mazeWalls[i].z,
                 mazeWalls[i].sx,mazeWalls[i].sy,mazeWalls[i].sz);
    glPushMatrix(); glTranslatef(posX,posY,posZ);
    glRotatef(angle,1,1,0); drawSphere(); glPopMatrix();
    glutSwapBuffers();
}

void idle(){ angle+=0.2f; timeVal+=0.02f; glutPostRedisplay(); }

// Keyboard controls
void specialKeys(int key,int x,int y){
    float step=0.1f;
    switch(key){
        case GLUT_KEY_UP: posY+=step; break;
        case GLUT_KEY_DOWN: posY-=step; break;
        case GLUT_KEY_LEFT: posX-=step; break;
        case GLUT_KEY_RIGHT: posX+=step; break;
        case GLUT_KEY_PAGE_UP: posZ-=step; break;
        case GLUT_KEY_PAGE_DOWN: posZ+=step; break;
    }
    glutPostRedisplay();
}

// OpenGL init
void init(){
    glEnable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION); gluPerspective(60,1,1,10);
    glMatrixMode(GL_MODELVIEW); gluLookAt(0,3,5,0,0,0,0,1,0);
}

int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB|GLUT_DEPTH);
    glutInitWindowSize(600,600); glutCreateWindow("3D Maze with Pulsating Sphere");
    init(); glutDisplayFunc(display); glutIdleFunc(idle); glutSpecialFunc(specialKeys);
    glutMainLoop(); return 0;
}
