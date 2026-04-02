#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>

int windowWidth = 800;
int windowHeight = 800;

void renderText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
}

void draw2DText() {
    // Сохраняем текущие настройки
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();

    // Устанавливаем 2D проекцию на всё окно
    glOrtho(0, windowWidth, 0, windowHeight, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Сохраняем текущий viewport
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);

    // Устанавливаем viewport на всё окно для текста
    glViewport(0, 0, windowWidth, windowHeight);

    // Отключаем тест глубины и освещение
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);

    // Включаем блендинг для прозрачности
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Выводим текст
    glColor3f(0, 0, 0);  // Черный цвет
    renderText(100, windowHeight - 250, "Points");
    renderText(100, windowHeight - 30, "Lines");
    renderText(330, windowHeight - 250, "Stripes");
    renderText(330, windowHeight - 30, "Figures");

    // Восстанавливаем настройки
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    // Восстанавливаем старый viewport
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
}

void resize(int width, int height)
{
    windowWidth = width;
    windowHeight = height;
    glViewport(0, 0, width, height);
    glutPostRedisplay();
}

void displayPoint(void)
{
    // Вычисляем размер каждого квадранта
    int halfW = windowWidth / 2;
    int halfH = windowHeight / 2;

    // Определяем минимальную сторону для сохранения квадратной формы
    int squareSize = (halfW < halfH) ? halfW : halfH;

    int viewX = 0;
    int viewY = 0;

    glViewport(viewX, viewY, squareSize, squareSize);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-6.0, 6.0, -6.0, 6.0, 2.0, 12.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0, 0, 5, 0, 0, 0, 0, 1, 0);

    glPointSize(10);

    glBegin(GL_POINTS);
        glColor3d(1, 0, 0);
        glVertex3d(3, 3, 0);

        glColor3d(0, 1, 0);
        glVertex3d(3, -4, 0);
    glEnd();

    glEnable(GL_POINT_SMOOTH);
    glBegin(GL_POINTS);
        glColor3d(1, 1, 0);
        glVertex3d(-3, 4, 0);

        glColor3d(0, 0, 1);
        glVertex3d(-5, -5, 0);
    glEnd();
    glDisable(GL_POINT_SMOOTH);
    draw2DText();
    glFlush();

}

void displayLines(void)
{
    int halfW = windowWidth / 2;
    int halfH = windowHeight / 2;
    int squareSize = (halfW < halfH) ? halfW : halfH;


    int viewX = 0;
    int viewY = 250;

    glViewport(viewX, viewY, squareSize, squareSize);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-6.0, 6.0, -6.0, 6.0, 2.0, 12.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0, 0, 5, 0, 0, 0, 0, 1, 0);

    glLineWidth(4);

    glBegin(GL_LINES);
        glColor3f(0, 1, 0);
        glVertex3f(-2, -2, 0);
        glVertex3f(5, 3, 0);

        glColor3f(1, 1, 0);
        glVertex3f(-5, -1, 0);
        glVertex3f(4, 5, 0);
    glEnd();

    glEnable(GL_LINE_STIPPLE);
    glLineStipple(1, 0x1C47);
    glBegin(GL_LINES);
        glColor3f(1, 0, 0);
        glVertex3f(-4, 4, 0);
        glVertex3f(5, -3, 0);
    glEnd();
    glDisable(GL_LINE_STIPPLE);

    glFlush();
}

