// Functions from the VC6 SP4 runtime libraries (LIBCMT, NAFXCW). They are not decompiled.

// LIBRARY: GRACHTEN 0x004b747f
// __purecall

// LIBRARY: GRACHTEN 0x004b8401
// _toupper

// LIBRARY: GRACHTEN 0x004b85e5
// _srand

// LIBRARY: GRACHTEN 0x004b929e
// __chdir

// LIBRARY: GRACHTEN 0x004b942b
// _time

// LIBRARY: GRACHTEN 0x004b9790
// __strupr

// LIBRARY: GRACHTEN 0x004b85f2
// _rand

// LIBRARY: GRACHTEN 0x004b7ea8
// __ftol

// LIBRARY: GRACHTEN 0x004b80aa
// __CIfmod

// LIBRARY: GRACHTEN 0x004b8b60
// __CIpow

// LIBRARY: GRACHTEN 0x004b8a90
// __CIacos

// LIBRARY: GRACHTEN 0x004b9360
// __CIasin

// LIBRARY: GRACHTEN 0x004b6f77
// _atexit

// LIBRARY: GRACHTEN 0x004b8070
// __chkstk

// LIBRARY: GRACHTEN 0x004b75a8
// _fclose

// LIBRARY: GRACHTEN 0x004b9082
// _fopen

// LIBRARY: GRACHTEN 0x004b9324
// _vfprintf

// LIBRARY: GRACHTEN 0x004b99b1
// _fgets

// The game info file is read through these two: CGameInfoParams' byte at 0x0c
// picks the binary (fread) or the text (fscanf "%g") reader.
// LIBRARY: GRACHTEN 0x004b9095
// _fread

// LIBRARY: GRACHTEN 0x004b91ac
// _fscanf

// Close() of the game info file walks a text chunk character by character
// (fgetc) and jumps over a binary one (fseek).
// LIBRARY: GRACHTEN 0x004b7ad5
// _fgetc

// LIBRARY: GRACHTEN 0x004b7bbf
// _fseek

// LIBRARY: GRACHTEN 0x004b994f
// _atoi

// LIBRARY: GRACHTEN 0x004b995a
// _atof

// LIBRARY: GRACHTEN 0x004b6e4a
// __mbscmp

// LIBRARY: GRACHTEN 0x004da11a
// ?WindowProc@CWnd@@MAEJIIJ@Z

// LIBRARY: GRACHTEN 0x004d711d
// ??0CString@@QAE@PBD@Z

// LIBRARY: GRACHTEN 0x004d6e24
// ??0CString@@QAE@ABV0@@Z

// MFC's TRY/CATCH and CFile, which MEFile's constructor uses.

// LIBRARY: GRACHTEN 0x004dbbcc
// ??0AFX_EXCEPTION_LINK@@QAE@XZ

// The game's own copy of the inline destructor in afx.h; MEFile's constructor
// (engine/mefile.cpp) uses it.
// LIBRARY: GRACHTEN 0x00488920
// ??1AFX_EXCEPTION_LINK@@QAE@XZ

// LIBRARY: GRACHTEN 0x004dbc0a
// ?AfxTryCleanup@@YGXXZ

// LIBRARY: GRACHTEN 0x004dbc63
// ??0CFile@@QAE@PBDI@Z

// LIBRARY: GRACHTEN 0x004d72b7
// ??H@YG?AVCString@@ABV0@PBD@Z

// LIBRARY: GRACHTEN 0x004d7251
// ??H@YG?AVCString@@ABV0@0@Z

// LIBRARY: GRACHTEN 0x004d7213
// ?ConcatCopy@CString@@IAEXHPBDH0@Z

// LIBRARY: GRACHTEN 0x004d732b
// ??H@YG?AVCString@@PBDABV0@@Z

// LIBRARY: GRACHTEN 0x004d75d5
// ??3@YAXPAX@Z

// LIBRARY: GRACHTEN 0x004b88d2
// _free

// LIBRARY: GRACHTEN 0x004d75ac
// ??2@YAPAXI@Z

// LIBRARY: GRACHTEN 0x004d70af
// ??1CString@@QAE@XZ

// LIBRARY: GRACHTEN 0x004da8ef
// ?MessageBoxA@CWnd@@QAEHPBD0I@Z

// CWnd::ShowWindow of WINOCC.CPP (the copy that goes through m_pCtrlSite);
// reccmp has no name for 0x004d8cd9 and prints <OFFSETn> without this claim.
// LIBRARY: GRACHTEN 0x004d8cd9
// ?ShowWindow@CWnd@@QAEHH@Z

// CString's conversion to LPCTSTR (??BCString@@QBEPBDXZ, from AFX.INL) is
// called out of line at 0x0042bc20 when the CString is a return value. The
// linker keeps one copy for it and CMenuControlHolder::Get, which are the same
// instruction; it is annotated there, as one address can only have one name.

// The inline from AFX.INL, kept once because the array constructors take its
// address (CGame's constructor is the first).
// LIBRARY: GRACHTEN 0x004815c0
// ??0CString@@QAE@XZ

// `eh vector constructor iterator'
// LIBRARY: GRACHTEN 0x004b82a1
// ??_L@YGXPAXIHP6EX0@Z1@Z

// `eh vector destructor iterator'
// LIBRARY: GRACHTEN 0x004b8323
// ??_M@YGXPAXIHP6EX0@Z@Z

// LIBRARY: GRACHTEN 0x004d6128
// ?Format@CString@@QAAXPBDZZ

// LIBRARY: GRACHTEN 0x004d5da2
// ?Find@CString@@QBEHPBD@Z

// CString::Find(char), which passes 0 on to Find(char, int). CShutterControl's
// constructor splits its texts at the '#'.
// LIBRARY: GRACHTEN 0x004d7510
// ?Find@CString@@QBEHD@Z

// LIBRARY: GRACHTEN 0x004d751e
// ?Find@CString@@QBEHDH@Z

// The MBCS strchr that CString::Find(char, int) calls.
// LIBRARY: GRACHTEN 0x004ba013
// __mbschr

// The prolog of functions with an exception frame, such as CString::Right.
// LIBRARY: GRACHTEN 0x004b9ff4
// __EH_prolog

// CString::Right(int), out of line in nafxcw.
// LIBRARY: GRACHTEN 0x004d5cae
// ?Right@CString@@QBE?AV1@H@Z

// CString::Left(int), out of line in nafxcw. CGrachtenApp's profile picker
// cuts the name to fifteen characters; without this claim the original's call
// prints <OFFSET3>.
// LIBRARY: GRACHTEN 0x004d5d2a
// ?Left@CString@@QBE?AV1@H@Z

// The case insensitive compare CGrachtenApp's profile picker uses for the
// names: _stricmp, which the library also has as _strcmpi. _mbsicmp falls back
// to it without a multibyte code page.
// LIBRARY: GRACHTEN 0x004b96c0
// __strcmpi

// The multibyte one that CString::CompareNoCase (AFX.INL) calls; it takes the
// multibyte lock first.
// LIBRARY: GRACHTEN 0x004b7ecf
// __mbsicmp

// LIBRARY: GRACHTEN 0x004d5ddb
// ?FormatV@CString@@QAEXPBDPAD@Z

// CString::operator+=(char) from AFX.INL; the linker keeps one copy for every
// file that appends a character.
// LIBRARY: GRACHTEN 0x004d7425
// ??YCString@@QAEABV0@D@Z

// LIBRARY: GRACHTEN 0x004d7452
// ?GetBuffer@CString@@QAEPADH@Z

// LIBRARY: GRACHTEN 0x004d74a1
// ?ReleaseBuffer@CString@@QAEXH@Z

// LIBRARY: GRACHTEN 0x004d74c9
// ?GetBufferSetLength@CString@@QAEPADH@Z

// ReadParamToken removes the escape before a quote. For binary strings it
// fills a CString with spaces and locks its buffer while reading the bytes.
// LIBRARY: GRACHTEN 0x004d5a82
// ??0CString@@QAE@DH@Z

// LIBRARY: GRACHTEN 0x004d5ab6
// ?Delete@CString@@QAEHHH@Z

// LIBRARY: GRACHTEN 0x004d74e9
// ?LockBuffer@CString@@QAEPADXZ

// LIBRARY: GRACHTEN 0x004d74fb
// ?UnlockBuffer@CString@@QAEXXZ

// LIBRARY: GRACHTEN 0x004ba2c8
// __mbsinc

// LIBRARY: GRACHTEN 0x004ba59a
// __ismbcdigit

// LIBRARY: GRACHTEN 0x004ba4ab
// __mbsnbcmp

// LIBRARY: GRACHTEN 0x004b9fd5
// _wcslen

// LIBRARY: GRACHTEN 0x004ba430
// _strlen

