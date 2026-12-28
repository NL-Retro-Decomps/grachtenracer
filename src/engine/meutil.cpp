/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 The Grachten Racer decomp contributors
 * Additional attribution term under GPL section 7(b): see NOTICE.md
 */
#include "meutil.h"
#include "engine/me3dapi.h"
#include "game/menu.h" // CMenuControlHolder
#include "game/gameinfo.h" // GetModulePath, MakeRelativePath

#include <d3d.h> // the DDERR_ and D3DERR_ codes
#include <direct.h>

// The path in one case with backslashes only. name guessed
CString NormalizePath(const CString& p_path); // 0x00469a50

static inline void ChangeToParentDirectory(LPCTSTR p_path) // name guessed
{
    _chdir(MEGetFolder(p_path));
}

// FUNCTION: GRACHTEN 0x00469550
void MESetWorkingDirectory() // name guessed
{
    ChangeToParentDirectory(GetModulePath());
}

// As in MEDebugPrint, the conversion of the normalized name is a call to
// the shared one-instruction getter (0x0042bc20). name guessed
// FUNCTION: GRACHTEN 0x004695d0
bool MEFileExists(const char* p_path)
{
    HANDLE file = CreateFile(
        (char*) ((CMenuControlHolder&) MENormalizeName(p_path)).Get(),
        GENERIC_READ,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    ); // name guessed
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    CloseHandle(file);
    return true;
}

// FUNCTION: GRACHTEN 0x00469670
FILETIME MEGetFileTime(const char* p_path)
{
    FILETIME time; // name guessed
    time.dwLowDateTime = 0;
    time.dwHighDateTime = 0;
    HANDLE file = CreateFile(
        (char*) ((CMenuControlHolder&) MENormalizeName(p_path)).Get(),
        GENERIC_READ,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    ); // name guessed
    if (file != INVALID_HANDLE_VALUE) {
        GetFileTime(file, NULL, NULL, &time);
        CloseHandle(file);
    }
    return time;
}

// FUNCTION: GRACHTEN 0x00469730
CString MEGetFolder(CString p_path) // name guessed
{
    for (int i = p_path.GetLength() - 1; i >= 0; i--) {
        char c = p_path[i]; // name guessed
        if (c == '\\' || c == ':' || c == '/') {
            return p_path.Left(i + 1);
        }
    }
    return p_path;
}

// FUNCTION: GRACHTEN 0x004697d0
CString MEGetFileName(CString p_path) // name guessed
{
    int start = 0; // name guessed
    int length = p_path.GetLength(); // name guessed
    const char* text = p_path; // name guessed
    for (int i = 0; i < length; i++) {
        if (text[i] == '\\' || text[i] == ':' || text[i] == '/') {
            start = i + 1;
        }
    }
    if (start > 0) {
        return p_path.Right(length - start);
    }
    return p_path;
}

// The text after the last dot of the file name; empty without one.
// FUNCTION: GRACHTEN 0x00469880
CString MEGetExtension(const CString& p_path)
{
    CString extension; // name guessed
    for (int i = p_path.GetLength() - 1; i >= 0; i--) {
        char c = p_path[i]; // name guessed
        if (c == '.') {
            extension = p_path.Right(p_path.GetLength() - i - 1);
            break;
        }
        if (c == ':' || c == '\\' || c == '/') {
            break;
        }
    }
    return extension;
}

// Normalizes the path and strips the base folder only at the start. Names guessed.
// FUNCTION: GRACHTEN 0x00469940
void MakeRelativePath(CString& p_path, const CString& p_base)
{
    CString base = p_base; // name guessed
    base = NormalizePath(base);
    if (!base.IsEmpty() && base[base.GetLength() - 1] != '\\') {
        base += '\\';
    }
    p_path = NormalizePath(p_path);
    int pos = p_path.Find(base); // name guessed
    if (pos == 0) {
        p_path = p_path.Right(p_path.GetLength() - base.GetLength());
    }
}

// Upper-cases the path and turns '/' into '\\'. name guessed
// FUNCTION: GRACHTEN 0x00469a50
CString NormalizePath(const CString& p_path)
{
    CString path = p_path; // name guessed
    path.MakeUpper();
    path.Replace('/', '\\');
    return path;
}