void displayStripe(void)
{
    int halfW = windowWidth / 2;
    int halfH = windowHeight / 2;
    int squareSize = (halfW < halfH) ? halfW : halfH;

    // Левый нижний квадрант
    int viewX = 250;
    int viewY = 0;

    glViewport(viewX, viewY, squareSize, squareSize);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-6.0, 6.0, -6.0, 6.0, 2.0, 12.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0, 0, 5, 0, 0, 0, 0, 1, 0);

    glLineWidth(4);

    glBegin(GL_LINE_STRIP);
        glColor3f(1, 0, 0);
        glVertex3f(-2, 2, 0);
        glVertex3f(-2, 5, 0);
        glVertex3f(-6, 2, 0);
        glVertex3f(-4, 1, 0);
        glVertex3f(-4, 5, 0);
        glVertex3f(-8, 2, 0);
    glEnd();

    glBegin(GL_LINE_STRIP);
        glColor3f(0, 0, 1);
        glVertex3f(4, 5, 0);
        glVertex3f(2, 3, 0);
        glVertex3f(5, 2, 0);
        glVertex3f(4, 5, 0);
    glEnd();

    glBegin(GL_LINE_STRIP);
        glColor3f(1, 0.5, 0);
        glVertex3f(1, -1, 0);
        glVertex3f(-4, -3, 0);
        glVertex3f(0, -5, 0);
        glVertex3f(4, -4, 0);
        glVertex3f(1, -1, 0);
    glEnd();
    glFlush();
}

void displayFigure(void)
{
    int halfW = windowWidth / 2;
    int halfH = windowHeight / 2;
    int squareSize = (halfW < halfH) ? halfW : halfH;

    // Правый нижний квадрант

    int viewX = 250;
    int viewY = 250;

    glViewport(viewX, viewY, squareSize, squareSize);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-6.0, 6.0, -6.0, 6.0, 2.0, 12.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0, 0, 5, 0, 0, 0, 0, 1, 0);

    glBegin(GL_QUADS);
        glColor3f(0, 1, 0);
        glVertex3f(-5, 5, 0);
        glVertex3f(-3, 5, 0);
        glVertex3f(-3, 3, 0);
        glVertex3f(-5, 3, 0);
    glEnd();

    glBegin(GL_QUADS);
        glColor3f(0, 0, 1);
        glVertex3f(-5, 3, 0);
        glVertex3f(-3, 3, 0);
        glVertex3f(-3, 1, 0);
        glVertex3f(-5, 1, 0);
    glEnd();

    glBegin(GL_QUADS);
        glColor3f(0, 1, 1);
        glVertex3f(-5, 1, 0);
        glVertex3f(-3, 1, 0);
        glVertex3f(-3, -1, 0);
        glVertex3f(-5, -1, 0);
    glEnd();

    glBegin(GL_QUADS);
        glColor3f(1, 0, 0);
        glVertex3f(-5, -1, 0);
        glVertex3f(-3, -1, 0);
        glVertex3f(-3, -3, 0);
        glVertex3f(-5, -3, 0);
    glEnd();

    glBegin(GL_TRIANGLES);
        glColor3f(1, 0, 0);
        glVertex3f(0, 0, 0);
        glVertex3f(2, 4, 0);
        glVertex3f(3, 3, 0);
    glEnd();

    glBegin(GL_TRIANGLES);
        glColor3f(0, 1, 0);
        glVertex3f(0, 0, 0);
        glVertex3f(3, 3, 0);
        glVertex3f(4, 2, 0);
    glEnd();

    glBegin(GL_TRIANGLES);
        glColor3f(0, 0, 1);
        glVertex3f(0, 0, 0);
        glVertex3f(4, 2, 0);
        glVertex3f(4, 0, 0);
    glEnd();

    glBegin(GL_TRIANGLES);
        glColor3f(1, 0, 1);
        glVertex3f(0, 0, 0);
        glVertex3f(4, 0, 0);
        glVertex3f(3, -1, 0);
    glEnd();

    glBegin(GL_TRIANGLES);
        glColor3f(1, 1, 0);
        glVertex3f(0, 0, 0);
        glVertex3f(3, -1, 0);
        glVertex3f(2, -2, 0);
    glEnd();

    glBegin(GL_TRIANGLES);
        glColor3f(0, 1, 1);
        glVertex3f(0, 0, 0);
        glVertex3f(2, -2, 0);
        glVertex3f(1, -3, 0);
    glEnd();
    glFlush();
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    displayPoint();
    displayLines();
    displayStripe();
    displayFigure();
}

void init(void)
{
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_DEPTH_TEST);
    glClearColor(1.0, 1.0, 1.0, 1.0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowPosition(50, 50);


    glutInitWindowSize(500, 500);

    glutCreateWindow("Hello");
    glutReshapeFunc(resize);
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}