// LIBRARY: GRACHTEN 0x004ba3c7
// _vsprintf

// LIBRARY: GRACHTEN 0x004b920d
// _sprintf

// LIBRARY: GRACHTEN 0x004b9b1e
// _printf

// LIBRARY: GRACHTEN 0x004b7b06
// _ungetc

// LIBRARY: GRACHTEN 0x004b8ece
// _ftell

// LIBRARY: GRACHTEN 0x004b9a20
// _strncpy

// LIBRARY: GRACHTEN 0x004b9b5f
// __putenv

// LIBRARY: GRACHTEN 0x004b8198
// __CxxThrowException@8

// MEParticleSystem::VTable0x08 calls it.
// LIBRARY: GRACHTEN 0x004b81d2
// _floor

// CWinApp::~CWinApp; the MFC build inlines the CObject part, so the
// original copy at 0x004e052f does not match our nafxcw.lib one.
// LIBRARY: GRACHTEN 0x004e052f
// ??1CWinApp@@UAE@XZ

// CWinApp::CWinApp(LPCTSTR); named so that the call in CGrachtenApp's
// constructor (0x00404f30) pairs. Our nafxcw.lib copy differs, so the
// LIBRARY line only gives the name.
// LIBRARY: GRACHTEN 0x004e03e5
// ??0CWinApp@@QAE@PBD@Z

// LIBRARY: GRACHTEN 0x004d719c
// ??4CString@@QAEABV0@ABV0@@Z

// CString::operator+=(LPCSTR), out of line in nafxcw. CEditControl's key
// handler appends the ToAscii character through it; without this claim the
// original's call prints <OFFSETn>.
// LIBRARY: GRACHTEN 0x004d73fe
// ??YCString@@QAEABV0@PBD@Z

// CString::operator+=(CString const&), out of line in nafxcw: it reads the
// argument's data pointer and length and calls ConcatInPlace (0x004d739f).
// LIBRARY: GRACHTEN 0x004d743a
// ??YCString@@QAEABV0@ABV0@@Z

// LIBRARY: GRACHTEN 0x004d71ec
// ??4CString@@QAEABV0@PBD@Z

// CWaitCursor's constructor and destructor call these on AfxGetApp().
// LIBRARY: GRACHTEN 0x004d7fe8
// ?BeginWaitCursor@CCmdTarget@@QAEXXZ

// LIBRARY: GRACHTEN 0x004d7ffd
// ?EndWaitCursor@CCmdTarget@@QAEXXZ

// CWaitCursor's destructor is inline in afxwin.h; the exe's copy sits among
// the audio dialog's code (engine/meaudiodialog.cpp uses it).
// LIBRARY: GRACHTEN 0x0049ecc0
// ??1CWaitCursor@@QAE@XZ

// CString::MakeUpper: its _mbsupr maps with LCMAP_UPPERCASE (0x004ba0aa).
// The game has no MakeLower.
// LIBRARY: GRACHTEN 0x004d754b
// ?MakeUpper@CString@@QAEXXZ

// LIBRARY: GRACHTEN 0x004d5b0e
// ?Replace@CString@@QAEHDD@Z

// LIBRARY: GRACHTEN 0x004d5b4b
// ?Replace@CString@@QAEHPBD0@Z

// LIBRARY: GRACHTEN 0x004b706b
// ___RTDynamicCast

// LIBRARY: GRACHTEN 0x004de3c3
// ??1CFrameWnd@@UAE@XZ

// LIBRARY: GRACHTEN 0x004dee09
// ?OnClose@CFrameWnd@@IAEXXZ

// LIBRARY: GRACHTEN 0x004dd891
// ??0CBrush@@QAE@K@Z

// LIBRARY: GRACHTEN 0x004dd841
// ??0CPen@@QAE@HHK@Z

// LIBRARY: GRACHTEN 0x004dd82b
// ?DeleteObject@CGdiObject@@QAEHXZ

// The game's own copies of the inline GDI object destructors.
// LIBRARY: GRACHTEN 0x0047adc0
// ??_GCGdiObject@@UAEPAXI@Z

// LIBRARY: GRACHTEN 0x0047ade0
// ??1CGdiObject@@UAE@XZ

// LIBRARY: GRACHTEN 0x0047ae20
// ??1CBrush@@UAE@XZ

// The game's copy of the CPen destructor; CPen's vtable slot 1 (0x004b662e)
// calls it, and it is the same shape as the two above.
// LIBRARY: GRACHTEN 0x004a5240
// ??1CPen@@UAE@XZ

// VTABLE: GRACHTEN 0x004ee56c
// class CGdiObject

// The MFC empty-string pointer that CString's default constructor stores.

// GLOBAL: GRACHTEN 0x0051b1cc
// _afxPchNil

// CString::UnlockBuffer checks for the shared empty string's data header.
// GLOBAL: GRACHTEN 0x0051b1d0
// _afxDataNil

// The static null character returned by basic_string::c_str for an empty
// string. The empty literal at 0x00520028 lives separately in .bss.

// GLOBAL: GRACHTEN 0x004ecba4
// ?_C@?1??_Nullstr@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@CAPBDXZ@4DB

// The all-zero GUID from uuid.lib.

// GLOBAL: GRACHTEN 0x004f22a8
// GUID_NULL

// The throw information for a thrown string (char *).

// GLOBAL: GRACHTEN 0x004fff58
// _TI2PAD

// The table of C++ start-up functions (the constructors of global objects),
// which _initterm calls before WinMain. reccmp needs its bounds to pair up
// those functions.

// MFC's dialog and control functions that the game's set-up dialogs
// (CAdvancedDlg, CDetailDlg, CTroubleDlg) call.

// LIBRARY: GRACHTEN 0x004d867a
// ??0CDialog@@QAE@IPAVCWnd@@@Z

// The implicit destructor of the dialog classes that add nothing to CDialog's.
// The linker folded the copies; this one sits with the level editor's code,
// which uses CFileDialog and CColorDialog; CCommonDialog is their base.
// LIBRARY: GRACHTEN 0x0042bb90
// ??1CCommonDialog@@UAE@XZ

// LIBRARY: GRACHTEN 0x004d840d
// ??1CDialog@@UAE@XZ

// LIBRARY: GRACHTEN 0x004d872f
// ?DoModal@CDialog@@UAEHXZ

// The colour dialog the level editor opens (CLevelEditor::PickColor).

// LIBRARY: GRACHTEN 0x004d65c4
// ??0CColorDialog@@QAE@KKPAVCWnd@@@Z

// LIBRARY: GRACHTEN 0x004d6670
// ?DoModal@CColorDialog@@UAEHXZ

// The file dialog the level editor opens (CLevelEditor::BrowseFile).

// LIBRARY: GRACHTEN 0x004d613b
// ??0CFileDialog@@QAE@HPBD0K0PAVCWnd@@@Z

// LIBRARY: GRACHTEN 0x004d629d
// ?DoModal@CFileDialog@@UAEHXZ

// LIBRARY: GRACHTEN 0x004d6378
// ?GetPathName@CFileDialog@@QBE?AVCString@@XZ

// CFileDialog's implicit destructor, emitted where the level editor uses the
// dialog: the filter CString, then CDialog's destructor.
// TEMPLATE: GRACHTEN 0x00428000
// ??1CFileDialog@@UAE@XZ

// LIBRARY: GRACHTEN 0x004d89b4
// ?OnInitDialog@CDialog@@UAEHXZ

// LIBRARY: GRACHTEN 0x004d8a19
// ?OnOK@CDialog@@MAEXXZ

// LIBRARY: GRACHTEN 0x004d8a32
// ?OnCancel@CDialog@@MAEXXZ

// LIBRARY: GRACHTEN 0x004d8ecd
// ??0CWnd@@QAE@XZ

// LIBRARY: GRACHTEN 0x004d8c22
// ?SetWindowTextA@CWnd@@QAEXPBD@Z

// LIBRARY: GRACHTEN 0x004d8d1b
// ?EnableWindow@CWnd@@QAEHH@Z

// LIBRARY: GRACHTEN 0x004ddf1c
// ?DDX_Control@@YGXPAVCDataExchange@@HAAVCWnd@@@Z

// LIBRARY: GRACHTEN 0x004de165
// ??1CButton@@UAE@XZ

// LIBRARY: GRACHTEN 0x004de12d
// ??1CStatic@@UAE@XZ

// LIBRARY: GRACHTEN 0x004de1cb
// ??1CComboBox@@UAE@XZ

// The control classes of the set-up dialogs. VC6 writes their vtables and
// deleting destructors into each file that constructs them; the linker kept
// the copies from the game's dialog code, which is why the deleting
// destructors count as game functions.

