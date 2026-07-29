#include <GL/glut.h>
#include <stdio.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <iostream>

static int WINDOW_WIDTH, WINDOW_HEIGHT;

using namespace std;

#define FROM_RIGHT      1
#define FROM_LEFT       2
#define FROM_TOP        3
#define FROM_BOTTOM     4
int playerResult = 0;

static float Xspeed = 4, Yspeed = 4;
static float delta = 4;

int Result = 0;

static int mousex = 0;

char text[100];

struct SQUARE {
    float left, top, right, bottom;
};

SQUARE ball{100, 100, 120, 120};
SQUARE wall;
// left, top, right, bottom -- all four given now
SQUARE player_1{0, 480, 100, 500};

void drawrect(SQUARE rect) {
    glColor3f(0.0f, 0.5f, 0.8f); // Blue color
    // glRectf expects (x1, y1, x2, y2) = (left, top, right, bottom)
    glRectf(rect.left, rect.top, rect.right, rect.bottom);
}

void Timer(int v) {
    ball.left += Xspeed;
    ball.right += Xspeed;
    ball.top += Yspeed;
    ball.bottom += Yspeed;
    glutPostRedisplay();
    glutTimerFunc(16, Timer, 1); // ~60 updates/sec instead of 1/ms
}

void writetext(char* string, int x, int y) {
    char* c;
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(0.1, -0.1, 1);
    for (c = string; *c != '\0'; c++) {
        glutStrokeCharacter(GLUT_STROKE_ROMAN, *c);
    }
    glPopMatrix();
}

void resetBall() {
    ball.left = 100;
    ball.top = 100;
    ball.right = 120;
    ball.bottom = 120;
    Xspeed = 4;
    Yspeed = 4;
}

void stop() {
    cout << "GAME OVER" << endl;
    // Instead of killing the program immediately, just reset the round.
    // Change this back to exit(1) once you've confirmed gameplay works.
    resetBall();
}

int Test_Ball_Wall(SQUARE ball, SQUARE wall) {
    if (ball.right >= wall.right)
        return FROM_RIGHT;
    if (ball.left <= wall.left)
        return FROM_LEFT;
    if (ball.top <= wall.top)
        return FROM_TOP;
    if (ball.bottom >= wall.bottom) {
        stop();
        return FROM_BOTTOM;
    }
    return 0;
}

void Setting(void) {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
}

bool Test_Ball_PLayer(SQUARE ball, SQUARE player) {
    if (ball.bottom >= player.top && ball.right >= player.left && ball.left <= player.right) {
        playerResult++;
        return true;
    }
    return false;
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 27:
            exit(0);
            break;
    }
}

void mousemotion(int x, int y) {
    mousex = x;
}

void reshape(int w, int h) {
    WINDOW_WIDTH = w;
    WINDOW_HEIGHT = h;

    glViewport(0, 0, (GLsizei)w, (GLsizei)h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, w, h, 0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void Render() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    sprintf(text, "PC : %d ", Result);
    writetext(text, 10, 80);
    sprintf(text, "Player : %d ", playerResult);
    writetext(text, 10, 120);

    wall.left = wall.top = 0;
    wall.right = WINDOW_WIDTH;
    wall.bottom = WINDOW_HEIGHT;

    drawrect(ball);

    int hit = Test_Ball_Wall(ball, wall);
    if (hit == FROM_RIGHT)
        Xspeed = -delta;
    if (hit == FROM_LEFT)
        Xspeed = delta;
    if (hit == FROM_TOP)
        Yspeed = delta;
    if (hit == FROM_BOTTOM)
        Result += 1; // stop() already reset the ball

    player_1.left = mousex - 20;
    player_1.right = mousex + 40;
    drawrect(player_1);

    if (Test_Ball_PLayer(ball, player_1) == true)
        Yspeed = -delta;

    glutSwapBuffers();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(795, 500);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("GAME");
    Setting();
    glutDisplayFunc(Render);
    glutIdleFunc(glutPostRedisplay);
    glutTimerFunc(16, Timer, 1);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutPassiveMotionFunc(mousemotion);
    glutMainLoop();
    return 0;
}
