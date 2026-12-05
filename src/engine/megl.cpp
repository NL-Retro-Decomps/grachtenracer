#include "engine/megl.h"

// GLOBAL: GRACHTEN 0x005248f8
void(APIENTRY* g_glAlphaFunc)(GLenum, GLclampf);

// GLOBAL: GRACHTEN 0x00524904
void(APIENTRY* g_glBegin)(GLenum);

// GLOBAL: GRACHTEN 0x00524908
void(APIENTRY* g_glBindTexture)(GLenum, GLuint);

// GLOBAL: GRACHTEN 0x00524910
void(APIENTRY* g_glBlendFunc)(GLenum, GLenum);

// GLOBAL: GRACHTEN 0x0052491c
void(APIENTRY* g_glClear)(GLbitfield);

// GLOBAL: GRACHTEN 0x00524924
void(APIENTRY* g_glClearColor)(GLclampf, GLclampf, GLclampf, GLclampf);

// GLOBAL: GRACHTEN 0x00524928
void(APIENTRY* g_glClearDepth)(GLclampd);

// GLOBAL: GRACHTEN 0x00524960
void(APIENTRY* g_glColor3ub)(GLubyte, GLubyte, GLubyte);

// GLOBAL: GRACHTEN 0x005249c0
void(APIENTRY* g_glColorPointer)(GLint, GLenum, GLsizei, const GLvoid*);

// GLOBAL: GRACHTEN 0x005249e0
void(APIENTRY* g_glDeleteTextures)(GLsizei, const GLuint*);

// GLOBAL: GRACHTEN 0x005249e4
void(APIENTRY* g_glDepthFunc)(GLenum);

// GLOBAL: GRACHTEN 0x005249e8
void(APIENTRY* g_glDepthMask)(GLboolean);

// GLOBAL: GRACHTEN 0x005249f0
void(APIENTRY* g_glDisable)(GLenum);

// GLOBAL: GRACHTEN 0x00524a00
void(APIENTRY* g_glDrawElements)(GLenum, GLsizei, GLenum, const GLvoid*);

// GLOBAL: GRACHTEN 0x00524a14
void(APIENTRY* g_glEnable)(GLenum);

// GLOBAL: GRACHTEN 0x00524a18
void(APIENTRY* g_glEnableClientState)(GLenum);

// GLOBAL: GRACHTEN 0x00524a1c
void(APIENTRY* g_glEnd)();

// GLOBAL: GRACHTEN 0x00524a60
void(APIENTRY* g_glFogf)(GLenum, GLfloat);

// GLOBAL: GRACHTEN 0x00524a64
void(APIENTRY* g_glFogfv)(GLenum, const GLfloat*);

// GLOBAL: GRACHTEN 0x00524a68
void(APIENTRY* g_glFogi)(GLenum, GLint);

// GLOBAL: GRACHTEN 0x00524a70
void(APIENTRY* g_glFrontFace)(GLenum);

// GLOBAL: GRACHTEN 0x00524a74
void(APIENTRY* g_glFrustum)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble);

// GLOBAL: GRACHTEN 0x00524a7c
void(APIENTRY* g_glGenTextures)(GLsizei, GLuint*);

// GLOBAL: GRACHTEN 0x00524a94
void(APIENTRY* g_glGetIntegerv)(GLenum, GLint*);

// GLOBAL: GRACHTEN 0x00524ac8
const GLubyte*(APIENTRY* g_glGetString)(GLenum);

// GLOBAL: GRACHTEN 0x00524af4
void(APIENTRY* g_glHint)(GLenum, GLenum);

// GLOBAL: GRACHTEN 0x00524b68
void(APIENTRY* g_glLoadIdentity)();

// GLOBAL: GRACHTEN 0x00524b70
void(APIENTRY* g_glLoadMatrixf)(const GLfloat*);

// GLOBAL: GRACHTEN 0x00524bac
void(APIENTRY* g_glMatrixMode)(GLenum);

// GLOBAL: GRACHTEN 0x00524bb4
void(APIENTRY* g_glMultMatrixf)(const GLfloat*);

// GLOBAL: GRACHTEN 0x00524be8
void(APIENTRY* g_glOrtho)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble);

// GLOBAL: GRACHTEN 0x00524c00
void(APIENTRY* g_glPixelStorei)(GLenum, GLint);

// GLOBAL: GRACHTEN 0x00524ce0
void(APIENTRY* g_glScissor)(GLint, GLint, GLsizei, GLsizei);

// GLOBAL: GRACHTEN 0x00524d78
void(APIENTRY* g_glTexCoordPointer)(GLint, GLenum, GLsizei, const GLvoid*);

// GLOBAL: GRACHTEN 0x00524da8
void(APIENTRY* g_glTexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const GLvoid*);

// GLOBAL: GRACHTEN 0x00524dac
void(APIENTRY* g_glTexParameterf)(GLenum, GLenum, GLfloat);

// GLOBAL: GRACHTEN 0x00524dd4
void(APIENTRY* g_glVertex2f)(GLfloat, GLfloat);

// GLOBAL: GRACHTEN 0x00524e2c
void(APIENTRY* g_glVertexPointer)(GLint, GLenum, GLsizei, const GLvoid*);

// GLOBAL: GRACHTEN 0x00524e30
void(APIENTRY* g_glViewport)(GLint, GLint, GLsizei, GLsizei);

// GLOBAL: GRACHTEN 0x00524ed4
BOOL(WINAPI* g_SwapBuffers)(HDC);

// GLOBAL: GRACHTEN 0x00524ed8
HGLRC(WINAPI* g_wglCreateContext)(HDC);

// GLOBAL: GRACHTEN 0x00524edc
BOOL(WINAPI* g_wglDeleteContext)(HGLRC);

// GLOBAL: GRACHTEN 0x00524ee0
BOOL(WINAPI* g_wglMakeCurrent)(HDC, HGLRC);

// GLOBAL: GRACHTEN 0x00524eec
int(WINAPI* g_ChoosePixelFormat)(HDC, const PIXELFORMATDESCRIPTOR*);

// GLOBAL: GRACHTEN 0x00524ef4
BOOL(WINAPI* g_SetPixelFormat)(HDC, int, const PIXELFORMATDESCRIPTOR*);

// STUB: GRACHTEN 0x004b2830
bool MELoadOpenGL(const char* p_library)
{
    // TODO
    return false;
}

void MEGLRelease()
{
}