// CWnd's inline virtuals from AFXWIN2.INL (::EnableWindow(m_hWnd, FALSE) and
// TRUE), kept once for the three control vtables below.

// FUNCTION: GRACHTEN 0x00461150
// CWnd::BeginModalState

// FUNCTION: GRACHTEN 0x00461160
// CWnd::EndModalState

// VTABLE: GRACHTEN 0x004eddc0
// class CButton

// FUNCTION: GRACHTEN 0x00461170
// CButton::`scalar deleting destructor'

// VTABLE: GRACHTEN 0x004ee044
// class CStatic

// FUNCTION: GRACHTEN 0x00461900
// CStatic::`scalar deleting destructor'

// VTABLE: GRACHTEN 0x004edf78
// class CComboBox

// FUNCTION: GRACHTEN 0x00461920
// CComboBox::`scalar deleting destructor'

// GLOBAL: GRACHTEN 0x00506000
// ___xc_a

// GLOBAL: GRACHTEN 0x00509e78
// ___xc_z

// LIBRARY: GRACHTEN 0x004de2e5
// ??0CFrameWnd@@QAE@XZ

// LIBRARY: GRACHTEN 0x004d9ef8
// ?AfxRegisterWndClass@@YGPBDIPAUHICON__@@PAUHBRUSH__@@0@Z

// LIBRARY: GRACHTEN 0x004d9815
// ?CreateEx@CWnd@@QAEHKPBD0KABUtagRECT@@PAV1@IPAX@Z

// LIBRARY: GRACHTEN 0x004e0d6c
// ?AfxGetModuleState@@YGPAVAFX_MODULE_STATE@@XZ

// LIBRARY: GRACHTEN 0x004d8c49
// ?MoveWindow@CWnd@@QAEXHHHHH@Z

// SYNTHETIC: GRACHTEN 0x0043ad90
// ??_H@YGXPAXIHP6EX0@Z@Z

// The constructor and destructor of std::ios_base::Init, which the static
// _Ios_init object of <iostream> calls: the constructor initialises the
// standard streams the first time, the destructor flushes them at exit when
// the last object goes away. ids_0046e5c0.cpp includes that header; the
// game's own copy of it is at 0x00522949.
// LIBRARY: GRACHTEN 0x004cb132
// ??0Init@ios_base@std@@QAE@XZ

// LIBRARY: GRACHTEN 0x004cb2b1
// ??1Init@ios_base@std@@QAE@XZ

// The companion std::_Wios_init sets up and flushes the wide streams.
// LIBRARY: GRACHTEN 0x004cb677
// ??0_Winit@std@@QAE@XZ

// LIBRARY: GRACHTEN 0x004cb7f8
// ??1_Winit@std@@QAE@XZ

// LIBRARY: GRACHTEN 0x004c9530
// ?clear@ios_base@std@@QAEXH_N@Z

// LIBRARY: GRACHTEN 0x004cafc2
// ?uncaught_exception@std@@YA_NXZ

// VC6's iostream and locale code. The game's streams are VC6 SP4's own
// (<ostream>, <xlocale>): the functions in the game's range are inline or
// template code compiled into the game's objects, the rest is LIBCMT/LIBCP.

// basic_streambuf's _Init: aims the six buffer pointers at the object's own
// _Gbeg/_Gnext/_Gcnt/_Pbeg/_Pnext/_Pcnt members and zeroes them. The
// CSbInitHolder in gameinfo.cpp takes its address to keep this copy in the
// build; a filebuf-shaped stream constructor calls it.
// TEMPLATE: GRACHTEN 0x00409b10
// ?_Init@?$basic_streambuf@DU?$char_traits@D@std@@@std@@IAEXXZ

// basic_filebuf's close: closes the file with fclose, then runs _Init(0,
// _Closefl) (the streambuf _Init above inlined into it) and returns this or
// 0. The CSbCloseHolder in gameinfo.cpp takes its address to keep this copy
// in the build; the game's stream destructors call it.
// TEMPLATE: GRACHTEN 0x00409b70
// ?close@?$basic_filebuf@DU?$char_traits@D@std@@@std@@QAEPAV12@XZ

// The _Stinit static local of basic_filebuf::_Init that close() above loads
// into _State and _State0; our build names the same variable by its decorated
// name, which is how reccmp pairs the two loads.
// GLOBAL: GRACHTEN 0x00527834
// ?_Stinit@?1??_Init@?$basic_filebuf@DU?$char_traits@D@std@@@std@@IAEXPAU_iobuf@@W4_Initfl@23@@Z@4HA

// The guard of std::ctype<unsigned short>::id's initializer (<xlocale>): every
// source file that includes the locale headers emits a 32-byte initializer
// that sets bit 0 and registers the empty destructor with atexit.
// GLOBAL: GRACHTEN 0x00527838
// ??_B?1???id@?$ctype@G@std@@$D@@9@51

// The guards for the other locale facet ids in <xlocale>.
// GLOBAL: GRACHTEN 0x0052782d
// ??_B?1???id@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@$D@@9@51

// GLOBAL: GRACHTEN 0x0052782e
// ??_B?1???id@?$numpunct@D@std@@$D@@9@51

// GLOBAL: GRACHTEN 0x0052782f
// ??_B?1???id@?$codecvt@DDH@std@@$D@@9@51

// GLOBAL: GRACHTEN 0x00527854
// ??_B?1???id@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@$D@@9@51

// TEMPLATE: GRACHTEN 0x0040b040
// ?_Decref@facet@locale@std@@QAEPAV123@XZ

// The default locale constructor: _Init, then _Global->_Incref under a lock.
// TEMPLATE: GRACHTEN 0x0040b080
// ??0locale@std@@QAE@XZ

// std::locale's destructor: if (_Ptr != 0) delete _Ptr->_Decref();. The
// locale local of FUN_0040b080_holder in gameinfo.cpp emits it; the exe's
// stream destructors and the CRT's locale code call it.
// TEMPLATE: GRACHTEN 0x0040b0d0
// ??1locale@std@@QAE@XZ

// locale::_Init, the out-of-line half of the constructor above.
// LIBRARY: GRACHTEN 0x004c9c23
// ?_Init@locale@std@@CAPAV_Locimp@12@XZ

// facet::_Incref, which the constructor's _Global->_Incref() call compiles
// to out of line in some of our objects.
// TEMPLATE: GRACHTEN 0x0043aa30
// ?_Incref@facet@locale@std@@QAEXXZ

// GLOBAL: GRACHTEN 0x00527304
// std::locale::_Locimp::_Global

// TEMPLATE: GRACHTEN 0x0043aa00
// ??Bid@locale@std@@QAEIXZ

// TEMPLATE: GRACHTEN 0x0043ad10
// ?getloc@ios_base@std@@QBE?AVlocale@2@XZ

// TEMPLATE: GRACHTEN 0x00467920
// ?flush@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAEAAV12@XZ

// TEMPLATE: GRACHTEN 0x00467980
// ?init@?$basic_ios@DU?$char_traits@D@std@@@std@@IAEXPAV?$basic_streambuf@DU?$char_traits@D@std@@@2@_N@Z

// basic_ostream's sentry destructor: if (!uncaught_exception()) the stream's
// osfx(), whose unitbuf test and flush's body the compiler inlines into it.
// TEMPLATE: GRACHTEN 0x004679d0
// ??1sentry@?$basic_ostream@DU?$char_traits@D@std@@@std@@QAE@XZ

// TEMPLATE: GRACHTEN 0x00468260
// ??0?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@QAE@I@Z

// TEMPLATE: GRACHTEN 0x004693b0
// ?_Save@?$_Tidyfac@V?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@@std@@SAPAV?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@2@PAV32@@Z

// LIBRARY: GRACHTEN 0x004b80ee
// ??0exception@@QAE@ABQBD@Z

// LIBRARY: GRACHTEN 0x004c98d8
// ??0_Lockit@std@@QAE@XZ

// LIBRARY: GRACHTEN 0x004c9974
// ??1_Lockit@std@@QAE@XZ

// LoadText constructs the file stream's virtual base through this call.
// TEMPLATE: GRACHTEN 0x0043e460
// ??0ios_base@std@@IAE@XZ

// VTABLE: GRACHTEN 0x004ed358
// class std::ios_base

// The bridge loader constructs the input stream through this virtual base.
// TEMPLATE: GRACHTEN 0x00434790
// ??0?$basic_ios@DU?$char_traits@D@std@@@std@@IAE@XZ

// The ios_base destructor; the basic_ios destructor at 0x00409980 jumps to it.
// LIBRARY: GRACHTEN 0x004c979e
// ??1ios_base@std@@UAE@XZ

// FUNCTION: GRACHTEN 0x0043e470
// std::ios_base::`scalar deleting destructor'