// The folder containing the executable, without the last separator. Name guessed.
// FUNCTION: GRACHTEN 0x00469ae0
CString GetModulePath()
{
    CString path; // name guessed
    GetModuleFileName(NULL, path.GetBufferSetLength(MAX_PATH), MAX_PATH);
    path.ReleaseBuffer();
    for (int i = path.GetLength() - 1; i >= 0; i--) {
        char c = path[i]; // name guessed
        if (c == '\\' || c == '/' || c == ':') {
            path = path.Left(i);
            break;
        }
    }
    return path;
}

// FUNCTION: GRACHTEN 0x00469bc0
CString MENormalizeName(CString p_name)
{
    CString path; // name guessed
    if (p_name.GetLength() > 2 && p_name[1] == ':') {
        path = p_name;
    }
    else if (p_name.GetLength() > 2 && p_name[0] == '\\' && p_name[1] == '\\') {
        path = p_name;
    }
    else if (p_name.GetLength() > 2 && p_name[0] == '.' && (p_name[1] == '/' || p_name[1] == '\\')) {
        path = GetModulePath() + p_name.Right(p_name.GetLength() - 1);
    }
    else if (p_name.GetLength() > 1 && (p_name[0] == '/' || p_name[0] == '\\')) {
        path = GetModulePath() + p_name;
    }
    else {
        path = GetModulePath() + "\\" + p_name;
    }
    return NormalizePath(path);
}

// Deletes .\log.txt. Declared in grachtenapp.cpp because an extra name
// in meutil.h costs the track and championship menus (docs/COMPILER.md).
// FUNCTION: GRACHTEN 0x00469df0
void MEDeleteLog() // name guessed
{
    DeleteFile(MENormalizeName(".\\log.txt"));
}

// Appends to .\log.txt. name guessed
// FUNCTION: GRACHTEN 0x00469e30
void MEDebugPrint(const char* p_format, ...)
{
    // The exe links one copy of a one-instruction pointer getter (0x0042bc20)
    // that serves both the CString to char* conversion here and
    // CMenuControlHolder::Get; the original calls it for the conversion.
    // The cast to that holder type is ours, name guessed.
    FILE* file = fopen((char*) ((CMenuControlHolder&) MENormalizeName(".\\log.txt")).Get(), "a");
    if (file) {
        va_list args;
        va_start(args, p_format);
        vfprintf(file, p_format, args);
        fclose(file);
    }
}

// FUNCTION: GRACHTEN 0x00469ed0
void MEPrintLastError() // name guessed
{
    LPVOID message;
    FormatMessage(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL,
        GetLastError(),
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPTSTR) &message,
        0,
        NULL
    );
    MEDebugPrint("GetLastError returned: %s", message);
    LocalFree(message);
}

// FUNCTION: GRACHTEN 0x00469f20
bool MEFindOnCD(CString& p_path, CString& p_out)
{
    DWORD drives = GetLogicalDrives(); // name guessed
    for (int i = 0; i < 26; i++) {
        if ((drives >> i) & 1) {
            char root[] = "X:\\"; // name guessed
            root[0] = 'A' + i;
            if (GetDriveType(root) == DRIVE_CDROM) {
                CString path = root + p_path; // name guessed
                if (MEFileExists(path)) {
                    p_out = path;
                    return true;
                }
            }
        }
    }
    p_out = "";
    return false;
}

// A colour constant (red 0x7a, green 0xa1, blue 0xb3) of the file that holds
// 0x00477510; the material code at 0x00475fc0 reads it. Name not known.
// GLOBAL: GRACHTEN 0x00522d50
MEColor g_colorKey(0x7a, 0xa1, 0xb3);

