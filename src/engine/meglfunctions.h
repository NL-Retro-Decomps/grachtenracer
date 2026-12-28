/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
// OpenGL 1.1 entry points in import order, followed by WGL and GDI.
// Included twice by megl.cpp to define the pointers and to load them.
// ME_GL_ENTRY takes the exported name, pointer, return type and argument types.
// The g_ names are guessed.

// GLOBAL: GRACHTEN 0x005248f4
// g_glAccum
ME_GL_ENTRY(glAccum, g_glAccum, void, (GLenum, GLfloat))

// GLOBAL: GRACHTEN 0x005248f8
// g_glAlphaFunc
ME_GL_ENTRY(glAlphaFunc, g_glAlphaFunc, void, (GLenum, GLclampf))

// GLOBAL: GRACHTEN 0x005248fc
// g_glAreTexturesResident
ME_GL_ENTRY(glAreTexturesResident, g_glAreTexturesResident, GLboolean, (GLsizei, const GLuint*, GLboolean*))

// GLOBAL: GRACHTEN 0x00524900
// g_glArrayElement
ME_GL_ENTRY(glArrayElement, g_glArrayElement, void, (GLint))

// GLOBAL: GRACHTEN 0x00524904
// g_glBegin
ME_GL_ENTRY(glBegin, g_glBegin, void, (GLenum))

// GLOBAL: GRACHTEN 0x00524908
// g_glBindTexture
ME_GL_ENTRY(glBindTexture, g_glBindTexture, void, (GLenum, GLuint))

// GLOBAL: GRACHTEN 0x0052490c
// g_glBitmap
ME_GL_ENTRY(glBitmap, g_glBitmap, void, (GLsizei, GLsizei, GLfloat, GLfloat, GLfloat, GLfloat, const GLubyte*))

// GLOBAL: GRACHTEN 0x00524910
// g_glBlendFunc
ME_GL_ENTRY(glBlendFunc, g_glBlendFunc, void, (GLenum, GLenum))

// GLOBAL: GRACHTEN 0x00524914
// g_glCallList
ME_GL_ENTRY(glCallList, g_glCallList, void, (GLuint))

// GLOBAL: GRACHTEN 0x00524918
// g_glCallLists
ME_GL_ENTRY(glCallLists, g_glCallLists, void, (GLsizei, GLenum, const GLvoid*))

// GLOBAL: GRACHTEN 0x0052491c
// g_glClear
ME_GL_ENTRY(glClear, g_glClear, void, (GLbitfield))