// basic_ios's destructor: it stores the basic_ios vtable pointer and jumps to
// the ios_base destructor above. The stream destructors reach it.
// TEMPLATE: GRACHTEN 0x00409980
// ??1?$basic_ios@DU?$char_traits@D@std@@@std@@UAE@XZ

// The basic_ios scalar deleting destructor: calls the destructor above, then
// operator delete when the deleting flag is set.
// FUNCTION: GRACHTEN 0x00409990
// std::basic_ios<char,std::char_traits<char> >::`scalar deleting destructor'

// The vtable the basic_ios destructor at 0x00409980 stores.
// VTABLE: GRACHTEN 0x004ec758
// class std::basic_ios<char, struct std::char_traits<char>>

// TEMPLATE: GRACHTEN 0x00408d00
// ??1?$basic_streambuf@DU?$char_traits@D@std@@@std@@UAE@XZ

// TEMPLATE: GRACHTEN 0x0042c5a0
// ?max_size@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEIXZ

// The out-of-line copy CTextBoxLine::operator= (0x00452cc0) calls. The exe's
// STL freezes the string where VC6 SP4's splits it. game/textboxcontrol.cpp
// has the newer one (library/newxstringerase.h), but engine/metextcontrol.cpp
// makes an older copy that comes first in the link: giving it the newer one
// too drops the MEFont pair helpers it inlines erase into.
// TEMPLATE: GRACHTEN 0x00452e20
// ?erase@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@II@Z

// The editor looks for the module path in the selected sky texture path.
// TEMPLATE: GRACHTEN 0x0042c230
// ?find@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QBEIPBDII@Z

// std::string::npos, the constant the game compares string::find results
// against.
// GLOBAL: GRACHTEN 0x004ec7dc
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::npos

// LIBRARY: GRACHTEN 0x004c9b92
// ?_Getfacet@locale@std@@QBEPBVfacet@12@I_N@Z

// LIBRARY: GRACHTEN 0x004c9be8
// ?_Iscloc@locale@std@@QBE_NXZ

// GLOBAL: GRACHTEN 0x00527320
// std::num_put<char,std::ostreambuf_iterator<char,std::char_traits<char> > >::id

// GLOBAL: GRACHTEN 0x00527308
// std::locale::id::_Id_cnt

// GLOBAL: GRACHTEN 0x005225b8
// std::_Tidyfac<std::num_put<char,std::ostreambuf_iterator<char,std::char_traits<char> > > >::_Facsav

// TEMPLATE: GRACHTEN 0x00469430
// ?_Tidy@?$_Tidyfac@V?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@@std@@SAXXZ

// LIBRARY: GRACHTEN 0x004ca3e4
// ??0_Locinfo@std@@QAE@PBD@Z

// LIBRARY: GRACHTEN 0x004ca49d
// ??1_Locinfo@std@@QAE@XZ

// VTABLE: GRACHTEN 0x004ee398
// class std::num_put<char, class std::ostreambuf_iterator<char, struct std::char_traits<char>>>

// Its do_put overloads, in reverse order in the vtable: do_put(const void*)
// at +0x04, do_put(bool) at +0x18.

// TEMPLATE: GRACHTEN 0x004682c0
// ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@D_N@Z

// TEMPLATE: GRACHTEN 0x004685f0
// ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DJ@Z

// TEMPLATE: GRACHTEN 0x00468690
// ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DK@Z

// TEMPLATE: GRACHTEN 0x00468730
// ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DN@Z

// TEMPLATE: GRACHTEN 0x00468810
// ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DO@Z

// TEMPLATE: GRACHTEN 0x004688f0
// ?do_put@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DPBX@Z

// The helpers do_put calls.

// TEMPLATE: GRACHTEN 0x004685a0
// ?sputc@?$basic_streambuf@DU?$char_traits@D@std@@@std@@QAEHD@Z

// TEMPLATE: GRACHTEN 0x00468ab0
// ?_Fput@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@KA?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DPBDII@Z

// TEMPLATE: GRACHTEN 0x00468eb0
// ?_Iput@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@KA?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@AAVios_base@2@DPADI@Z

// TEMPLATE: GRACHTEN 0x00469350
// ??4?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@QAEAAV01@D@Z

// TEMPLATE: GRACHTEN 0x004692d0
// ?_Rep@?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@KA?AV?$ostreambuf_iterator@DU?$char_traits@D@std@@@2@V32@DI@Z

// LIBRARY: GRACHTEN 0x004b9260
// _strcspn

// GLOBAL: GRACHTEN 0x005225b4
// ?_Psave@?1??use_facet@std@@YAABV?$num_put@DV?$ostreambuf_iterator@DU?$char_traits@D@std@@@std@@@2@ABVlocale@2@PBV32@_N@Z@4PBVfacet@42@B

// GLOBAL: GRACHTEN 0x004fae40
// _TI2?AVbad_cast@std@@

// std::locale::facet, the base of the facets: its destructor only puts the
// vtable pointer back; the deleting destructors of num_get, num_put and
// codecvt are folded into one (0x0043a1e0) that calls it.
// TEMPLATE: GRACHTEN 0x00438f20
// ??1facet@locale@std@@UAE@XZ

// FUNCTION: GRACHTEN 0x0043aa80
// std::locale::facet::`scalar deleting destructor'

// VTABLE: GRACHTEN 0x004ed294
// class std::locale::facet

// VTABLE: GRACHTEN 0x004ed29c
// class std::bad_cast

// bad_cast's members, next to its vtable's other users: the destructor, the
// _Doraise slot, the deleting destructor and the copy constructor.
// TEMPLATE: GRACHTEN 0x0043a990
// ??1bad_cast@std@@UAE@XZ

// LIBRARY: GRACHTEN 0x004b8175
// ??1exception@@UAE@XZ

// LIBRARY: GRACHTEN 0x004b812b
// ??0exception@@QAE@ABV0@@Z

// VTABLE: GRACHTEN 0x004f12ac
// class exception

// LIBRARY: GRACHTEN 0x004b80d2
// ??_Eexception@@UAEPAXI@Z

// LIBRARY: GRACHTEN 0x004b818b
// ?what@exception@@UBEPBDXZ

// LIBRARY: GRACHTEN 0x004bef20
// _strcpy

// TEMPLATE: GRACHTEN 0x0043a9a0
// ?_Doraise@bad_cast@std@@MBEXXZ

// TEMPLATE: GRACHTEN 0x0043a9c0
// std::bad_cast::`scalar deleting destructor'

// TEMPLATE: GRACHTEN 0x0043a9e0
// ??0bad_cast@std@@QAE@ABV01@@Z

// The exception members of the game's deque throw. The game's mainmenu.obj
// holds them at 0x00419ab0-0x00419e1f after the menu code. The stack growth
// in engine/me3dstack.cpp throws length_error and emits the same members
// from the headers, so the linker folds away the library's copies.
// std::logic_error::what.
// TEMPLATE: GRACHTEN 0x00419ab0
// ?what@logic_error@std@@UBEPBDXZ

// The _Doraise slots of the two exception vtables.
// TEMPLATE: GRACHTEN 0x00419ac0
// ?_Doraise@logic_error@std@@MBEXXZ

// TEMPLATE: GRACHTEN 0x00419cb0
// ?_Doraise@length_error@std@@MBEXXZ

// The copy constructors the two _Doraise slots call, and the destructor and
// deleting destructor of logic_error's vtable.
// TEMPLATE: GRACHTEN 0x00419950
// ??0logic_error@std@@QAE@ABV01@@Z

// TEMPLATE: GRACHTEN 0x00419ae0
// ??1logic_error@std@@UAE@XZ

// TEMPLATE: GRACHTEN 0x00419b30
// std::logic_error::`scalar deleting destructor'

// Constructs the exception from the deque length error message.
// TEMPLATE: GRACHTEN 0x00419b50
// ??0length_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z

// TEMPLATE: GRACHTEN 0x00419cd0
// ??0length_error@std@@QAE@ABV01@@Z

// The throw information and the vtable the exception code pushes and stores.
// GLOBAL: GRACHTEN 0x004f93b0
// _TI3?AVlength_error@std@@

// GLOBAL: GRACHTEN 0x004f9430
// _TI2?AVlogic_error@std@@

// VTABLE: GRACHTEN 0x004ecbac
// class std::length_error

// VTABLE: GRACHTEN 0x004ecb98
// class std::logic_error

// std::num_get<char> and the helpers its do_get overloads call, instantiated
// by CCanalBounds::LoadText reading ints and floats with operator>>.
// MSVC puts the overloads of one virtual name into the vtable in reverse
// order. do_get(void*&) is at vtable+0x04 and do_get(bool&) at vtable+0x24.

// TEMPLATE: GRACHTEN 0x00436610
// ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAA_N@Z