// The text of a DirectDraw or Direct3D error code, for the debug output of
// the drivers (MED3D, MEDX5). NULL for DD_OK. name guessed
// FUNCTION: GRACHTEN 0x004af0f0
const char* MEGetDirectXErrorText(HRESULT p_result)
{
    const char* text = NULL; // name guessed
    switch (p_result) {
    case DD_OK:
        break;
    case DDERR_NOTINITIALIZED:
        text = "An attempt was made to call an interface method of a DirectDraw object created by CoCreateInstance before the object was initialized.";
        break;
    case DDERR_GENERIC:
        text = "There is an undefined error condition.";
        break;
    case DDERR_UNSUPPORTED:
        text = "The operation is not supported.";
        break;
    case DDERR_OUTOFMEMORY:
        text = "DirectDraw does not have enough memory to perform the operation.";
        break;
    case DDERR_ALREADYINITIALIZED:
        text = "The object has already been initialized.";
        break;
    case DDERR_INVALIDPARAMS:
        text = "One or more of the parameters passed to the method are incorrect.";
        break;
    case DDERR_CANNOTATTACHSURFACE:
        text = "A surface cannot be attached to another requested surface.";
        break;
    case DDERR_CANNOTDETACHSURFACE:
        text = "A surface cannot be detached from another requested surface.";
        break;
    case DDERR_CURRENTLYNOTAVAIL:
        text = "No support is currently available.";
        break;
    case DDERR_EXCEPTION:
        text = "An exception was encountered while performing the requested operation.";
        break;
    case DDERR_HEIGHTALIGN:
        text = "The height of the provided rectangle is not a multiple of the required alignment.";
        break;
    case DDERR_INCOMPATIBLEPRIMARY:
        text = "The primary surface creation request does not match with the existing primary surface.";
        break;
    case DDERR_INVALIDCAPS:
        text = "One or more of the capability bits passed to the callback function are incorrect.";
        break;
    case DDERR_INVALIDCLIPLIST:
        text = "DirectDraw does not support the provided clip list.";
        break;
    case DDERR_INVALIDMODE:
        text = "DirectDraw does not support the requested mode.";
        break;
    case DDERR_INVALIDOBJECT:
        text = "DirectDraw received a pointer that was an invalid DirectDraw object.";
        break;
    case DDERR_INVALIDPIXELFORMAT:
        text = "The pixel format was invalid as specified.";
        break;
    case DDERR_INVALIDRECT:
        text = "The provided rectangle was invalid.";
        break;
    case DDERR_LOCKEDSURFACES:
        text = "One or more surfaces are locked, causing the failure of the requested operation.";
        break;
    case DDERR_NO3D:
        text = "No 3D hardware or emulation is present.";
        break;
    case DDERR_NOALPHAHW:
        text = "No alpha acceleration hardware is present or available, causing the failure of the requested operation.";
        break;
    case DDERR_NOCLIPLIST:
        text = "No clip list is available.";
        break;
    case DDERR_NOCOLORCONVHW:
        text = "The operation cannot be carried out because no color-conversion hardware is present or available.";
        break;
    case DDERR_NOCOLORKEY:
        text = "The surface does not currently have a color key.";
        break;
    case DDERR_NOCOOPERATIVELEVELSET:
        text = "A create function is called without the IDirectDraw2::SetCooperativeLevel method being called.";
        break;
    case DDERR_NOCOLORKEYHW:
        text = "The operation cannot be carried out because there is no hardware support for the destination color key.";
        break;
    case DDERR_COLORKEYNOTSET:
        text = "No source color key is specified for this operation.";
        break;
    case DDERR_NODIRECTDRAWSUPPORT:
        text = "DirectDraw support is not possible with the current display driver.";
        break;
    case DDERR_NOEXCLUSIVEMODE:
        text = "The operation requires the application to have exclusive mode, but the application does not have exclusive mode.";
        break;
    case DDERR_NOFLIPHW:
        text = "Flipping visible surfaces is not supported.";
        break;
    case DDERR_NOGDI:
        text = "No GDI is present.";
        break;
    case DDERR_NOMIRRORHW:
        text = "The operation cannot be carried out because no mirroring hardware is present or available.";
        break;
    case DDERR_NOOVERLAYHW:
        text = "The operation cannot be carried out because no overlay hardware is present or available.";
        break;
    case DDERR_NORASTEROPHW:
        text = "The operation cannot be carried out because no appropriate raster operation hardware is present or available.";
        break;
    case DDERR_NOROTATIONHW:
        text = "The operation cannot be carried out because no rotation hardware is present or available.";
        break;
    case DDERR_NOSTRETCHHW:
        text = "The operation cannot be carried out because there is no hardware support for stretching.";
        break;
    case DDERR_NOT4BITCOLOR:
        text = "The DirectDrawSurface object is not using a 4-bit color palette and the requested operation requires a 4-bit color palette.";
        break;
    case DDERR_NOT4BITCOLORINDEX:
        text = "The DirectDrawSurface object is not using a 4-bit color index palette and the requested operation requires a 4-bit color index palette.";
        break;
    case DDERR_NOT8BITCOLOR:
        text = "The DirectDrawSurface object is not using an 8-bit color palette and the requested operation requires an 8-bit color palette.";
        break;
    case DDERR_NOTEXTUREHW:
        text = "The operation cannot be carried out because no texture-mapping hardware is present or available.";
        break;
    case DDERR_NOTFOUND:
        text = "The requested item was not found.";
        break;
    case DDERR_NOVSYNCHW:
        text = "The operation cannot be carried out because there is no hardware support for vertical blank synchronized operations.";
        break;
    case DDERR_NOZBUFFERHW:
        text = "The operation to create a z-buffer in display memory or to perform a blit using a z-buffer cannot be carried out because there is no hardware support for z-buffers.";
        break;
    case DDERR_NOZOVERLAYHW:
        text = "The overlay surfaces cannot be z-layered based on the z-order because the hardware does not support z-ordering of overlays.";
        break;
    case DDERR_OUTOFCAPS:
        text = "The hardware needed for the requested operation has already been allocated.";
        break;
    case DDERR_OUTOFVIDEOMEMORY:
        text = "DirectDraw does not have enough display memory to perform the operation.";
        break;
    case DDERR_OVERLAYCANTCLIP:
        text = "The hardware does not support clipped overlays.";
        break;
    case DDERR_OVERLAYCOLORKEYONLYONEACTIVE:
        text = "An attempt was made to have more than one color key active on an overlay.";
        break;
    case DDERR_PALETTEBUSY:
        text = "Access to this palette is refused because the palette is locked by another thread.";
        break;
    case DDERR_SURFACEALREADYATTACHED:
        text = "An attempt was made to attach a surface to another surface to which it is already attached.";
        break;
    case DDERR_SURFACEALREADYDEPENDENT:
        text = "An attempt was made to make a surface a dependency of another surface to which it is already dependent.";
        break;
    case DDERR_CANTLOCKSURFACE:
        text = "Access to this surface is refused because an attempt was made to lock the primary surface without DCI support.";
        break;
    case DDERR_CLIPPERISUSINGHWND:
        text = "An attempt was made to set a clip list for a DirectDrawClipper object that is already monitoring a window handle.";
        break;
    case DDERR_DIRECTDRAWALREADYCREATED:
        text = "A DirectDraw object representing this driver has already been created for this process.";
        break;
    case DDERR_HWNDALREADYSET:
        text = "The DirectDraw cooperative level window handle has already been set. It cannot be reset while the process has surfaces or palettes created.";
        break;
    case DDERR_HWNDSUBCLASSED:
        text = "DirectDraw is prevented from restoring state because the DirectDraw cooperative level window handle has been subclassed.";
        break;
    case DDERR_INVALIDDIRECTDRAWGUID:
        text = "The globally unique identifier (GUID) passed to the DirectDrawCreate function is not a valid DirectDraw driver identifier.";
        break;
    case DDERR_NOCLIPPERATTACHED:
        text = "No DirectDrawClipper object is attached to the surface object.";
        break;
    case DDERR_NODIRECTDRAWHW:
        text = "Hardware-only DirectDraw object creation is not possible; the driver does not support any hardware.";
        break;
    case DDERR_NOEMULATION:
        text = "Software emulation is not available.";
        break;
    case DDERR_NOHWND:
        text = "Clipper notification requires a window handle, or no window handle has been previously set as the cooperative level window handle.";
        break;
    case DDERR_NOPALETTEATTACHED:
        text = "No palette object is attached to this surface.";
        break;
    case DDERR_PRIMARYSURFACEALREADYEXISTS:
        text = "This process has already created a primary surface.";
        break;
    case DDERR_REGIONTOOSMALL:
        text = "The region passed to the IDirectDrawClipper::GetClipList method is too small.";
        break;
    case DDERR_SURFACEBUSY:
        text = "Access to the surface is refused because the surface is locked by another thread.";
        break;
    case DDERR_SURFACEISOBSCURED:
        text = "Access to the surface is refused because the surface is obscured.";
        break;
    case DDERR_SURFACELOST:
        text = "Access to the surface is refused because the surface memory is gone. The DirectDrawSurface object representing this surface should have the IDirectDrawSurface2::Restore method called on it.";
        break;
    case DDERR_SURFACENOTATTACHED:
        text = "The requested surface is not attached.";
        break;
    case DDERR_TOOBIGHEIGHT:
        text = "The height requested by DirectDraw is too large.";
        break;
    case DDERR_TOOBIGSIZE:
        text = "The size requested by DirectDraw is too large. However, the individual height and width are OK.";
        break;
    case DDERR_TOOBIGWIDTH:
        text = "The width requested by DirectDraw is too large.";
        break;
    case DDERR_UNSUPPORTEDFORMAT:
        text = "The FourCC format requested is not supported by DirectDraw.";
        break;
    case DDERR_UNSUPPORTEDMASK:
        text = "The bitmask in the pixel format requested is not supported by DirectDraw.";
        break;
    case DDERR_VERTICALBLANKINPROGRESS:
        text = "A vertical blank is in progress.";
        break;
    case DDERR_WASSTILLDRAWING:
        text = "The previous blit operation that is transferring information to or from this surface is incomplete.";
        break;
    case DDERR_XALIGN:
        text = "The provided rectangle was not horizontally aligned on a required boundary.";
        break;
    case DDERR_NOPALETTEHW:
        text = "There is no hardware support for 16- or 256-color palettes.";
        break;
    case DDERR_BLTFASTCANTCLIP:
        text = "A DirectDrawClipper object is attached to a source surface that has passed into a call to the IDirectDrawSurface2::BltFast method.";
        break;
    case DDERR_CANTCREATEDC:
        text = "Windows cannot create any more device contexts (DCs).";
        break;
    case DDERR_CANTDUPLICATE:
        text = "Primary and 3D surfaces, or surfaces that are implicitly created, cannot be duplicated.";
        break;
    case DDERR_DCALREADYCREATED:
        text = "A device context (DC) has already been returned for this surface. Only one DC can be retrieved for each surface.";
        break;
    case DDERR_EXCLUSIVEMODEALREADYSET:
        text = "An attempt was made to set the cooperative level when it was already set to exclusive.";
        break;
    case DDERR_IMPLICITLYCREATED:
        text = "The surface cannot be restored because it is an implicitly created surface.";
        break;
    case DDERR_INVALIDPOSITION:
        text = "The position of the overlay on the destination is no longer legal.";
        break;
    case DDERR_INVALIDSURFACETYPE:
        text = "The requested operation could not be performed because the surface was of the wrong type.";
        break;
    case DDERR_NOBLTHW:
        text = "No blitter hardware is present.";
        break;
    case DDERR_NODC:
        text = "No DC has ever been created for this surface.";
        break;
    case DDERR_NODDROPSHW:
        text = "No DirectDraw raster operation (ROP) hardware is available.";
        break;
    case DDERR_NOMIPMAPHW:
        text = "The operation cannot be carried out because no mipmap texture mapping hardware is present or available.";
        break;
    case DDERR_NOOVERLAYDEST:
        text = "The IDirectDrawSurface2::GetOverlayPosition method is called on an overlay that the IDirectDrawSurface2::UpdateOverlay method has not been called on to establish a destination.";
        break;
    case DDERR_NOTAOVERLAYSURFACE:
        text = "An overlay component is called for a non-overlay surface.";
        break;
    case DDERR_NOTFLIPPABLE:
        text = "An attempt has been made to flip a surface that cannot be flipped.";
        break;
    case DDERR_NOTLOCKED:
        text = "An attempt is made to unlock a surface that was not locked.";
        break;
    case DDERR_NOTPALETTIZED:
        text = "The surface being used is not a palette-based surface.";
        break;
    case DDERR_OVERLAYNOTVISIBLE:
        text = "The IDirectDrawSurface2::GetOverlayPosition method is called on a hidden overlay.";
        break;
    case DDERR_UNSUPPORTEDMODE:
        text = "The display is currently in an unsupported mode.";
        break;
    case DDERR_WRONGMODE:
        text = "This surface cannot be restored because it was created in a different mode.";
        break;
    case DDERR_CANTPAGELOCK:
        text = "An attempt to page lock a surface failed. Page lock will not work on a display-memory surface or an emulated primary surface.";
        break;
    case DDERR_NOTPAGELOCKED:
        text = "An attempt is made to page unlock a surface with no outstanding page locks.";
        break;
    case DDERR_CANTPAGEUNLOCK:
        text = "An attempt to page unlock a surface failed. Page unlock will not work on a display-memory surface or an emulated primary surface.";
        break;
    default:
        text = "Unknown DDraw error";
        break;
    }
    return text;
}