// GLOBAL: GRACHTEN 0x00524920
// g_glClearAccum
ME_GL_ENTRY(glClearAccum, g_glClearAccum, void, (GLfloat, GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524924
// g_glClearColor
ME_GL_ENTRY(glClearColor, g_glClearColor, void, (GLclampf, GLclampf, GLclampf, GLclampf))

// GLOBAL: GRACHTEN 0x00524928
// g_glClearDepth
ME_GL_ENTRY(glClearDepth, g_glClearDepth, void, (GLclampd))

// GLOBAL: GRACHTEN 0x0052492c
// g_glClearIndex
ME_GL_ENTRY(glClearIndex, g_glClearIndex, void, (GLfloat))

// GLOBAL: GRACHTEN 0x00524930
// g_glClearStencil
ME_GL_ENTRY(glClearStencil, g_glClearStencil, void, (GLint))

// GLOBAL: GRACHTEN 0x00524934
// g_glClipPlane
ME_GL_ENTRY(glClipPlane, g_glClipPlane, void, (GLenum, const GLdouble*))

// GLOBAL: GRACHTEN 0x00524938
// g_glColor3b
ME_GL_ENTRY(glColor3b, g_glColor3b, void, (GLbyte, GLbyte, GLbyte))

// GLOBAL: GRACHTEN 0x0052493c
// g_glColor3bv
ME_GL_ENTRY(glColor3bv, g_glColor3bv, void, (const GLbyte*))

// GLOBAL: GRACHTEN 0x00524940
// g_glColor3d
ME_GL_ENTRY(glColor3d, g_glColor3d, void, (GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524944
// g_glColor3dv
ME_GL_ENTRY(glColor3dv, g_glColor3dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524948
// g_glColor3f
ME_GL_ENTRY(glColor3f, g_glColor3f, void, (GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x0052494c
// g_glColor3fv
ME_GL_ENTRY(glColor3fv, g_glColor3fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524950
// g_glColor3i
ME_GL_ENTRY(glColor3i, g_glColor3i, void, (GLint, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524954
// g_glColor3iv
ME_GL_ENTRY(glColor3iv, g_glColor3iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524958
// g_glColor3s
ME_GL_ENTRY(glColor3s, g_glColor3s, void, (GLshort, GLshort, GLshort))

// GLOBAL: GRACHTEN 0x0052495c
// g_glColor3sv
ME_GL_ENTRY(glColor3sv, g_glColor3sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524960
// g_glColor3ub
ME_GL_ENTRY(glColor3ub, g_glColor3ub, void, (GLubyte, GLubyte, GLubyte))

// GLOBAL: GRACHTEN 0x00524964
// g_glColor3ubv
ME_GL_ENTRY(glColor3ubv, g_glColor3ubv, void, (const GLubyte*))

// GLOBAL: GRACHTEN 0x00524968
// g_glColor3ui
ME_GL_ENTRY(glColor3ui, g_glColor3ui, void, (GLuint, GLuint, GLuint))

// GLOBAL: GRACHTEN 0x0052496c
// g_glColor3uiv
ME_GL_ENTRY(glColor3uiv, g_glColor3uiv, void, (const GLuint*))

// GLOBAL: GRACHTEN 0x00524970
// g_glColor3us
ME_GL_ENTRY(glColor3us, g_glColor3us, void, (GLushort, GLushort, GLushort))

// GLOBAL: GRACHTEN 0x00524974
// g_glColor3usv
ME_GL_ENTRY(glColor3usv, g_glColor3usv, void, (const GLushort*))

// GLOBAL: GRACHTEN 0x00524978
// g_glColor4b
ME_GL_ENTRY(glColor4b, g_glColor4b, void, (GLbyte, GLbyte, GLbyte, GLbyte))

// GLOBAL: GRACHTEN 0x0052497c
// g_glColor4bv
ME_GL_ENTRY(glColor4bv, g_glColor4bv, void, (const GLbyte*))

// GLOBAL: GRACHTEN 0x00524980
// g_glColor4d
ME_GL_ENTRY(glColor4d, g_glColor4d, void, (GLdouble, GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524984
// g_glColor4dv
ME_GL_ENTRY(glColor4dv, g_glColor4dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524988
// g_glColor4f
ME_GL_ENTRY(glColor4f, g_glColor4f, void, (GLfloat, GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x0052498c
// g_glColor4fv
ME_GL_ENTRY(glColor4fv, g_glColor4fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524990
// g_glColor4i
ME_GL_ENTRY(glColor4i, g_glColor4i, void, (GLint, GLint, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524994
// g_glColor4iv
ME_GL_ENTRY(glColor4iv, g_glColor4iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524998
// g_glColor4s
ME_GL_ENTRY(glColor4s, g_glColor4s, void, (GLshort, GLshort, GLshort, GLshort))

// GLOBAL: GRACHTEN 0x0052499c
// g_glColor4sv
ME_GL_ENTRY(glColor4sv, g_glColor4sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x005249a0
// g_glColor4ub
ME_GL_ENTRY(glColor4ub, g_glColor4ub, void, (GLubyte, GLubyte, GLubyte, GLubyte))

// GLOBAL: GRACHTEN 0x005249a4
// g_glColor4ubv
ME_GL_ENTRY(glColor4ubv, g_glColor4ubv, void, (const GLubyte*))

// GLOBAL: GRACHTEN 0x005249a8
// g_glColor4ui
ME_GL_ENTRY(glColor4ui, g_glColor4ui, void, (GLuint, GLuint, GLuint, GLuint))

// GLOBAL: GRACHTEN 0x005249ac
// g_glColor4uiv
ME_GL_ENTRY(glColor4uiv, g_glColor4uiv, void, (const GLuint*))

// GLOBAL: GRACHTEN 0x005249b0
// g_glColor4us
ME_GL_ENTRY(glColor4us, g_glColor4us, void, (GLushort, GLushort, GLushort, GLushort))

// GLOBAL: GRACHTEN 0x005249b4
// g_glColor4usv
ME_GL_ENTRY(glColor4usv, g_glColor4usv, void, (const GLushort*))

// GLOBAL: GRACHTEN 0x005249b8
// g_glColorMask
ME_GL_ENTRY(glColorMask, g_glColorMask, void, (GLboolean, GLboolean, GLboolean, GLboolean))

// GLOBAL: GRACHTEN 0x005249bc
// g_glColorMaterial
ME_GL_ENTRY(glColorMaterial, g_glColorMaterial, void, (GLenum, GLenum))

// GLOBAL: GRACHTEN 0x005249c0
// g_glColorPointer
ME_GL_ENTRY(glColorPointer, g_glColorPointer, void, (GLint, GLenum, GLsizei, const GLvoid*))

// GLOBAL: GRACHTEN 0x005249c4
// g_glCopyPixels
ME_GL_ENTRY(glCopyPixels, g_glCopyPixels, void, (GLint, GLint, GLsizei, GLsizei, GLenum))

// GLOBAL: GRACHTEN 0x005249c8
// g_glCopyTexImage1D
ME_GL_ENTRY(glCopyTexImage1D, g_glCopyTexImage1D, void, (GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLint))

// GLOBAL: GRACHTEN 0x005249cc
// g_glCopyTexImage2D
ME_GL_ENTRY(glCopyTexImage2D, g_glCopyTexImage2D, void, (GLenum, GLint, GLenum, GLint, GLint, GLsizei, GLsizei, GLint))

// GLOBAL: GRACHTEN 0x005249d0
// g_glCopyTexSubImage1D
ME_GL_ENTRY(glCopyTexSubImage1D, g_glCopyTexSubImage1D, void, (GLenum, GLint, GLint, GLint, GLint, GLsizei))

// GLOBAL: GRACHTEN 0x005249d4
// g_glCopyTexSubImage2D
ME_GL_ENTRY(glCopyTexSubImage2D, g_glCopyTexSubImage2D, void, (GLenum, GLint, GLint, GLint, GLint, GLint, GLsizei, GLsizei))

// GLOBAL: GRACHTEN 0x005249d8
// g_glCullFace
ME_GL_ENTRY(glCullFace, g_glCullFace, void, (GLenum))

// GLOBAL: GRACHTEN 0x005249dc
// g_glDeleteLists
ME_GL_ENTRY(glDeleteLists, g_glDeleteLists, void, (GLuint, GLsizei))

// GLOBAL: GRACHTEN 0x005249e0
// g_glDeleteTextures
ME_GL_ENTRY(glDeleteTextures, g_glDeleteTextures, void, (GLsizei, const GLuint*))

// GLOBAL: GRACHTEN 0x005249e4
// g_glDepthFunc
ME_GL_ENTRY(glDepthFunc, g_glDepthFunc, void, (GLenum))

// GLOBAL: GRACHTEN 0x005249e8
// g_glDepthMask
ME_GL_ENTRY(glDepthMask, g_glDepthMask, void, (GLboolean))

// GLOBAL: GRACHTEN 0x005249ec
// g_glDepthRange
ME_GL_ENTRY(glDepthRange, g_glDepthRange, void, (GLclampd, GLclampd))

// GLOBAL: GRACHTEN 0x005249f0
// g_glDisable
ME_GL_ENTRY(glDisable, g_glDisable, void, (GLenum))

// GLOBAL: GRACHTEN 0x005249f4
// g_glDisableClientState
ME_GL_ENTRY(glDisableClientState, g_glDisableClientState, void, (GLenum))

// GLOBAL: GRACHTEN 0x005249f8
// g_glDrawArrays
ME_GL_ENTRY(glDrawArrays, g_glDrawArrays, void, (GLenum, GLint, GLsizei))

// GLOBAL: GRACHTEN 0x005249fc
// g_glDrawBuffer
ME_GL_ENTRY(glDrawBuffer, g_glDrawBuffer, void, (GLenum))

// GLOBAL: GRACHTEN 0x00524a00
// g_glDrawElements
ME_GL_ENTRY(glDrawElements, g_glDrawElements, void, (GLenum, GLsizei, GLenum, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524a04
// g_glDrawPixels
ME_GL_ENTRY(glDrawPixels, g_glDrawPixels, void, (GLsizei, GLsizei, GLenum, GLenum, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524a08
// g_glEdgeFlag
ME_GL_ENTRY(glEdgeFlag, g_glEdgeFlag, void, (GLboolean))

// GLOBAL: GRACHTEN 0x00524a0c
// g_glEdgeFlagPointer
ME_GL_ENTRY(glEdgeFlagPointer, g_glEdgeFlagPointer, void, (GLsizei, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524a10
// g_glEdgeFlagv
ME_GL_ENTRY(glEdgeFlagv, g_glEdgeFlagv, void, (const GLboolean*))

// GLOBAL: GRACHTEN 0x00524a14
// g_glEnable
ME_GL_ENTRY(glEnable, g_glEnable, void, (GLenum))

// GLOBAL: GRACHTEN 0x00524a18
// g_glEnableClientState
ME_GL_ENTRY(glEnableClientState, g_glEnableClientState, void, (GLenum))

// GLOBAL: GRACHTEN 0x00524a1c
// g_glEnd
ME_GL_ENTRY(glEnd, g_glEnd, void, ())

// GLOBAL: GRACHTEN 0x00524a20
// g_glEndList
ME_GL_ENTRY(glEndList, g_glEndList, void, ())

// GLOBAL: GRACHTEN 0x00524a24
// g_glEvalCoord1d
ME_GL_ENTRY(glEvalCoord1d, g_glEvalCoord1d, void, (GLdouble))

// GLOBAL: GRACHTEN 0x00524a28
// g_glEvalCoord1dv
ME_GL_ENTRY(glEvalCoord1dv, g_glEvalCoord1dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524a2c
// g_glEvalCoord1f
ME_GL_ENTRY(glEvalCoord1f, g_glEvalCoord1f, void, (GLfloat))

// GLOBAL: GRACHTEN 0x00524a30
// g_glEvalCoord1fv
ME_GL_ENTRY(glEvalCoord1fv, g_glEvalCoord1fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524a34
// g_glEvalCoord2d
ME_GL_ENTRY(glEvalCoord2d, g_glEvalCoord2d, void, (GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524a38
// g_glEvalCoord2dv
ME_GL_ENTRY(glEvalCoord2dv, g_glEvalCoord2dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524a3c
// g_glEvalCoord2f
ME_GL_ENTRY(glEvalCoord2f, g_glEvalCoord2f, void, (GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524a40
// g_glEvalCoord2fv
ME_GL_ENTRY(glEvalCoord2fv, g_glEvalCoord2fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524a44
// g_glEvalMesh1
ME_GL_ENTRY(glEvalMesh1, g_glEvalMesh1, void, (GLenum, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524a48
// g_glEvalMesh2
ME_GL_ENTRY(glEvalMesh2, g_glEvalMesh2, void, (GLenum, GLint, GLint, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524a4c
// g_glEvalPoint1
ME_GL_ENTRY(glEvalPoint1, g_glEvalPoint1, void, (GLint))

// GLOBAL: GRACHTEN 0x00524a50
// g_glEvalPoint2
ME_GL_ENTRY(glEvalPoint2, g_glEvalPoint2, void, (GLint, GLint))

// GLOBAL: GRACHTEN 0x00524a54
// g_glFeedbackBuffer
ME_GL_ENTRY(glFeedbackBuffer, g_glFeedbackBuffer, void, (GLsizei, GLenum, GLfloat*))

// GLOBAL: GRACHTEN 0x00524a58
// g_glFinish
ME_GL_ENTRY(glFinish, g_glFinish, void, ())

// GLOBAL: GRACHTEN 0x00524a5c
// g_glFlush
ME_GL_ENTRY(glFlush, g_glFlush, void, ())

// GLOBAL: GRACHTEN 0x00524a60
// g_glFogf
ME_GL_ENTRY(glFogf, g_glFogf, void, (GLenum, GLfloat))

// GLOBAL: GRACHTEN 0x00524a64
// g_glFogfv
ME_GL_ENTRY(glFogfv, g_glFogfv, void, (GLenum, const GLfloat*))

// GLOBAL: GRACHTEN 0x00524a68
// g_glFogi
ME_GL_ENTRY(glFogi, g_glFogi, void, (GLenum, GLint))

// GLOBAL: GRACHTEN 0x00524a6c
// g_glFogiv
ME_GL_ENTRY(glFogiv, g_glFogiv, void, (GLenum, const GLint*))

// GLOBAL: GRACHTEN 0x00524a70
// g_glFrontFace
ME_GL_ENTRY(glFrontFace, g_glFrontFace, void, (GLenum))

// GLOBAL: GRACHTEN 0x00524a74
// g_glFrustum
ME_GL_ENTRY(glFrustum, g_glFrustum, void, (GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524a78
// g_glGenLists
ME_GL_ENTRY(glGenLists, g_glGenLists, GLuint, (GLsizei))

// GLOBAL: GRACHTEN 0x00524a7c
// g_glGenTextures
ME_GL_ENTRY(glGenTextures, g_glGenTextures, void, (GLsizei, GLuint*))

// GLOBAL: GRACHTEN 0x00524a80
// g_glGetBooleanv
ME_GL_ENTRY(glGetBooleanv, g_glGetBooleanv, void, (GLenum, GLboolean*))

// GLOBAL: GRACHTEN 0x00524a84
// g_glGetClipPlane
ME_GL_ENTRY(glGetClipPlane, g_glGetClipPlane, void, (GLenum, GLdouble*))

// GLOBAL: GRACHTEN 0x00524a88
// g_glGetDoublev
ME_GL_ENTRY(glGetDoublev, g_glGetDoublev, void, (GLenum, GLdouble*))

// GLOBAL: GRACHTEN 0x00524a8c
// g_glGetError
ME_GL_ENTRY(glGetError, g_glGetError, GLenum, ())

// GLOBAL: GRACHTEN 0x00524a90
// g_glGetFloatv
ME_GL_ENTRY(glGetFloatv, g_glGetFloatv, void, (GLenum, GLfloat*))

// GLOBAL: GRACHTEN 0x00524a94
// g_glGetIntegerv
ME_GL_ENTRY(glGetIntegerv, g_glGetIntegerv, void, (GLenum, GLint*))

// GLOBAL: GRACHTEN 0x00524a98
// g_glGetLightfv
ME_GL_ENTRY(glGetLightfv, g_glGetLightfv, void, (GLenum, GLenum, GLfloat*))

// GLOBAL: GRACHTEN 0x00524a9c
// g_glGetLightiv
ME_GL_ENTRY(glGetLightiv, g_glGetLightiv, void, (GLenum, GLenum, GLint*))

// GLOBAL: GRACHTEN 0x00524aa0
// g_glGetMapdv
ME_GL_ENTRY(glGetMapdv, g_glGetMapdv, void, (GLenum, GLenum, GLdouble*))

// GLOBAL: GRACHTEN 0x00524aa4
// g_glGetMapfv
ME_GL_ENTRY(glGetMapfv, g_glGetMapfv, void, (GLenum, GLenum, GLfloat*))

// GLOBAL: GRACHTEN 0x00524aa8
// g_glGetMapiv
ME_GL_ENTRY(glGetMapiv, g_glGetMapiv, void, (GLenum, GLenum, GLint*))

// GLOBAL: GRACHTEN 0x00524aac
// g_glGetMaterialfv
ME_GL_ENTRY(glGetMaterialfv, g_glGetMaterialfv, void, (GLenum, GLenum, GLfloat*))

// GLOBAL: GRACHTEN 0x00524ab0
// g_glGetMaterialiv
ME_GL_ENTRY(glGetMaterialiv, g_glGetMaterialiv, void, (GLenum, GLenum, GLint*))

// GLOBAL: GRACHTEN 0x00524ab4
// g_glGetPixelMapfv
ME_GL_ENTRY(glGetPixelMapfv, g_glGetPixelMapfv, void, (GLenum, GLfloat*))

// GLOBAL: GRACHTEN 0x00524ab8
// g_glGetPixelMapuiv
ME_GL_ENTRY(glGetPixelMapuiv, g_glGetPixelMapuiv, void, (GLenum, GLuint*))

// GLOBAL: GRACHTEN 0x00524abc
// g_glGetPixelMapusv
ME_GL_ENTRY(glGetPixelMapusv, g_glGetPixelMapusv, void, (GLenum, GLushort*))

// GLOBAL: GRACHTEN 0x00524ac0
// g_glGetPointerv
ME_GL_ENTRY(glGetPointerv, g_glGetPointerv, void, (GLenum, GLvoid**))

// GLOBAL: GRACHTEN 0x00524ac4
// g_glGetPolygonStipple
ME_GL_ENTRY(glGetPolygonStipple, g_glGetPolygonStipple, void, (GLubyte*))

// GLOBAL: GRACHTEN 0x00524ac8
// g_glGetString
ME_GL_ENTRY(glGetString, g_glGetString, const GLubyte*, (GLenum))

// GLOBAL: GRACHTEN 0x00524acc
// g_glGetTexEnvfv
ME_GL_ENTRY(glGetTexEnvfv, g_glGetTexEnvfv, void, (GLenum, GLenum, GLfloat*))

// GLOBAL: GRACHTEN 0x00524ad0
// g_glGetTexEnviv
ME_GL_ENTRY(glGetTexEnviv, g_glGetTexEnviv, void, (GLenum, GLenum, GLint*))

// GLOBAL: GRACHTEN 0x00524ad4
// g_glGetTexGendv
ME_GL_ENTRY(glGetTexGendv, g_glGetTexGendv, void, (GLenum, GLenum, GLdouble*))

// GLOBAL: GRACHTEN 0x00524ad8
// g_glGetTexGenfv
ME_GL_ENTRY(glGetTexGenfv, g_glGetTexGenfv, void, (GLenum, GLenum, GLfloat*))

// GLOBAL: GRACHTEN 0x00524adc
// g_glGetTexGeniv
ME_GL_ENTRY(glGetTexGeniv, g_glGetTexGeniv, void, (GLenum, GLenum, GLint*))

// GLOBAL: GRACHTEN 0x00524ae0
// g_glGetTexImage
ME_GL_ENTRY(glGetTexImage, g_glGetTexImage, void, (GLenum, GLint, GLenum, GLenum, GLvoid*))

// GLOBAL: GRACHTEN 0x00524ae4
// g_glGetTexLevelParameterfv
ME_GL_ENTRY(glGetTexLevelParameterfv, g_glGetTexLevelParameterfv, void, (GLenum, GLint, GLenum, GLfloat*))

// GLOBAL: GRACHTEN 0x00524ae8
// g_glGetTexLevelParameteriv
ME_GL_ENTRY(glGetTexLevelParameteriv, g_glGetTexLevelParameteriv, void, (GLenum, GLint, GLenum, GLint*))

// GLOBAL: GRACHTEN 0x00524aec
// g_glGetTexParameterfv
ME_GL_ENTRY(glGetTexParameterfv, g_glGetTexParameterfv, void, (GLenum, GLenum, GLfloat*))

// GLOBAL: GRACHTEN 0x00524af0
// g_glGetTexParameteriv
ME_GL_ENTRY(glGetTexParameteriv, g_glGetTexParameteriv, void, (GLenum, GLenum, GLint*))

// GLOBAL: GRACHTEN 0x00524af4
// g_glHint
ME_GL_ENTRY(glHint, g_glHint, void, (GLenum, GLenum))

// GLOBAL: GRACHTEN 0x00524af8
// g_glIndexMask
ME_GL_ENTRY(glIndexMask, g_glIndexMask, void, (GLuint))

// GLOBAL: GRACHTEN 0x00524afc
// g_glIndexPointer
ME_GL_ENTRY(glIndexPointer, g_glIndexPointer, void, (GLenum, GLsizei, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524b00
// g_glIndexd
ME_GL_ENTRY(glIndexd, g_glIndexd, void, (GLdouble))

// GLOBAL: GRACHTEN 0x00524b04
// g_glIndexdv
ME_GL_ENTRY(glIndexdv, g_glIndexdv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524b08
// g_glIndexf
ME_GL_ENTRY(glIndexf, g_glIndexf, void, (GLfloat))

// GLOBAL: GRACHTEN 0x00524b0c
// g_glIndexfv
ME_GL_ENTRY(glIndexfv, g_glIndexfv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524b10
// g_glIndexi
ME_GL_ENTRY(glIndexi, g_glIndexi, void, (GLint))

// GLOBAL: GRACHTEN 0x00524b14
// g_glIndexiv
ME_GL_ENTRY(glIndexiv, g_glIndexiv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524b18
// g_glIndexs
ME_GL_ENTRY(glIndexs, g_glIndexs, void, (GLshort))

// GLOBAL: GRACHTEN 0x00524b1c
// g_glIndexsv
ME_GL_ENTRY(glIndexsv, g_glIndexsv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524b20
// g_glIndexub
ME_GL_ENTRY(glIndexub, g_glIndexub, void, (GLubyte))

// GLOBAL: GRACHTEN 0x00524b24
// g_glIndexubv
ME_GL_ENTRY(glIndexubv, g_glIndexubv, void, (const GLubyte*))

// GLOBAL: GRACHTEN 0x00524b28
// g_glInitNames
ME_GL_ENTRY(glInitNames, g_glInitNames, void, ())

// GLOBAL: GRACHTEN 0x00524b2c
// g_glInterleavedArrays
ME_GL_ENTRY(glInterleavedArrays, g_glInterleavedArrays, void, (GLenum, GLsizei, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524b30
// g_glIsEnabled
ME_GL_ENTRY(glIsEnabled, g_glIsEnabled, GLboolean, (GLenum))

// GLOBAL: GRACHTEN 0x00524b34
// g_glIsList
ME_GL_ENTRY(glIsList, g_glIsList, GLboolean, (GLuint))

// GLOBAL: GRACHTEN 0x00524b38
// g_glIsTexture
ME_GL_ENTRY(glIsTexture, g_glIsTexture, GLboolean, (GLuint))

// GLOBAL: GRACHTEN 0x00524b3c
// g_glLightModelf
ME_GL_ENTRY(glLightModelf, g_glLightModelf, void, (GLenum, GLfloat))

// GLOBAL: GRACHTEN 0x00524b40
// g_glLightModelfv
ME_GL_ENTRY(glLightModelfv, g_glLightModelfv, void, (GLenum, const GLfloat*))

// GLOBAL: GRACHTEN 0x00524b44
// g_glLightModeli
ME_GL_ENTRY(glLightModeli, g_glLightModeli, void, (GLenum, GLint))

// GLOBAL: GRACHTEN 0x00524b48
// g_glLightModeliv
ME_GL_ENTRY(glLightModeliv, g_glLightModeliv, void, (GLenum, const GLint*))

// GLOBAL: GRACHTEN 0x00524b4c
// g_glLightf
ME_GL_ENTRY(glLightf, g_glLightf, void, (GLenum, GLenum, GLfloat))

// GLOBAL: GRACHTEN 0x00524b50
// g_glLightfv
ME_GL_ENTRY(glLightfv, g_glLightfv, void, (GLenum, GLenum, const GLfloat*))

// GLOBAL: GRACHTEN 0x00524b54
// g_glLighti
ME_GL_ENTRY(glLighti, g_glLighti, void, (GLenum, GLenum, GLint))

// GLOBAL: GRACHTEN 0x00524b58
// g_glLightiv
ME_GL_ENTRY(glLightiv, g_glLightiv, void, (GLenum, GLenum, const GLint*))

// GLOBAL: GRACHTEN 0x00524b5c
// g_glLineStipple
ME_GL_ENTRY(glLineStipple, g_glLineStipple, void, (GLint, GLushort))

// GLOBAL: GRACHTEN 0x00524b60
// g_glLineWidth
ME_GL_ENTRY(glLineWidth, g_glLineWidth, void, (GLfloat))

// GLOBAL: GRACHTEN 0x00524b64
// g_glListBase
ME_GL_ENTRY(glListBase, g_glListBase, void, (GLuint))

// GLOBAL: GRACHTEN 0x00524b68
// g_glLoadIdentity
ME_GL_ENTRY(glLoadIdentity, g_glLoadIdentity, void, ())

// GLOBAL: GRACHTEN 0x00524b6c
// g_glLoadMatrixd
ME_GL_ENTRY(glLoadMatrixd, g_glLoadMatrixd, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524b70
// g_glLoadMatrixf
ME_GL_ENTRY(glLoadMatrixf, g_glLoadMatrixf, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524b74
// g_glLoadName
ME_GL_ENTRY(glLoadName, g_glLoadName, void, (GLuint))

// GLOBAL: GRACHTEN 0x00524b78
// g_glLogicOp
ME_GL_ENTRY(glLogicOp, g_glLogicOp, void, (GLenum))

// GLOBAL: GRACHTEN 0x00524b7c
// g_glMap1d
ME_GL_ENTRY(glMap1d, g_glMap1d, void, (GLenum, GLdouble, GLdouble, GLint, GLint, const GLdouble*))

// GLOBAL: GRACHTEN 0x00524b80
// g_glMap1f
ME_GL_ENTRY(glMap1f, g_glMap1f, void, (GLenum, GLfloat, GLfloat, GLint, GLint, const GLfloat*))

// GLOBAL: GRACHTEN 0x00524b84
// g_glMap2d
ME_GL_ENTRY(glMap2d, g_glMap2d, void, (GLenum, GLdouble, GLdouble, GLint, GLint, GLdouble, GLdouble, GLint, GLint, const GLdouble*))

// GLOBAL: GRACHTEN 0x00524b88
// g_glMap2f
ME_GL_ENTRY(glMap2f, g_glMap2f, void, (GLenum, GLfloat, GLfloat, GLint, GLint, GLfloat, GLfloat, GLint, GLint, const GLfloat*))

// GLOBAL: GRACHTEN 0x00524b8c
// g_glMapGrid1d
ME_GL_ENTRY(glMapGrid1d, g_glMapGrid1d, void, (GLint, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524b90
// g_glMapGrid1f
ME_GL_ENTRY(glMapGrid1f, g_glMapGrid1f, void, (GLint, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524b94
// g_glMapGrid2d
ME_GL_ENTRY(glMapGrid2d, g_glMapGrid2d, void, (GLint, GLdouble, GLdouble, GLint, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524b98
// g_glMapGrid2f
ME_GL_ENTRY(glMapGrid2f, g_glMapGrid2f, void, (GLint, GLfloat, GLfloat, GLint, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524b9c
// g_glMaterialf
ME_GL_ENTRY(glMaterialf, g_glMaterialf, void, (GLenum, GLenum, GLfloat))

// GLOBAL: GRACHTEN 0x00524ba0
// g_glMaterialfv
ME_GL_ENTRY(glMaterialfv, g_glMaterialfv, void, (GLenum, GLenum, const GLfloat*))

// GLOBAL: GRACHTEN 0x00524ba4
// g_glMateriali
ME_GL_ENTRY(glMateriali, g_glMateriali, void, (GLenum, GLenum, GLint))

// GLOBAL: GRACHTEN 0x00524ba8
// g_glMaterialiv
ME_GL_ENTRY(glMaterialiv, g_glMaterialiv, void, (GLenum, GLenum, const GLint*))

// GLOBAL: GRACHTEN 0x00524bac
// g_glMatrixMode
ME_GL_ENTRY(glMatrixMode, g_glMatrixMode, void, (GLenum))

// GLOBAL: GRACHTEN 0x00524bb0
// g_glMultMatrixd
ME_GL_ENTRY(glMultMatrixd, g_glMultMatrixd, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524bb4
// g_glMultMatrixf
ME_GL_ENTRY(glMultMatrixf, g_glMultMatrixf, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524bb8
// g_glNewList
ME_GL_ENTRY(glNewList, g_glNewList, void, (GLuint, GLenum))

// GLOBAL: GRACHTEN 0x00524bbc
// g_glNormal3b
ME_GL_ENTRY(glNormal3b, g_glNormal3b, void, (GLbyte, GLbyte, GLbyte))

// GLOBAL: GRACHTEN 0x00524bc0
// g_glNormal3bv
ME_GL_ENTRY(glNormal3bv, g_glNormal3bv, void, (const GLbyte*))

// GLOBAL: GRACHTEN 0x00524bc4
// g_glNormal3d
ME_GL_ENTRY(glNormal3d, g_glNormal3d, void, (GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524bc8
// g_glNormal3dv
ME_GL_ENTRY(glNormal3dv, g_glNormal3dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524bcc
// g_glNormal3f
ME_GL_ENTRY(glNormal3f, g_glNormal3f, void, (GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524bd0
// g_glNormal3fv
ME_GL_ENTRY(glNormal3fv, g_glNormal3fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524bd4
// g_glNormal3i
ME_GL_ENTRY(glNormal3i, g_glNormal3i, void, (GLint, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524bd8
// g_glNormal3iv
ME_GL_ENTRY(glNormal3iv, g_glNormal3iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524bdc
// g_glNormal3s
ME_GL_ENTRY(glNormal3s, g_glNormal3s, void, (GLshort, GLshort, GLshort))

// GLOBAL: GRACHTEN 0x00524be0
// g_glNormal3sv
ME_GL_ENTRY(glNormal3sv, g_glNormal3sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524be4
// g_glNormalPointer
ME_GL_ENTRY(glNormalPointer, g_glNormalPointer, void, (GLenum, GLsizei, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524be8
// g_glOrtho
ME_GL_ENTRY(glOrtho, g_glOrtho, void, (GLdouble, GLdouble, GLdouble, GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524bec
// g_glPassThrough
ME_GL_ENTRY(glPassThrough, g_glPassThrough, void, (GLfloat))

// GLOBAL: GRACHTEN 0x00524bf0
// g_glPixelMapfv
ME_GL_ENTRY(glPixelMapfv, g_glPixelMapfv, void, (GLenum, GLsizei, const GLfloat*))

// GLOBAL: GRACHTEN 0x00524bf4
// g_glPixelMapuiv
ME_GL_ENTRY(glPixelMapuiv, g_glPixelMapuiv, void, (GLenum, GLsizei, const GLuint*))

// GLOBAL: GRACHTEN 0x00524bf8
// g_glPixelMapusv
ME_GL_ENTRY(glPixelMapusv, g_glPixelMapusv, void, (GLenum, GLsizei, const GLushort*))

// GLOBAL: GRACHTEN 0x00524bfc
// g_glPixelStoref
ME_GL_ENTRY(glPixelStoref, g_glPixelStoref, void, (GLenum, GLfloat))

// GLOBAL: GRACHTEN 0x00524c00
// g_glPixelStorei
ME_GL_ENTRY(glPixelStorei, g_glPixelStorei, void, (GLenum, GLint))

// GLOBAL: GRACHTEN 0x00524c04
// g_glPixelTransferf
ME_GL_ENTRY(glPixelTransferf, g_glPixelTransferf, void, (GLenum, GLfloat))

// GLOBAL: GRACHTEN 0x00524c08
// g_glPixelTransferi
ME_GL_ENTRY(glPixelTransferi, g_glPixelTransferi, void, (GLenum, GLint))

// GLOBAL: GRACHTEN 0x00524c0c
// g_glPixelZoom
ME_GL_ENTRY(glPixelZoom, g_glPixelZoom, void, (GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524c10
// g_glPointSize
ME_GL_ENTRY(glPointSize, g_glPointSize, void, (GLfloat))

// GLOBAL: GRACHTEN 0x00524c14
// g_glPolygonMode
ME_GL_ENTRY(glPolygonMode, g_glPolygonMode, void, (GLenum, GLenum))

// GLOBAL: GRACHTEN 0x00524c18
// g_glPolygonOffset
ME_GL_ENTRY(glPolygonOffset, g_glPolygonOffset, void, (GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524c1c
// g_glPolygonStipple
ME_GL_ENTRY(glPolygonStipple, g_glPolygonStipple, void, (const GLubyte*))

// GLOBAL: GRACHTEN 0x00524c20
// g_glPopAttrib
ME_GL_ENTRY(glPopAttrib, g_glPopAttrib, void, ())

// GLOBAL: GRACHTEN 0x00524c24
// g_glPopClientAttrib
ME_GL_ENTRY(glPopClientAttrib, g_glPopClientAttrib, void, ())

// GLOBAL: GRACHTEN 0x00524c28
// g_glPopMatrix
ME_GL_ENTRY(glPopMatrix, g_glPopMatrix, void, ())

// GLOBAL: GRACHTEN 0x00524c2c
// g_glPopName
ME_GL_ENTRY(glPopName, g_glPopName, void, ())

// GLOBAL: GRACHTEN 0x00524c30
// g_glPrioritizeTextures
ME_GL_ENTRY(glPrioritizeTextures, g_glPrioritizeTextures, void, (GLsizei, const GLuint*, const GLclampf*))

// GLOBAL: GRACHTEN 0x00524c34
// g_glPushAttrib
ME_GL_ENTRY(glPushAttrib, g_glPushAttrib, void, (GLbitfield))

// GLOBAL: GRACHTEN 0x00524c38
// g_glPushClientAttrib
ME_GL_ENTRY(glPushClientAttrib, g_glPushClientAttrib, void, (GLbitfield))

// GLOBAL: GRACHTEN 0x00524c3c
// g_glPushMatrix
ME_GL_ENTRY(glPushMatrix, g_glPushMatrix, void, ())

// GLOBAL: GRACHTEN 0x00524c40
// g_glPushName
ME_GL_ENTRY(glPushName, g_glPushName, void, (GLuint))

// GLOBAL: GRACHTEN 0x00524c44
// g_glRasterPos2d
ME_GL_ENTRY(glRasterPos2d, g_glRasterPos2d, void, (GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524c48
// g_glRasterPos2dv
ME_GL_ENTRY(glRasterPos2dv, g_glRasterPos2dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524c4c
// g_glRasterPos2f
ME_GL_ENTRY(glRasterPos2f, g_glRasterPos2f, void, (GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524c50
// g_glRasterPos2fv
ME_GL_ENTRY(glRasterPos2fv, g_glRasterPos2fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524c54
// g_glRasterPos2i
ME_GL_ENTRY(glRasterPos2i, g_glRasterPos2i, void, (GLint, GLint))

// GLOBAL: GRACHTEN 0x00524c58
// g_glRasterPos2iv
ME_GL_ENTRY(glRasterPos2iv, g_glRasterPos2iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524c5c
// g_glRasterPos2s
ME_GL_ENTRY(glRasterPos2s, g_glRasterPos2s, void, (GLshort, GLshort))

// GLOBAL: GRACHTEN 0x00524c60
// g_glRasterPos2sv
ME_GL_ENTRY(glRasterPos2sv, g_glRasterPos2sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524c64
// g_glRasterPos3d
ME_GL_ENTRY(glRasterPos3d, g_glRasterPos3d, void, (GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524c68
// g_glRasterPos3dv
ME_GL_ENTRY(glRasterPos3dv, g_glRasterPos3dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524c6c
// g_glRasterPos3f
ME_GL_ENTRY(glRasterPos3f, g_glRasterPos3f, void, (GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524c70
// g_glRasterPos3fv
ME_GL_ENTRY(glRasterPos3fv, g_glRasterPos3fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524c74
// g_glRasterPos3i
ME_GL_ENTRY(glRasterPos3i, g_glRasterPos3i, void, (GLint, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524c78
// g_glRasterPos3iv
ME_GL_ENTRY(glRasterPos3iv, g_glRasterPos3iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524c7c
// g_glRasterPos3s
ME_GL_ENTRY(glRasterPos3s, g_glRasterPos3s, void, (GLshort, GLshort, GLshort))

// GLOBAL: GRACHTEN 0x00524c80
// g_glRasterPos3sv
ME_GL_ENTRY(glRasterPos3sv, g_glRasterPos3sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524c84
// g_glRasterPos4d
ME_GL_ENTRY(glRasterPos4d, g_glRasterPos4d, void, (GLdouble, GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524c88
// g_glRasterPos4dv
ME_GL_ENTRY(glRasterPos4dv, g_glRasterPos4dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524c8c
// g_glRasterPos4f
ME_GL_ENTRY(glRasterPos4f, g_glRasterPos4f, void, (GLfloat, GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524c90
// g_glRasterPos4fv
ME_GL_ENTRY(glRasterPos4fv, g_glRasterPos4fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524c94
// g_glRasterPos4i
ME_GL_ENTRY(glRasterPos4i, g_glRasterPos4i, void, (GLint, GLint, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524c98
// g_glRasterPos4iv
ME_GL_ENTRY(glRasterPos4iv, g_glRasterPos4iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524c9c
// g_glRasterPos4s
ME_GL_ENTRY(glRasterPos4s, g_glRasterPos4s, void, (GLshort, GLshort, GLshort, GLshort))

// GLOBAL: GRACHTEN 0x00524ca0
// g_glRasterPos4sv
ME_GL_ENTRY(glRasterPos4sv, g_glRasterPos4sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524ca4
// g_glReadBuffer
ME_GL_ENTRY(glReadBuffer, g_glReadBuffer, void, (GLenum))

// GLOBAL: GRACHTEN 0x00524ca8
// g_glReadPixels
ME_GL_ENTRY(glReadPixels, g_glReadPixels, void, (GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, GLvoid*))

// GLOBAL: GRACHTEN 0x00524cac
// g_glRectd
ME_GL_ENTRY(glRectd, g_glRectd, void, (GLdouble, GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524cb0
// g_glRectdv
ME_GL_ENTRY(glRectdv, g_glRectdv, void, (const GLdouble*, const GLdouble*))

// GLOBAL: GRACHTEN 0x00524cb4
// g_glRectf
ME_GL_ENTRY(glRectf, g_glRectf, void, (GLfloat, GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524cb8
// g_glRectfv
ME_GL_ENTRY(glRectfv, g_glRectfv, void, (const GLfloat*, const GLfloat*))

// GLOBAL: GRACHTEN 0x00524cbc
// g_glRecti
ME_GL_ENTRY(glRecti, g_glRecti, void, (GLint, GLint, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524cc0
// g_glRectiv
ME_GL_ENTRY(glRectiv, g_glRectiv, void, (const GLint*, const GLint*))

// GLOBAL: GRACHTEN 0x00524cc4
// g_glRects
ME_GL_ENTRY(glRects, g_glRects, void, (GLshort, GLshort, GLshort, GLshort))

// GLOBAL: GRACHTEN 0x00524cc8
// g_glRectsv
ME_GL_ENTRY(glRectsv, g_glRectsv, void, (const GLshort*, const GLshort*))

// GLOBAL: GRACHTEN 0x00524ccc
// g_glRenderMode
ME_GL_ENTRY(glRenderMode, g_glRenderMode, GLint, (GLenum))

// GLOBAL: GRACHTEN 0x00524cd0
// g_glRotated
ME_GL_ENTRY(glRotated, g_glRotated, void, (GLdouble, GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524cd4
// g_glRotatef
ME_GL_ENTRY(glRotatef, g_glRotatef, void, (GLfloat, GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524cd8
// g_glScaled
ME_GL_ENTRY(glScaled, g_glScaled, void, (GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524cdc
// g_glScalef
ME_GL_ENTRY(glScalef, g_glScalef, void, (GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524ce0
// g_glScissor
ME_GL_ENTRY(glScissor, g_glScissor, void, (GLint, GLint, GLsizei, GLsizei))

// GLOBAL: GRACHTEN 0x00524ce4
// g_glSelectBuffer
ME_GL_ENTRY(glSelectBuffer, g_glSelectBuffer, void, (GLsizei, GLuint*))

// GLOBAL: GRACHTEN 0x00524ce8
// g_glShadeModel
ME_GL_ENTRY(glShadeModel, g_glShadeModel, void, (GLenum))

// GLOBAL: GRACHTEN 0x00524cec
// g_glStencilFunc
ME_GL_ENTRY(glStencilFunc, g_glStencilFunc, void, (GLenum, GLint, GLuint))

// GLOBAL: GRACHTEN 0x00524cf0
// g_glStencilMask
ME_GL_ENTRY(glStencilMask, g_glStencilMask, void, (GLuint))

// GLOBAL: GRACHTEN 0x00524cf4
// g_glStencilOp
ME_GL_ENTRY(glStencilOp, g_glStencilOp, void, (GLenum, GLenum, GLenum))

// GLOBAL: GRACHTEN 0x00524cf8
// g_glTexCoord1d
ME_GL_ENTRY(glTexCoord1d, g_glTexCoord1d, void, (GLdouble))

// GLOBAL: GRACHTEN 0x00524cfc
// g_glTexCoord1dv
ME_GL_ENTRY(glTexCoord1dv, g_glTexCoord1dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524d00
// g_glTexCoord1f
ME_GL_ENTRY(glTexCoord1f, g_glTexCoord1f, void, (GLfloat))

// GLOBAL: GRACHTEN 0x00524d04
// g_glTexCoord1fv
ME_GL_ENTRY(glTexCoord1fv, g_glTexCoord1fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524d08
// g_glTexCoord1i
ME_GL_ENTRY(glTexCoord1i, g_glTexCoord1i, void, (GLint))

// GLOBAL: GRACHTEN 0x00524d0c
// g_glTexCoord1iv
ME_GL_ENTRY(glTexCoord1iv, g_glTexCoord1iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524d10
// g_glTexCoord1s
ME_GL_ENTRY(glTexCoord1s, g_glTexCoord1s, void, (GLshort))

// GLOBAL: GRACHTEN 0x00524d14
// g_glTexCoord1sv
ME_GL_ENTRY(glTexCoord1sv, g_glTexCoord1sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524d18
// g_glTexCoord2d
ME_GL_ENTRY(glTexCoord2d, g_glTexCoord2d, void, (GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524d1c
// g_glTexCoord2dv
ME_GL_ENTRY(glTexCoord2dv, g_glTexCoord2dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524d20
// g_glTexCoord2f
ME_GL_ENTRY(glTexCoord2f, g_glTexCoord2f, void, (GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524d24
// g_glTexCoord2fv
ME_GL_ENTRY(glTexCoord2fv, g_glTexCoord2fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524d28
// g_glTexCoord2i
ME_GL_ENTRY(glTexCoord2i, g_glTexCoord2i, void, (GLint, GLint))

// GLOBAL: GRACHTEN 0x00524d2c
// g_glTexCoord2iv
ME_GL_ENTRY(glTexCoord2iv, g_glTexCoord2iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524d30
// g_glTexCoord2s
ME_GL_ENTRY(glTexCoord2s, g_glTexCoord2s, void, (GLshort, GLshort))

// GLOBAL: GRACHTEN 0x00524d34
// g_glTexCoord2sv
ME_GL_ENTRY(glTexCoord2sv, g_glTexCoord2sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524d38
// g_glTexCoord3d
ME_GL_ENTRY(glTexCoord3d, g_glTexCoord3d, void, (GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524d3c
// g_glTexCoord3dv
ME_GL_ENTRY(glTexCoord3dv, g_glTexCoord3dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524d40
// g_glTexCoord3f
ME_GL_ENTRY(glTexCoord3f, g_glTexCoord3f, void, (GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524d44
// g_glTexCoord3fv
ME_GL_ENTRY(glTexCoord3fv, g_glTexCoord3fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524d48
// g_glTexCoord3i
ME_GL_ENTRY(glTexCoord3i, g_glTexCoord3i, void, (GLint, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524d4c
// g_glTexCoord3iv
ME_GL_ENTRY(glTexCoord3iv, g_glTexCoord3iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524d50
// g_glTexCoord3s
ME_GL_ENTRY(glTexCoord3s, g_glTexCoord3s, void, (GLshort, GLshort, GLshort))

// GLOBAL: GRACHTEN 0x00524d54
// g_glTexCoord3sv
ME_GL_ENTRY(glTexCoord3sv, g_glTexCoord3sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524d58
// g_glTexCoord4d
ME_GL_ENTRY(glTexCoord4d, g_glTexCoord4d, void, (GLdouble, GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524d5c
// g_glTexCoord4dv
ME_GL_ENTRY(glTexCoord4dv, g_glTexCoord4dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524d60
// g_glTexCoord4f
ME_GL_ENTRY(glTexCoord4f, g_glTexCoord4f, void, (GLfloat, GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524d64
// g_glTexCoord4fv
ME_GL_ENTRY(glTexCoord4fv, g_glTexCoord4fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524d68
// g_glTexCoord4i
ME_GL_ENTRY(glTexCoord4i, g_glTexCoord4i, void, (GLint, GLint, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524d6c
// g_glTexCoord4iv
ME_GL_ENTRY(glTexCoord4iv, g_glTexCoord4iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524d70
// g_glTexCoord4s
ME_GL_ENTRY(glTexCoord4s, g_glTexCoord4s, void, (GLshort, GLshort, GLshort, GLshort))

// GLOBAL: GRACHTEN 0x00524d74
// g_glTexCoord4sv
ME_GL_ENTRY(glTexCoord4sv, g_glTexCoord4sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524d78
// g_glTexCoordPointer
ME_GL_ENTRY(glTexCoordPointer, g_glTexCoordPointer, void, (GLint, GLenum, GLsizei, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524d7c
// g_glTexEnvf
ME_GL_ENTRY(glTexEnvf, g_glTexEnvf, void, (GLenum, GLenum, GLfloat))

// GLOBAL: GRACHTEN 0x00524d80
// g_glTexEnvfv
ME_GL_ENTRY(glTexEnvfv, g_glTexEnvfv, void, (GLenum, GLenum, const GLfloat*))

// GLOBAL: GRACHTEN 0x00524d84
// g_glTexEnvi
ME_GL_ENTRY(glTexEnvi, g_glTexEnvi, void, (GLenum, GLenum, GLint))

// GLOBAL: GRACHTEN 0x00524d88
// g_glTexEnviv
ME_GL_ENTRY(glTexEnviv, g_glTexEnviv, void, (GLenum, GLenum, const GLint*))

// GLOBAL: GRACHTEN 0x00524d8c
// g_glTexGend
ME_GL_ENTRY(glTexGend, g_glTexGend, void, (GLenum, GLenum, GLdouble))

// GLOBAL: GRACHTEN 0x00524d90
// g_glTexGendv
ME_GL_ENTRY(glTexGendv, g_glTexGendv, void, (GLenum, GLenum, const GLdouble*))

// GLOBAL: GRACHTEN 0x00524d94
// g_glTexGenf
ME_GL_ENTRY(glTexGenf, g_glTexGenf, void, (GLenum, GLenum, GLfloat))

// GLOBAL: GRACHTEN 0x00524d98
// g_glTexGenfv
ME_GL_ENTRY(glTexGenfv, g_glTexGenfv, void, (GLenum, GLenum, const GLfloat*))

// GLOBAL: GRACHTEN 0x00524d9c
// g_glTexGeni
ME_GL_ENTRY(glTexGeni, g_glTexGeni, void, (GLenum, GLenum, GLint))

// GLOBAL: GRACHTEN 0x00524da0
// g_glTexGeniv
ME_GL_ENTRY(glTexGeniv, g_glTexGeniv, void, (GLenum, GLenum, const GLint*))

// GLOBAL: GRACHTEN 0x00524da4
// g_glTexImage1D
ME_GL_ENTRY(glTexImage1D, g_glTexImage1D, void, (GLenum, GLint, GLint, GLsizei, GLint, GLenum, GLenum, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524da8
// g_glTexImage2D
ME_GL_ENTRY(glTexImage2D, g_glTexImage2D, void, (GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524dac
// g_glTexParameterf
ME_GL_ENTRY(glTexParameterf, g_glTexParameterf, void, (GLenum, GLenum, GLfloat))

// GLOBAL: GRACHTEN 0x00524db0
// g_glTexParameterfv
ME_GL_ENTRY(glTexParameterfv, g_glTexParameterfv, void, (GLenum, GLenum, const GLfloat*))

// GLOBAL: GRACHTEN 0x00524db4
// g_glTexParameteri
ME_GL_ENTRY(glTexParameteri, g_glTexParameteri, void, (GLenum, GLenum, GLint))

// GLOBAL: GRACHTEN 0x00524db8
// g_glTexParameteriv
ME_GL_ENTRY(glTexParameteriv, g_glTexParameteriv, void, (GLenum, GLenum, const GLint*))

// GLOBAL: GRACHTEN 0x00524dbc
// g_glTexSubImage1D
ME_GL_ENTRY(glTexSubImage1D, g_glTexSubImage1D, void, (GLenum, GLint, GLint, GLsizei, GLenum, GLenum, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524dc0
// g_glTexSubImage2D
ME_GL_ENTRY(glTexSubImage2D, g_glTexSubImage2D, void, (GLenum, GLint, GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524dc4
// g_glTranslated
ME_GL_ENTRY(glTranslated, g_glTranslated, void, (GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524dc8
// g_glTranslatef
ME_GL_ENTRY(glTranslatef, g_glTranslatef, void, (GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524dcc
// g_glVertex2d
ME_GL_ENTRY(glVertex2d, g_glVertex2d, void, (GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524dd0
// g_glVertex2dv
ME_GL_ENTRY(glVertex2dv, g_glVertex2dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524dd4
// g_glVertex2f
ME_GL_ENTRY(glVertex2f, g_glVertex2f, void, (GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524dd8
// g_glVertex2fv
ME_GL_ENTRY(glVertex2fv, g_glVertex2fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524ddc
// g_glVertex2i
ME_GL_ENTRY(glVertex2i, g_glVertex2i, void, (GLint, GLint))

// GLOBAL: GRACHTEN 0x00524de0
// g_glVertex2iv
ME_GL_ENTRY(glVertex2iv, g_glVertex2iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524de4
// g_glVertex2s
ME_GL_ENTRY(glVertex2s, g_glVertex2s, void, (GLshort, GLshort))

// GLOBAL: GRACHTEN 0x00524de8
// g_glVertex2sv
ME_GL_ENTRY(glVertex2sv, g_glVertex2sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524dec
// g_glVertex3d
ME_GL_ENTRY(glVertex3d, g_glVertex3d, void, (GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524df0
// g_glVertex3dv
ME_GL_ENTRY(glVertex3dv, g_glVertex3dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524df4
// g_glVertex3f
ME_GL_ENTRY(glVertex3f, g_glVertex3f, void, (GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524df8
// g_glVertex3fv
ME_GL_ENTRY(glVertex3fv, g_glVertex3fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524dfc
// g_glVertex3i
ME_GL_ENTRY(glVertex3i, g_glVertex3i, void, (GLint, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524e00
// g_glVertex3iv
ME_GL_ENTRY(glVertex3iv, g_glVertex3iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524e04
// g_glVertex3s
ME_GL_ENTRY(glVertex3s, g_glVertex3s, void, (GLshort, GLshort, GLshort))

// GLOBAL: GRACHTEN 0x00524e08
// g_glVertex3sv
ME_GL_ENTRY(glVertex3sv, g_glVertex3sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524e0c
// g_glVertex4d
ME_GL_ENTRY(glVertex4d, g_glVertex4d, void, (GLdouble, GLdouble, GLdouble, GLdouble))

// GLOBAL: GRACHTEN 0x00524e10
// g_glVertex4dv
ME_GL_ENTRY(glVertex4dv, g_glVertex4dv, void, (const GLdouble*))

// GLOBAL: GRACHTEN 0x00524e14
// g_glVertex4f
ME_GL_ENTRY(glVertex4f, g_glVertex4f, void, (GLfloat, GLfloat, GLfloat, GLfloat))

// GLOBAL: GRACHTEN 0x00524e18
// g_glVertex4fv
ME_GL_ENTRY(glVertex4fv, g_glVertex4fv, void, (const GLfloat*))

// GLOBAL: GRACHTEN 0x00524e1c
// g_glVertex4i
ME_GL_ENTRY(glVertex4i, g_glVertex4i, void, (GLint, GLint, GLint, GLint))

// GLOBAL: GRACHTEN 0x00524e20
// g_glVertex4iv
ME_GL_ENTRY(glVertex4iv, g_glVertex4iv, void, (const GLint*))

// GLOBAL: GRACHTEN 0x00524e24
// g_glVertex4s
ME_GL_ENTRY(glVertex4s, g_glVertex4s, void, (GLshort, GLshort, GLshort, GLshort))

// GLOBAL: GRACHTEN 0x00524e28
// g_glVertex4sv
ME_GL_ENTRY(glVertex4sv, g_glVertex4sv, void, (const GLshort*))

// GLOBAL: GRACHTEN 0x00524e2c
// g_glVertexPointer
ME_GL_ENTRY(glVertexPointer, g_glVertexPointer, void, (GLint, GLenum, GLsizei, const GLvoid*))

// GLOBAL: GRACHTEN 0x00524e30
// g_glViewport
ME_GL_ENTRY(glViewport, g_glViewport, void, (GLint, GLint, GLsizei, GLsizei))

// Window system functions

// GLOBAL: GRACHTEN 0x00524ed4
// g_SwapBuffers
ME_GL_ENTRY(SwapBuffers, g_SwapBuffers, BOOL, (HDC))

// GLOBAL: GRACHTEN 0x00524ed8
// g_wglCreateContext
ME_GL_ENTRY(wglCreateContext, g_wglCreateContext, HGLRC, (HDC))

// GLOBAL: GRACHTEN 0x00524edc
// g_wglDeleteContext
ME_GL_ENTRY(wglDeleteContext, g_wglDeleteContext, BOOL, (HGLRC))

// GLOBAL: GRACHTEN 0x00524ee0
// g_wglMakeCurrent
ME_GL_ENTRY(wglMakeCurrent, g_wglMakeCurrent, BOOL, (HDC, HGLRC))

// GLOBAL: GRACHTEN 0x00524ee4
// g_wglSwapLayerBuffers
ME_GL_ENTRY(wglSwapLayerBuffers, g_wglSwapLayerBuffers, BOOL, (HDC, UINT))

// GLOBAL: GRACHTEN 0x00524ee8
// g_wglGetProcAddress
ME_GL_ENTRY(wglGetProcAddress, g_wglGetProcAddress, PROC, (LPCSTR))

// GLOBAL: GRACHTEN 0x00524eec
// g_ChoosePixelFormat
ME_GL_ENTRY(ChoosePixelFormat, g_ChoosePixelFormat, int, (HDC, const PIXELFORMATDESCRIPTOR*))

// GLOBAL: GRACHTEN 0x00524ef0
// g_DescribePixelFormat
ME_GL_ENTRY(DescribePixelFormat, g_DescribePixelFormat, int, (HDC, int, UINT, LPPIXELFORMATDESCRIPTOR))

// GLOBAL: GRACHTEN 0x00524ef4
// g_SetPixelFormat
ME_GL_ENTRY(SetPixelFormat, g_SetPixelFormat, BOOL, (HDC, int, const PIXELFORMATDESCRIPTOR*))