// TEMPLATE: GRACHTEN 0x00436a00
// ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ID@Z

// TEMPLATE: GRACHTEN 0x00436ad0
// ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAG@Z

// TEMPLATE: GRACHTEN 0x00436f00
// ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAI@Z

// TEMPLATE: GRACHTEN 0x00437330
// ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAJ@Z

// TEMPLATE: GRACHTEN 0x00437740
// ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAK@Z

// TEMPLATE: GRACHTEN 0x00437b50
// ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAM@Z

// TEMPLATE: GRACHTEN 0x00438080
// ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAN@Z

// TEMPLATE: GRACHTEN 0x004385b0
// ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAO@Z

// TEMPLATE: GRACHTEN 0x00438ae0
// ?do_get@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@MBE?AV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@V32@0AAVios_base@2@AAHAAPAX@Z

// TEMPLATE: GRACHTEN 0x00438ee0
// ?sbumpc@?$basic_streambuf@DU?$char_traits@D@std@@@std@@QAEHXZ

// TEMPLATE: GRACHTEN 0x00438f30
// ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@IDABV?$allocator@D@1@@Z

// TEMPLATE: GRACHTEN 0x00439000
// ?_Getifld@?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@CAHPADAAV?$istreambuf_iterator@DU?$char_traits@D@std@@@2@1HABVlocale@2@@Z

// TEMPLATE: GRACHTEN 0x004395a0
// ??D?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@QBEABDXZ

// TEMPLATE: GRACHTEN 0x004395f0
// ?falsename@?$numpunct@D@std@@QBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ

// TEMPLATE: GRACHTEN 0x00439610
// ?truename@?$numpunct@D@std@@QBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ

// TEMPLATE: GRACHTEN 0x00439630
// ?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ID@Z

// TEMPLATE: GRACHTEN 0x004396f0
// ??A?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAADI@Z

// TEMPLATE: GRACHTEN 0x004397a0
// ?_Inc@?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@AAEXXZ

// TEMPLATE: GRACHTEN 0x00439850
// ?grouping@?$numpunct@D@std@@QBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ

// TEMPLATE: GRACHTEN 0x00439870
// ?append@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z

// TEMPLATE: GRACHTEN 0x00439960
// ?use_facet@std@@YAABV?$ctype@D@1@ABVlocale@1@PBV21@_N@Z

// TEMPLATE: GRACHTEN 0x00439b80
// ?use_facet@std@@YAABV?$numpunct@D@1@ABVlocale@1@PBV21@_N@Z

// TEMPLATE: GRACHTEN 0x0043a080
// ?equal@?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@QBE_NABV12@@Z

// TEMPLATE: GRACHTEN 0x0043a200
// ??0?$numpunct@D@std@@QAE@I@Z

// TEMPLATE: GRACHTEN 0x0043a420
// ?_Save@?$_Tidyfac@V?$numpunct@D@std@@@std@@SAPAV?$numpunct@D@2@PAV32@@Z

// The other facets' _Save and _Tidy: the callers tell them apart. num_get's
// _Save (0x0043a3a0) is called by the two operator>> at 0x00434860 and
// 0x00434a70, codecvt's (0x0043a4a0) by basic_filebuf::_Initcvt (0x004357b0).

// TEMPLATE: GRACHTEN 0x0043a320
// ?_Save@?$_Tidyfac@V?$ctype@D@std@@@std@@SAPAV?$ctype@D@2@PAV32@@Z

// TEMPLATE: GRACHTEN 0x0043a3a0
// ?_Save@?$_Tidyfac@V?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@@std@@SAPAV?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@2@PAV32@@Z

// TEMPLATE: GRACHTEN 0x0043a4a0
// ?_Save@?$_Tidyfac@V?$codecvt@DDH@std@@@std@@SAPAV?$codecvt@DDH@2@PAV32@@Z

// TEMPLATE: GRACHTEN 0x0043a5c0
// ?_Tidy@?$_Tidyfac@V?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@@std@@SAXXZ

// TEMPLATE: GRACHTEN 0x0043a700
// ?_Tidy@?$_Tidyfac@V?$codecvt@DDH@std@@@std@@SAXXZ

// GLOBAL: GRACHTEN 0x00520f40
// std::_Tidyfac<std::num_get<char,std::istreambuf_iterator<char,std::char_traits<char> > > >::_Facsav

// GLOBAL: GRACHTEN 0x00520f44
// std::_Tidyfac<std::codecvt<char,char,int> >::_Facsav

// TEMPLATE: GRACHTEN 0x004357b0
// ?_Initcvt@?$basic_filebuf@DU?$char_traits@D@std@@@std@@IAEXXZ

// TEMPLATE: GRACHTEN 0x00434860
// ??5?$basic_istream@DU?$char_traits@D@std@@@std@@QAEAAV01@AAH@Z

// TEMPLATE: GRACHTEN 0x00434a70
// ??5?$basic_istream@DU?$char_traits@D@std@@@std@@QAEAAV01@AAM@Z

// What those two call: the stream prefix, the facets' constructors and ids.

// TEMPLATE: GRACHTEN 0x00434dc0
// ?ipfx@?$basic_istream@DU?$char_traits@D@std@@@std@@QAE_N_N@Z

// TEMPLATE: GRACHTEN 0x00435d60
// ?getloc@?$basic_streambuf@DU?$char_traits@D@std@@@std@@QAE?AVlocale@2@XZ

// TEMPLATE: GRACHTEN 0x00435e40
// ?_Addfac@std@@YA?AVlocale@1@V21@PAV?$codecvt@DDH@1@@Z

// TEMPLATE: GRACHTEN 0x004365b0
// ??0?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@std@@QAE@I@Z

// TEMPLATE: GRACHTEN 0x0043a130
// ??0?$codecvt@DDH@std@@QAE@I@Z

// TEMPLATE: GRACHTEN 0x0043aa60
// ??0locale@std@@QAE@ABV01@@Z

// TEMPLATE: GRACHTEN 0x00434760
// ?setstate@?$basic_ios@DU?$char_traits@D@std@@@std@@QAEXH_N@Z

// TEMPLATE: GRACHTEN 0x0043aad0
// ??0?$ctype@D@std@@QAE@PBF_NI@Z

// LIBRARY: GRACHTEN 0x004c9ec5
// ?_Addfac@locale@std@@QAEAAV12@PAVfacet@12@II@Z

// LIBRARY: GRACHTEN 0x004cade0
// __Getcvt

// GLOBAL: GRACHTEN 0x00520f28
// ?_Psave@?1??use_facet@std@@YAABV?$num_get@DV?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@@2@ABVlocale@2@PBV32@_N@Z@4PBVfacet@42@B

// GLOBAL: GRACHTEN 0x00520f30
// ?_Psave@?1??use_facet@std@@YAABV?$codecvt@DDH@2@ABVlocale@2@PBV32@_N@Z@4PBVfacet@42@B

// GLOBAL: GRACHTEN 0x00527310
// std::codecvt<char,char,int>::id

// GLOBAL: GRACHTEN 0x00527314
// std::num_get<char,std::istreambuf_iterator<char,std::char_traits<char> > >::id

// TEMPLATE: GRACHTEN 0x0043a970
// ??0bad_cast@std@@QAE@PBD@Z

// TEMPLATE: GRACHTEN 0x0043aab0
// ?is@?$ctype@D@std@@QBE_NFD@Z

// The CRT functions num_get calls. __Stof and __Stold are one function
// in the exe (0x004caaea), folded by the linker.

// LIBRARY: GRACHTEN 0x004b8540
// _memchr

// LIBRARY: GRACHTEN 0x004b8614
// _strtol

// LIBRARY: GRACHTEN 0x004b8830
// _strtoul

// LIBRARY: GRACHTEN 0x004b88ba
// __errno

// LIBRARY: GRACHTEN 0x004b88cc
// _localeconv

// LIBRARY: GRACHTEN 0x004caaae
// __Stod

// LIBRARY: GRACHTEN 0x004caaea
// __Stof

// The basic_string, streambuf and facet helpers those call in turn.

// TEMPLATE: GRACHTEN 0x00409c10
// ?_Freeze@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEXXZ

// TEMPLATE: GRACHTEN 0x004194b0
// ??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBDABV?$allocator@D@1@@Z

// TEMPLATE: GRACHTEN 0x00409c90
// ?_Grow@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAE_NI_N@Z

// TEMPLATE: GRACHTEN 0x00409ea0
// ?_Copy@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEXI@Z

// TEMPLATE: GRACHTEN 0x00417380
// ?_Eos@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AAEXI@Z

// TEMPLATE: GRACHTEN 0x00435040
// ?sgetc@?$basic_streambuf@DU?$char_traits@D@std@@@std@@QAEHXZ

