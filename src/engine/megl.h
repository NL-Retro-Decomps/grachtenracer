/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#ifndef MEGL_H
#define MEGL_H

#include <afx.h>
#include <gl/gl.h>

// MELoadOpenGL looks up the entry points in meglfunctions.h. These are the
// pointers used by the rest of the engine. The g_ names are guessed.

extern void(APIENTRY* g_glAlphaFunc)(GLenum, GLclampf);
extern void(APIENTRY* g_glBegin)(GLenum);
extern void(APIENTRY* g_glBindTexture)(GLenum, GLuint);
extern void(APIENTRY* g_glBlendFunc)(GLenum, GLenum);
extern void(APIENTRY* g_glClear)(GLbitfield);
extern void(APIENTRY* g_glClearColor)(GLclampf, GLclampf, GLclampf, GLclampf);
extern void(APIENTRY* g_glClearDepth)(GLclampd);
extern void(APIENTRY* g_glColor3ub)(GLubyte, GLubyte, GLubyte);
extern void(APIENTRY* g_glColorPointer)(GLint, GLenum, GLsizei, const GLvoid*);
extern void(APIENTRY* g_glDeleteTextures)(GLsizei, const GLuint*);
extern void(APIENTRY* g_glDepthFunc)(GLenum);
extern void(APIENTRY* g_glDepthMask)(GLboolean);
extern void(APIENTRY* g_glDisable)(GLenum);
extern void(APIENTRY* g_glDrawElements)(GLenum, GLsizei, GLenum, const GLvoid*);
extern void(APIENTRY* g_glEnable)(GLenum);
extern void(APIENTRY* g_glEnd)();
extern void(APIENTRY* g_glFrontFace)(GLenum);
extern void(APIENTRY* g_glLoadMatrixf)(const GLfloat*);
extern void(APIENTRY* g_glFogf)(GLenum, GLfloat);
extern void(APIENTRY* g_glFogfv)(GLenum, const GLfloat*);
extern void(APIENTRY* g_glFogi)(GLenum, GLint);
extern void(APIENTRY* g_glFrustum)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble);
extern void(APIENTRY* g_glLoadIdentity)();
extern void(APIENTRY* g_glMatrixMode)(GLenum);
extern void(APIENTRY* g_glMultMatrixf)(const GLfloat*);
extern void(APIENTRY* g_glOrtho)(GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble);
extern void(APIENTRY* g_glScissor)(GLint, GLint, GLsizei, GLsizei);
extern void(APIENTRY* g_glTexCoordPointer)(GLint, GLenum, GLsizei, const GLvoid*);
extern void(APIENTRY* g_glVertex2f)(GLfloat, GLfloat);
extern void(APIENTRY* g_glVertexPointer)(GLint, GLenum, GLsizei, const GLvoid*);
extern void(APIENTRY* g_glGenTextures)(GLsizei, GLuint*);
extern void(APIENTRY* g_glPixelStorei)(GLenum, GLint);
extern void(APIENTRY* g_glTexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const GLvoid*);
extern void(APIENTRY* g_glTexParameterf)(GLenum, GLenum, GLfloat);
extern void(APIENTRY* g_glViewport)(GLint, GLint, GLsizei, GLsizei);

// gdi32's SwapBuffers, looked up the same way.
extern BOOL(WINAPI* g_SwapBuffers)(HDC);

extern const GLubyte*(APIENTRY* g_glGetString)(GLenum);
extern void(APIENTRY* g_glHint)(GLenum, GLenum);
extern void(APIENTRY* g_glEnableClientState)(GLenum);
extern void(APIENTRY* g_glGetIntegerv)(GLenum, GLint*);

// opengl32's wgl functions and gdi32's pixel format functions, looked up the
// same way.
extern HGLRC(WINAPI* g_wglCreateContext)(HDC);
extern BOOL(WINAPI* g_wglDeleteContext)(HGLRC);
extern BOOL(WINAPI* g_wglMakeCurrent)(HDC, HGLRC);
extern int(WINAPI* g_ChoosePixelFormat)(HDC, const PIXELFORMATDESCRIPTOR*);
extern BOOL(WINAPI* g_SetPixelFormat)(HDC, int, const PIXELFORMATDESCRIPTOR*);

// Returns false if loading the DLL fails. Missing exports are logged.
// name guessed
bool MELoadOpenGL(const char* p_library);

// Empty in the exe. It follows the loader, so probably its counterpart that
// lets go of opengl32. The linker folds it with the other empty functions
// (0x004b58e0, annotated in engine/audio/menullaudio.h). name guessed
void MEGLRelease();

#endif // MEGL_H