// TEMPLATE: GRACHTEN 0x00439800
// ?_Peek@?$istreambuf_iterator@DU?$char_traits@D@std@@@std@@AAEDXZ

// TEMPLATE: GRACHTEN 0x0043a520
// ?_Tidy@?$_Tidyfac@V?$ctype@D@std@@@std@@SAXXZ

// TEMPLATE: GRACHTEN 0x0043a660
// ?_Tidy@?$_Tidyfac@V?$numpunct@D@std@@@std@@SAXXZ

// TEMPLATE: GRACHTEN 0x0043a8b0
// ?_Maklocstr@std@@YAPADPBDPAD@Z

// The facets' ids and saved pointers.

// GLOBAL: GRACHTEN 0x00520f2c
// ?_Psave@?1??use_facet@std@@YAABV?$ctype@D@2@ABVlocale@2@PBV32@_N@Z@4PBVfacet@42@B

// GLOBAL: GRACHTEN 0x00520f34
// ?_Psave@?1??use_facet@std@@YAABV?$numpunct@D@2@ABVlocale@2@PBV32@_N@Z@4PBVfacet@42@B

// GLOBAL: GRACHTEN 0x00520f38
// std::_Tidyfac<std::ctype<char> >::_Facsav

// GLOBAL: GRACHTEN 0x00520f3c
// std::_Tidyfac<std::numpunct<char> >::_Facsav

// GLOBAL: GRACHTEN 0x0052730c
// std::ctype<char>::_Cltab

// GLOBAL: GRACHTEN 0x00527318
// std::ctype<char>::id

// GLOBAL: GRACHTEN 0x0052731c
// std::numpunct<char>::id

// LIBRARY: GRACHTEN 0x004c9989
// ?_Xlen@std@@YAXXZ

// LIBRARY: GRACHTEN 0x004c9a47
// ?_Xran@std@@YAXXZ

// LIBRARY: GRACHTEN 0x004cac66
// __Getctype

// The vtables of the stream classes and facets the number reader uses.

// VTABLE: GRACHTEN 0x004ec768
// class std::basic_filebuf<char, struct std::char_traits<char>>

// The virtual-base destructor of the reader's ifstream (its unwind code
// calls it) and basic_istream's destructor.
// TEMPLATE: GRACHTEN 0x00434160
// ??_D?$basic_ifstream@DU?$char_traits@D@std@@@std@@QAEXXZ

// TEMPLATE: GRACHTEN 0x00434850
// ??1?$basic_istream@DU?$char_traits@D@std@@@std@@UAE@XZ

// The constructors the reader's inlined ifstream constructor calls.
// TEMPLATE: GRACHTEN 0x00435060
// ??0?$basic_filebuf@DU?$char_traits@D@std@@@std@@QAE@PAU_iobuf@@@Z

// TEMPLATE: GRACHTEN 0x004347a0
// ??0?$basic_istream@DU?$char_traits@D@std@@@std@@QAE@PAV?$basic_streambuf@DU?$char_traits@D@std@@@1@_N@Z

// TEMPLATE: GRACHTEN 0x00435770
// ?setg@?$basic_streambuf@DU?$char_traits@D@std@@@std@@IAEXPAD00@Z

// TEMPLATE: GRACHTEN 0x00435790
// ?setp@?$basic_streambuf@DU?$char_traits@D@std@@@std@@IAEXPAD0@Z

// The filebuf constructor calls it to point the buffer pointers at the FILE.
// TEMPLATE: GRACHTEN 0x00435da0
// ?_Init@?$basic_streambuf@DU?$char_traits@D@std@@@std@@IAEXPAPAD0PAH001@Z

// GLOBAL: GRACHTEN 0x004ed254
// std::basic_ifstream<char, struct std::char_traits<char>>::`vbtable'

// GLOBAL: GRACHTEN 0x004ed25c
// std::basic_istream<char, struct std::char_traits<char>>::`vbtable'

// LIBRARY: GRACHTEN 0x004c9810
// ?_Addstd@ios_base@std@@IAEXXZ

// LIBRARY: GRACHTEN 0x004c985e
// ?_Init@ios_base@std@@IAEXXZ

// The open CAppFile's constructor calls (0x00465440).
// TEMPLATE: GRACHTEN 0x00435250
// ?open@?$basic_filebuf@DU?$char_traits@D@std@@@std@@QAEPAV12@PBDH@Z

// LIBRARY: GRACHTEN 0x004ca9f3
// ?__Fiopen@std@@YAPAU_iobuf@@PBDH@Z

// VTABLE: GRACHTEN 0x004ed248
// class std::basic_istream<char, struct std::char_traits<char>>

// VTABLE: GRACHTEN 0x004ed250
// class std::basic_ifstream<char, struct std::char_traits<char>>

// VTABLE: GRACHTEN 0x004ed268
// class std::num_get<char, class std::istreambuf_iterator<char, struct std::char_traits<char>>>

// VTABLE: GRACHTEN 0x004ed2ac
// class std::ctype<char>

// VTABLE: GRACHTEN 0x004ed2c4
// class std::numpunct<char>

// VTABLE: GRACHTEN 0x004ed2e0
// class std::codecvt<char, char, int>

// The facets' virtuals. MSVC fills the vtable with the overloads of one
// name in reverse order (do_tolower(char*, const char*) before
// do_tolower(char)). The linker folded identical bodies: 0x0043a1e0 is the
// deleting destructor of num_get, num_put and codecvt.

// FUNCTION: GRACHTEN 0x0043a1e0
// std::num_get<char,std::istreambuf_iterator<char,std::char_traits<char> > >::`scalar deleting destructor'

// FUNCTION: GRACHTEN 0x0043acc0
// std::ctype<char>::`scalar deleting destructor'

// FUNCTION: GRACHTEN 0x0043a030
// std::numpunct<char>::`scalar deleting destructor'

// The codecvt<char,char,int> vtable's do_* methods. do_max_length and
// do_encoding (both "return 1") and do_in and do_out (both return noconv)
// were folded by the linker into one body each.

// TEMPLATE: GRACHTEN 0x0043aaa0
// ?do_max_length@codecvt_base@std@@MBEHXZ

// TEMPLATE: GRACHTEN 0x0043a1a0
// ?do_in@?$codecvt@DDH@std@@MBEHAAHPBD1AAPBDPAD3AAPAD@Z

// TEMPLATE: GRACHTEN 0x0043a1c0
// ?do_length@?$codecvt@DDH@std@@MBEHAAHPBD1I@Z

// TEMPLATE: GRACHTEN 0x0043ac20
// ?do_tolower@?$ctype@D@std@@MBEPBDPADPBD@Z

// TEMPLATE: GRACHTEN 0x0043ac00
// ?do_tolower@?$ctype@D@std@@MBEDD@Z

// TEMPLATE: GRACHTEN 0x0043ac80
// ?do_toupper@?$ctype@D@std@@MBEPBDPADPBD@Z

// TEMPLATE: GRACHTEN 0x0043ac60
// ?do_toupper@?$ctype@D@std@@MBEDD@Z

// TEMPLATE: GRACHTEN 0x00439dc0
// ?do_grouping@?$numpunct@D@std@@MBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ

// TEMPLATE: GRACHTEN 0x00439e90
// ?do_falsename@?$numpunct@D@std@@MBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ

// TEMPLATE: GRACHTEN 0x00439f60
// ?do_truename@?$numpunct@D@std@@MBE?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@2@XZ

// LIBRARY: GRACHTEN 0x004caaff
// __Tolower

// LIBRARY: GRACHTEN 0x004cae62
// __Toupper

// The default streambuf seek functions return streampos(_BADOFF).
// Both call the same position constructor as basic_filebuf::seekoff.
// TEMPLATE: GRACHTEN 0x00408ee0
// ?seekoff@?$basic_streambuf@DU?$char_traits@D@std@@@std@@MAE?AV?$fpos@H@2@JW4seekdir@ios_base@2@H@Z

// TEMPLATE: GRACHTEN 0x00408f00
// ?seekpos@?$basic_streambuf@DU?$char_traits@D@std@@@std@@MAE?AV?$fpos@H@2@V32@H@Z

// TEMPLATE: GRACHTEN 0x00409ad0
// ??0?$fpos@H@std@@QAE@J@Z

// GLOBAL: GRACHTEN 0x004f22e8
// std::_Fpz

// GLOBAL: GRACHTEN 0x00527830
// std::fpos<int>::_Stz

// The file stream the number reader opens: basic_filebuf's virtuals and
// the deleting destructors of the two stream classes.

// FUNCTION: GRACHTEN 0x00409a00
// std::basic_filebuf<char,std::char_traits<char> >::`scalar deleting destructor'

// The inlined basic_filebuf destructor in 0x00408ad0 and 0x00462020
// deletes its conversion buffer (_Str) through this string destructor.
// TEMPLATE: GRACHTEN 0x00409a20
// ??_G?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEPAXI@Z

// TEMPLATE: GRACHTEN 0x004091b0
// std::basic_filebuf<char,std::char_traits<char> >::overflow

// TEMPLATE: GRACHTEN 0x00409390
// std::basic_filebuf<char,std::char_traits<char> >::pbackfail

// TEMPLATE: GRACHTEN 0x00409520
// std::basic_filebuf<char,std::char_traits<char> >::underflow

// TEMPLATE: GRACHTEN 0x00409550
// std::basic_filebuf<char,std::char_traits<char> >::uflow

// TEMPLATE: GRACHTEN 0x00409740
// std::basic_filebuf<char,std::char_traits<char> >::seekoff

// TEMPLATE: GRACHTEN 0x004097c0
// std::basic_filebuf<char,std::char_traits<char> >::seekpos

// TEMPLATE: GRACHTEN 0x00409900
// std::basic_filebuf<char,std::char_traits<char> >::setbuf

// TEMPLATE: GRACHTEN 0x00409930
// std::basic_filebuf<char,std::char_traits<char> >::sync

// FUNCTION: GRACHTEN 0x00434d60
// std::basic_istream<char,std::char_traits<char> >::`scalar deleting destructor'

// FUNCTION: GRACHTEN 0x00434d90
// std::basic_ifstream<char,std::char_traits<char> >::`scalar deleting destructor'

// TEMPLATE: GRACHTEN 0x00409060
// std::basic_filebuf<char,std::char_traits<char> >::~basic_filebuf<char,std::char_traits<char> >

// TEMPLATE: GRACHTEN 0x00434c50
// std::basic_ifstream<char,std::char_traits<char> >::~basic_ifstream<char,std::char_traits<char> >

// CAppFile derives from std::ofstream and emits the output stream destructors.
// FUNCTION: GRACHTEN 0x00409950
// std::basic_ostream<char,std::char_traits<char> >::`scalar deleting destructor'

// FUNCTION: GRACHTEN 0x004099d0
// std::basic_ofstream<char,std::char_traits<char> >::`scalar deleting destructor'

// TEMPLATE: GRACHTEN 0x00408f50
// std::basic_ofstream<char,std::char_traits<char> >::~basic_ofstream<char,std::char_traits<char> >

// VTABLE: GRACHTEN 0x004ec760
// class std::basic_ostream<char, struct std::char_traits<char>>

// VTABLE: GRACHTEN 0x004ec7a0
// class std::basic_ofstream<char, struct std::char_traits<char>>

// LIBRARY: GRACHTEN 0x004b7625
// _fwrite

// LIBRARY: GRACHTEN 0x004b775e
// _fputc

// LIBRARY: GRACHTEN 0x004b77a0
// _memmove

// LIBRARY: GRACHTEN 0x004b7b9d
// _fgetpos

// LIBRARY: GRACHTEN 0x004b7c78
// _fsetpos

// LIBRARY: GRACHTEN 0x004b7c90
// _setvbuf

// LIBRARY: GRACHTEN 0x004b7d3f
// _fflush

// More of the file stream and the facets: basic_filebuf's _Init, the two
// facet destructors and ctype's atexit cleanup.

// TEMPLATE: GRACHTEN 0x00409dc0
// ?_Init@?$basic_filebuf@DU?$char_traits@D@std@@@std@@IAEXPAU_iobuf@@W4_Initfl@12@@Z

// TEMPLATE: GRACHTEN 0x0043a050
// ??1?$numpunct@D@std@@UAE@XZ

// TEMPLATE: GRACHTEN 0x0043ace0
// ??1?$ctype@D@std@@UAE@XZ

// TEMPLATE: GRACHTEN 0x0043abf0
// ?_Term@?$ctype@D@std@@KAXXZ

// VTABLE: GRACHTEN 0x004ec7a8
// class std::basic_streambuf<char, struct std::char_traits<char>>

// FUNCTION: GRACHTEN 0x004099b0
// std::basic_streambuf<char,std::char_traits<char> >::`scalar deleting destructor'

// CRT and MFC functions the game's code calls, found by lining up the calls of
// paired functions with our build's.

// LIBRARY: GRACHTEN 0x004b6ef9
// __onexit

// LIBRARY: GRACHTEN 0x004b7182
// ??0bad_cast@@QAE@ABQBD@Z

// LIBRARY: GRACHTEN 0x004b7488
// __cinit

// LIBRARY: GRACHTEN 0x004b74b5
// _exit

// LIBRARY: GRACHTEN 0x004b75d9
// __fclose_lk

// LIBRARY: GRACHTEN 0x004b7654
// __fwrite_lk

// LIBRARY: GRACHTEN 0x004b7b2f
// __ungetc_lk

// LIBRARY: GRACHTEN 0x004b7beb
// __fseek_lk

// LIBRARY: GRACHTEN 0x004b7d6e
// __fflush_lk

// LIBRARY: GRACHTEN 0x004b7d9c
// __flush

// LIBRARY: GRACHTEN 0x004b89d0
// _strchr

// LIBRARY: GRACHTEN 0x004b8e85
// __amsg_exit

// LIBRARY: GRACHTEN 0x004b8ef0
// __ftell_lk

// LIBRARY: GRACHTEN 0x004b9051
// __fsopen

// LIBRARY: GRACHTEN 0x004b90c4
// __fread_lk

// LIBRARY: GRACHTEN 0x004b91d9
// _sscanf

// LIBRARY: GRACHTEN 0x004b9510
// _strncmp

// LIBRARY: GRACHTEN 0x004b9550
// __except_handler3

// LIBRARY: GRACHTEN 0x004b98c4
// _atol

// LIBRARY: GRACHTEN 0x004b9b80
// __putenv_lk

// LIBRARY: GRACHTEN 0x004b9ca0
// _memcpy

// LIBRARY: GRACHTEN 0x004ba0aa
// __mbsupr

// LIBRARY: GRACHTEN 0x004ba134
// _malloc

// LIBRARY: GRACHTEN 0x004ba270
// _memset

// LIBRARY: GRACHTEN 0x004ba2df
// __mbsstr

// LIBRARY: GRACHTEN 0x004ba418
// __mbclen

// LIBRARY: GRACHTEN 0x004ba629
// __strdup

// LIBRARY: GRACHTEN 0x004bc60c
// __mtinit

// LIBRARY: GRACHTEN 0x004bc673
// __getptd

// LIBRARY: GRACHTEN 0x004bcc59
// __lock

// LIBRARY: GRACHTEN 0x004bccba
// __unlock

// LIBRARY: GRACHTEN 0x004bccd0
// _strcmp

// LIBRARY: GRACHTEN 0x004bd13f
// __lock_file

// LIBRARY: GRACHTEN 0x004bd16e
// __lock_file2

// LIBRARY: GRACHTEN 0x004bd191
// __unlock_file

// LIBRARY: GRACHTEN 0x004bd1c0
// __unlock_file2

// LIBRARY: GRACHTEN 0x004bd2c3
// __freebuf

// LIBRARY: GRACHTEN 0x004bd2ee
// __flsbuf

// LIBRARY: GRACHTEN 0x004bd5f6
// __filbuf

// LIBRARY: GRACHTEN 0x004bd716
// __ftelli64

// LIBRARY: GRACHTEN 0x004bd9a6
// __fseeki64

// LIBRARY: GRACHTEN 0x004bf918
// _setlocale

// LIBRARY: GRACHTEN 0x004bff8e
// __isctype

// LIBRARY: GRACHTEN 0x004c0178
// __heap_init

// LIBRARY: GRACHTEN 0x004c021d
// ___sbh_find_block

// LIBRARY: GRACHTEN 0x004c0248
// ___sbh_free_block

// LIBRARY: GRACHTEN 0x004c14d8
// __checkTOS_withFB

// LIBRARY: GRACHTEN 0x004c197c
// __XcptFilter

// LIBRARY: GRACHTEN 0x004c1af4
// __wincmdln

// LIBRARY: GRACHTEN 0x004c1b4c
// __setenvp

// LIBRARY: GRACHTEN 0x004c1c05
// __setargv

// LIBRARY: GRACHTEN 0x004c1e52
// ___crtGetEnvironmentStringsA

// LIBRARY: GRACHTEN 0x004c1f84
// __ioinit

// LIBRARY: GRACHTEN 0x004c2742
// __input

// LIBRARY: GRACHTEN 0x004c31f3
// __output

// LIBRARY: GRACHTEN 0x004c3a78
// __stbuf

// LIBRARY: GRACHTEN 0x004c3b05
// __ftbuf

// LIBRARY: GRACHTEN 0x004c3e54
// __fltin2

// LIBRARY: GRACHTEN 0x004c4467
// ___crtGetStringTypeA

// LIBRARY: GRACHTEN 0x004c95cc
// ??0runtime_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z

// LIBRARY: GRACHTEN 0x004c9896
// ?_Tidy@ios_base@std@@AAEXXZ

// LIBRARY: GRACHTEN 0x004c99e3
// ??0logic_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z

// LIBRARY: GRACHTEN 0x004c9d37
// ??0_Locimp@locale@std@@AAE@_N@Z

// LIBRARY: GRACHTEN 0x004ca211
// ??0_Locimp@locale@std@@AAE@ABV012@@Z

// LIBRARY: GRACHTEN 0x004ca331
// ?_Addfac@_Locimp@locale@std@@AAEXPAVfacet@23@I@Z

// LIBRARY: GRACHTEN 0x004cab7e
// __Tolower_lk

// LIBRARY: GRACHTEN 0x004caee1
// __Toupper_lk

// LIBRARY: GRACHTEN 0x004d547b
// _strtod

// LIBRARY: GRACHTEN 0x004d5db0
// ?Find@CString@@QBEHPBDH@Z

// LIBRARY: GRACHTEN 0x004d669f
// ?GetSavedCustomColors@CColorDialog@@SGPAKXZ

// LIBRARY: GRACHTEN 0x004d673f
// ?AfxThrowNotSupportedException@@YGXXZ

// LIBRARY: GRACHTEN 0x004d69fd
// ??0CPtrList@@QAE@H@Z

// LIBRARY: GRACHTEN 0x004d6a5c
// ??1CPtrList@@UAE@XZ

// LIBRARY: GRACHTEN 0x004d6f1c
// ?AllocBuffer@CString@@IAEXH@Z

// LIBRARY: GRACHTEN 0x004d6f9e
// ?FreeData@CString@@KIXPAUCStringData@@@Z

// LIBRARY: GRACHTEN 0x004d6fe6
// ?Release@CString@@IAEXXZ

// LIBRARY: GRACHTEN 0x004d7017
// ?Release@CString@@KGXPAUCStringData@@@Z

// LIBRARY: GRACHTEN 0x004d703a
// ?Empty@CString@@QAEXXZ

// LIBRARY: GRACHTEN 0x004d7058
// ?CopyBeforeWrite@CString@@IAEXXZ

// LIBRARY: GRACHTEN 0x004d70d9
// ?AllocCopy@CString@@IBEXAAV1@HHH@Z

// LIBRARY: GRACHTEN 0x004d716f
// ?AssignCopy@CString@@IAEXHPBD@Z

// LIBRARY: GRACHTEN 0x004d739f
// ?ConcatInPlace@CString@@IAEXHPBD@Z

// The CRT argument count tested by CGrachtenApp::InitInstance.
// GLOBAL: GRACHTEN 0x00526ef8
// __argc

// LIBRARY: GRACHTEN 0x004d77cd
// ?AfxGetThread@@YGPAVCWinThread@@XZ

// LIBRARY: GRACHTEN 0x004d7d7f
// ??0CCmdTarget@@QAE@XZ

// LIBRARY: GRACHTEN 0x004d844b
// ?CreateDlgIndirect@CWnd@@IAEHPBUDLGTEMPLATE@@PAV1@PAUHINSTANCE__@@@Z

// LIBRARY: GRACHTEN 0x004d86b3
// ?PreModal@CDialog@@IAEPAUHWND__@@XZ

// LIBRARY: GRACHTEN 0x004d86ed
// ?PostModal@CDialog@@IAEXXZ

// LIBRARY: GRACHTEN 0x004d888f
// ?EndDialog@CDialog@@QAEXH@Z

// LIBRARY: GRACHTEN 0x004d895e
// ?AfxHelpEnabled@@YGHXZ

// LIBRARY: GRACHTEN 0x004d8b32
// ?GetDlgItem@CWnd@@QBEPAV1@H@Z

// LIBRARY: GRACHTEN 0x004d8bbd
// ?GetStyle@CWnd@@QBEKXZ

// LIBRARY: GRACHTEN 0x004d8c8a
// ?SetWindowPos@CWnd@@QAEHPBV1@HHHHI@Z

// LIBRARY: GRACHTEN 0x004d8da0
// ?AttachControlSite@CWnd@@QAEXPAV1@@Z

// LIBRARY: GRACHTEN 0x004d923b
// ?Default@CWnd@@IAEJXZ

// LIBRARY: GRACHTEN 0x004d92d4
// ?FromHandle@CWnd@@SGPAV1@PAUHWND__@@@Z

// LIBRARY: GRACHTEN 0x004d9787
// ?AfxHookWindowCreate@@YGXPAVCWnd@@@Z

// LIBRARY: GRACHTEN 0x004d97d3
// ?AfxUnhookWindowCreate@@YGHXZ

// LIBRARY: GRACHTEN 0x004d985c
// ?CreateEx@CWnd@@QAEHKPBD0KHHHHPAUHWND__@@PAUHMENU__@@PAX@Z

// LIBRARY: GRACHTEN 0x004d998e
// ??1CWnd@@UAE@XZ

// LIBRARY: GRACHTEN 0x004d9b4b
// ?DestroyWindow@CWnd@@UAEHXZ

// LIBRARY: GRACHTEN 0x004d9e57
// ?AfxRegisterClass@@YGHPAUtagWNDCLASSA@@@Z

// LIBRARY: GRACHTEN 0x004da803
// ?GetParentFrame@CWnd@@QBEPAVCFrameWnd@@XZ

// LIBRARY: GRACHTEN 0x004db21f
// ?UpdateData@CWnd@@QAEHH@Z

// LIBRARY: GRACHTEN 0x004db490
// ?ExecuteDlgInit@CWnd@@QAEHPBD@Z

// LIBRARY: GRACHTEN 0x004db4e0
// ?ExecuteDlgInit@CWnd@@QAEHPAX@Z

// LIBRARY: GRACHTEN 0x004db5e2
// ?RunModalLoop@CWnd@@QAEHK@Z

// LIBRARY: GRACHTEN 0x004dbafd
// ?SubclassWindow@CWnd@@QAEHPAUHWND__@@@Z

// LIBRARY: GRACHTEN 0x004dbb65
// ?Delete@CException@@QAEXXZ

// LIBRARY: GRACHTEN 0x004dc2d8
// ?LoadStringA@CString@@QAEHI@Z

// LIBRARY: GRACHTEN 0x004dd7d4
// ?Attach@CGdiObject@@QAEHPAX@Z

// LIBRARY: GRACHTEN 0x004dd801
// ?Detach@CGdiObject@@QAEPAXXZ

// LIBRARY: GRACHTEN 0x004dd8db
// ?AfxThrowResourceException@@YGXXZ

// LIBRARY: GRACHTEN 0x004ddac6
// ?AfxGlobalFree@@YGXPAX@Z

// LIBRARY: GRACHTEN 0x004ddb4e
// ?HideApplication@CWinApp@@QAEXXZ

// LIBRARY: GRACHTEN 0x004ddc1a
// ?CloseAllDocuments@CWinApp@@QAEXH@Z

// LIBRARY: GRACHTEN 0x004dddb4
// ?AfxMessageBox@@YGHPBDII@Z

// LIBRARY: GRACHTEN 0x004ddeed
// ?PrepareCtrl@CDataExchange@@QAEPAUHWND__@@H@Z

// LIBRARY: GRACHTEN 0x004de443
// ?AddFrameWnd@CFrameWnd@@IAEXXZ

// LIBRARY: GRACHTEN 0x004de467
// ?RemoveFrameWnd@CFrameWnd@@IAEXXZ

// LIBRARY: GRACHTEN 0x004e0399
// ?AfxOleCanExitApp@@YGHXZ

// LIBRARY: GRACHTEN 0x004e03a9
// ?AfxOleSetUserCtrl@@YGXH@Z

// LIBRARY: GRACHTEN 0x004e073f
// ??0CWinThread@@QAE@XZ

// LIBRARY: GRACHTEN 0x004e0b35
// ?AfxGetThreadState@@YGPAV_AFX_THREAD_STATE@@XZ

// LIBRARY: GRACHTEN 0x004e155f
// ?GetData@CThreadLocalObject@@QAEPAVCNoTrackObject@@P6GPAV2@XZ@Z

// LIBRARY: GRACHTEN 0x004e15f4
// ?GetData@CProcessLocalObject@@QAEPAVCNoTrackObject@@P6GPAV2@XZ@Z

// LIBRARY: GRACHTEN 0x004e1d97
// ?AfxPostQuitMessage@@YGXH@Z

// LIBRARY: GRACHTEN 0x004e1dba
// ??1CWinThread@@UAE@XZ
