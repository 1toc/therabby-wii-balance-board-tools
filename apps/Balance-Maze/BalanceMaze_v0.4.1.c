// Balance Maze v0.4.1 - Wii Balance Board maze game with calibrated load + CSV logging
// v0.4.1: flicker fix (double-buffered painting + no background erase)
// Windows 10/11 x64, no external runtime. Uses Win32 Bluetooth + HID APIs.
// Protocol references: WiiBrew Wii Remote / Wii Balance Board, PadForge pairing flow.


typedef unsigned char BYTE;
int _fltused = 0;
void* memset(void* dst, int c, unsigned long long n){ unsigned char* p=(unsigned char*)dst; while(n--) *p++=(unsigned char)c; return dst; }

typedef unsigned short WORD;
typedef unsigned short USHORT;
typedef unsigned short WCHAR;
typedef unsigned int DWORD;
typedef unsigned long ULONG;
typedef unsigned long long ULONGLONG;
typedef unsigned long long ULONG_PTR;
typedef long LONG;
typedef int BOOL;
typedef void* HANDLE;
typedef HANDLE HWND;
typedef HANDLE HDEVINFO;
typedef void* HMODULE;
typedef void* FARPROC;
typedef const WCHAR* LPCWSTR;
typedef const char* LPCSTR;
typedef unsigned int UINT;
typedef unsigned long long UINT64;

typedef unsigned long long WPARAM;
typedef long long LPARAM;
typedef long long LRESULT;
typedef HANDLE HINSTANCE;
typedef HANDLE HICON;
typedef HANDLE HCURSOR;
typedef HANDLE HBRUSH;
typedef HANDLE HDC;
typedef HANDLE HGDIOBJ;
typedef DWORD COLORREF;
typedef unsigned short ATOM;
typedef struct _POINT { LONG x; LONG y; } POINT;
typedef struct _RECT { LONG left,top,right,bottom; } RECT;
typedef struct _MSG { HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; DWORD lPrivate; } MSG;
typedef struct _PAINTSTRUCT { HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore; BOOL fIncUpdate; BYTE rgbReserved[32]; } PAINTSTRUCT;
typedef LRESULT (__stdcall *WNDPROC)(HWND,UINT,WPARAM,LPARAM);
typedef struct _WNDCLASSEXW {
    UINT cbSize; UINT style; WNDPROC lpfnWndProc; int cbClsExtra; int cbWndExtra;
    HINSTANCE hInstance; HICON hIcon; HCURSOR hCursor; HBRUSH hbrBackground;
    LPCWSTR lpszMenuName; LPCWSTR lpszClassName; HICON hIconSm;
} WNDCLASSEXW;

#ifndef NULL
#define NULL ((void*)0)
#endif
#define TRUE 1
#define FALSE 0
#define INVALID_HANDLE_VALUE ((HANDLE)(-1LL))

#define MB_OK 0x00000000U
#define MB_OKCANCEL 0x00000001U
#define MB_ICONERROR 0x00000010U
#define MB_ICONWARNING 0x00000030U
#define MB_ICONINFORMATION 0x00000040U
#define IDOK 1

#define GENERIC_READ  0x80000000U
#define GENERIC_WRITE 0x40000000U
#define FILE_SHARE_READ  0x00000001U
#define FILE_SHARE_WRITE 0x00000002U
#define OPEN_EXISTING 3U
#define CREATE_ALWAYS 2U
#define FILE_ATTRIBUTE_NORMAL 0x00000080U

#define DIGCF_PRESENT         0x00000002U
#define DIGCF_DEVICEINTERFACE 0x00000010U

#define INPUT_MOUSE 0U
#define MOUSEEVENTF_MOVE 0x0001U
#define VK_ESCAPE 0x1B
#define VK_C 0x43


#define WM_DESTROY 0x0002U
#define WM_CLOSE   0x0010U
#define WM_PAINT   0x000FU
#define WM_ERASEBKGND 0x0014U
#define WM_COMMAND 0x0111U
#define WM_QUIT    0x0012U
#define PM_REMOVE  0x0001U

#define WS_CAPTION     0x00C00000UL
#define WS_SYSMENU     0x00080000UL
#define WS_MINIMIZEBOX 0x00020000UL
#define WS_CHILD       0x40000000UL
#define WS_VISIBLE     0x10000000UL
#define WS_TABSTOP     0x00010000UL
#define BS_PUSHBUTTON  0x00000000UL
#define SW_SHOW 5
#define COLOR_WINDOW 5
#define TRANSPARENT 1
#define SRCCOPY 0x00CC0020UL
#define DT_LEFT     0x00000000U
#define DT_CENTER   0x00000001U
#define DT_VCENTER  0x00000004U
#define DT_SINGLELINE 0x00000020U
#define ID_BTN_CENTER 1001
#define ID_BTN_MOUSE  1002
#define IDC_ARROW_ID 32512

#define BLUETOOTH_SERVICE_ENABLE 0x00000001U
#define ERROR_MORE_DATA 234U

__declspec(dllimport) int __stdcall MessageBoxW(HWND, LPCWSTR, LPCWSTR, UINT);
__declspec(dllimport) HMODULE __stdcall LoadLibraryW(LPCWSTR);
__declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE, LPCSTR);
__declspec(dllimport) BOOL __stdcall FreeLibrary(HMODULE);
__declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE);
__declspec(dllimport) void __stdcall Sleep(DWORD);
__declspec(dllimport) DWORD __stdcall GetLastError(void);
__declspec(dllimport) void __stdcall ExitProcess(UINT);
__declspec(dllimport) HANDLE __stdcall CreateFileW(LPCWSTR,DWORD,DWORD,void*,DWORD,DWORD,HANDLE);
__declspec(dllimport) BOOL __stdcall ReadFile(HANDLE,void*,DWORD,DWORD*,void*);
__declspec(dllimport) UINT64 __stdcall GetTickCount64(void);

__declspec(dllimport) HMODULE __stdcall GetModuleHandleW(LPCWSTR);
__declspec(dllimport) ATOM __stdcall RegisterClassExW(const WNDCLASSEXW*);
__declspec(dllimport) HWND __stdcall CreateWindowExW(DWORD,LPCWSTR,LPCWSTR,DWORD,int,int,int,int,HWND,HANDLE,HINSTANCE,void*);
__declspec(dllimport) LRESULT __stdcall DefWindowProcW(HWND,UINT,WPARAM,LPARAM);
__declspec(dllimport) BOOL __stdcall ShowWindow(HWND,int);
__declspec(dllimport) BOOL __stdcall UpdateWindow(HWND);
__declspec(dllimport) BOOL __stdcall PeekMessageW(MSG*,HWND,UINT,UINT,UINT);
__declspec(dllimport) BOOL __stdcall TranslateMessage(const MSG*);
__declspec(dllimport) LRESULT __stdcall DispatchMessageW(const MSG*);
__declspec(dllimport) void __stdcall PostQuitMessage(int);
__declspec(dllimport) BOOL __stdcall DestroyWindow(HWND);
__declspec(dllimport) HDC __stdcall BeginPaint(HWND,PAINTSTRUCT*);
__declspec(dllimport) BOOL __stdcall EndPaint(HWND,const PAINTSTRUCT*);
__declspec(dllimport) BOOL __stdcall InvalidateRect(HWND,const RECT*,BOOL);
__declspec(dllimport) BOOL __stdcall GetClientRect(HWND,RECT*);
__declspec(dllimport) BOOL __stdcall SetWindowTextW(HWND,LPCWSTR);
__declspec(dllimport) HCURSOR __stdcall LoadCursorW(HINSTANCE,LPCWSTR);
__declspec(dllimport) int __stdcall DrawTextW(HDC,LPCWSTR,int,RECT*,UINT);
__declspec(dllimport) int __stdcall FillRect(HDC,const RECT*,HBRUSH);

__declspec(dllimport) BOOL __stdcall Rectangle(HDC,int,int,int,int);
__declspec(dllimport) BOOL __stdcall MoveToEx(HDC,int,int,POINT*);
__declspec(dllimport) BOOL __stdcall LineTo(HDC,int,int);
__declspec(dllimport) BOOL __stdcall Ellipse(HDC,int,int,int,int);
__declspec(dllimport) HBRUSH __stdcall CreateSolidBrush(COLORREF);
__declspec(dllimport) HDC __stdcall CreateCompatibleDC(HDC);
__declspec(dllimport) HGDIOBJ __stdcall CreateCompatibleBitmap(HDC,int,int);
__declspec(dllimport) BOOL __stdcall DeleteDC(HDC);
__declspec(dllimport) BOOL __stdcall BitBlt(HDC,int,int,int,int,HDC,int,int,DWORD);
__declspec(dllimport) HGDIOBJ __stdcall SelectObject(HDC,HGDIOBJ);
__declspec(dllimport) BOOL __stdcall DeleteObject(HGDIOBJ);
__declspec(dllimport) int __stdcall SetBkMode(HDC,int);
__declspec(dllimport) COLORREF __stdcall SetTextColor(HDC,COLORREF);

// ---------- Core structs ----------
typedef struct _GUID { DWORD Data1; WORD Data2; WORD Data3; BYTE Data4[8]; } GUID;
typedef struct _SYSTEMTIME { WORD wYear,wMonth,wDayOfWeek,wDay,wHour,wMinute,wSecond,wMilliseconds; } SYSTEMTIME;

typedef struct _MOUSEINPUT {
    LONG dx; LONG dy; DWORD mouseData; DWORD dwFlags; DWORD time; ULONG_PTR dwExtraInfo;
} MOUSEINPUT;
typedef struct _INPUT { DWORD type; DWORD pad; MOUSEINPUT mi; } INPUT;

typedef struct _SP_DEVICE_INTERFACE_DATA {
    DWORD cbSize; GUID InterfaceClassGuid; DWORD Flags; ULONG_PTR Reserved;
} SP_DEVICE_INTERFACE_DATA;
typedef struct _SP_DEVICE_INTERFACE_DETAIL_DATA_W {
    DWORD cbSize; WCHAR DevicePath[512];
} SP_DEVICE_INTERFACE_DETAIL_DATA_W;
typedef struct _HIDD_ATTRIBUTES {
    ULONG Size; USHORT VendorID; USHORT ProductID; USHORT VersionNumber;
} HIDD_ATTRIBUTES;

// ---------- Bluetooth structs ----------
typedef struct _BLUETOOTH_ADDRESS { ULONGLONG ullLong; } BLUETOOTH_ADDRESS;
typedef struct _BLUETOOTH_FIND_RADIO_PARAMS { DWORD dwSize; } BLUETOOTH_FIND_RADIO_PARAMS;
typedef struct _BLUETOOTH_RADIO_INFO {
    DWORD dwSize; BLUETOOTH_ADDRESS address; WCHAR szName[248]; DWORD ulClassofDevice; WORD lmpSubversion; WORD manufacturer;
} BLUETOOTH_RADIO_INFO;
typedef struct _BLUETOOTH_DEVICE_INFO {
    DWORD dwSize; BLUETOOTH_ADDRESS Address; DWORD ulClassofDevice; BOOL fConnected; BOOL fRemembered; BOOL fAuthenticated;
    SYSTEMTIME stLastSeen; SYSTEMTIME stLastUsed; WCHAR szName[248];
} BLUETOOTH_DEVICE_INFO;
typedef struct _BLUETOOTH_DEVICE_SEARCH_PARAMS {
    DWORD dwSize; BOOL fReturnAuthenticated; BOOL fReturnRemembered; BOOL fReturnUnknown; BOOL fReturnConnected;
    BOOL fIssueInquiry; BYTE cTimeoutMultiplier; HANDLE hRadio;
} BLUETOOTH_DEVICE_SEARCH_PARAMS;

// ---------- Function pointers ----------
typedef UINT (__stdcall *PFN_SendInput)(UINT, INPUT*, int);
typedef short (__stdcall *PFN_GetAsyncKeyState)(int);
typedef BOOL (__stdcall *PFN_MessageBeep)(UINT);
typedef BOOL (__stdcall *PFN_WriteFile)(HANDLE,const void*,DWORD,DWORD*,void*);
typedef DWORD (__stdcall *PFN_GetModuleFileNameW)(HMODULE,WCHAR*,DWORD);
typedef BOOL (__stdcall *PFN_CreateDirectoryW)(LPCWSTR,void*);
typedef void (__stdcall *PFN_GetLocalTime)(SYSTEMTIME*);

typedef void (__stdcall *PFN_HidD_GetHidGuid)(GUID*);
typedef BOOL (__stdcall *PFN_HidD_GetAttributes)(HANDLE,HIDD_ATTRIBUTES*);
typedef BOOL (__stdcall *PFN_HidD_GetProductString)(HANDLE,void*,ULONG);
typedef BOOL (__stdcall *PFN_HidD_SetOutputReport)(HANDLE,void*,ULONG);

typedef HDEVINFO (__stdcall *PFN_SetupDiGetClassDevsW)(GUID*,LPCWSTR,HWND,DWORD);
typedef BOOL (__stdcall *PFN_SetupDiEnumDeviceInterfaces)(HDEVINFO,void*,GUID*,DWORD,SP_DEVICE_INTERFACE_DATA*);
typedef BOOL (__stdcall *PFN_SetupDiGetDeviceInterfaceDetailW)(HDEVINFO,SP_DEVICE_INTERFACE_DATA*,SP_DEVICE_INTERFACE_DETAIL_DATA_W*,DWORD,DWORD*,void*);
typedef BOOL (__stdcall *PFN_SetupDiDestroyDeviceInfoList)(HDEVINFO);

typedef HANDLE (__stdcall *PFN_BluetoothFindFirstRadio)(BLUETOOTH_FIND_RADIO_PARAMS*,HANDLE*);
typedef BOOL (__stdcall *PFN_BluetoothFindRadioClose)(HANDLE);
typedef DWORD (__stdcall *PFN_BluetoothGetRadioInfo)(HANDLE,BLUETOOTH_RADIO_INFO*);
typedef HANDLE (__stdcall *PFN_BluetoothFindFirstDevice)(BLUETOOTH_DEVICE_SEARCH_PARAMS*,BLUETOOTH_DEVICE_INFO*);
typedef BOOL (__stdcall *PFN_BluetoothFindNextDevice)(HANDLE,BLUETOOTH_DEVICE_INFO*);
typedef BOOL (__stdcall *PFN_BluetoothFindDeviceClose)(HANDLE);
typedef DWORD (__stdcall *PFN_BluetoothRemoveDevice)(BLUETOOTH_ADDRESS*);
typedef DWORD (__stdcall *PFN_BluetoothAuthenticateDevice)(HWND,HANDLE,BLUETOOTH_DEVICE_INFO*,WCHAR*,ULONG);
typedef DWORD (__stdcall *PFN_BluetoothEnumerateInstalledServices)(HANDLE,BLUETOOTH_DEVICE_INFO*,DWORD*,GUID*);
typedef DWORD (__stdcall *PFN_BluetoothSetServiceState)(HANDLE,BLUETOOTH_DEVICE_INFO*,GUID*,DWORD);

static PFN_SendInput pSendInput;
static PFN_GetAsyncKeyState pGetAsyncKeyState;
static PFN_MessageBeep pMessageBeep;
static PFN_WriteFile pWriteFile;
static PFN_GetModuleFileNameW pGetModuleFileNameW;
static PFN_CreateDirectoryW pCreateDirectoryW;
static PFN_GetLocalTime pGetLocalTime;
static PFN_HidD_GetHidGuid pHidD_GetHidGuid;
static PFN_HidD_GetAttributes pHidD_GetAttributes;
static PFN_HidD_GetProductString pHidD_GetProductString;
static PFN_HidD_SetOutputReport pHidD_SetOutputReport;
static PFN_SetupDiGetClassDevsW pSetupDiGetClassDevsW;
static PFN_SetupDiEnumDeviceInterfaces pSetupDiEnumDeviceInterfaces;
static PFN_SetupDiGetDeviceInterfaceDetailW pSetupDiGetDeviceInterfaceDetailW;
static PFN_SetupDiDestroyDeviceInfoList pSetupDiDestroyDeviceInfoList;

static PFN_BluetoothFindFirstRadio pFindFirstRadio;
static PFN_BluetoothFindRadioClose pFindRadioClose;
static PFN_BluetoothGetRadioInfo pGetRadioInfo;
static PFN_BluetoothFindFirstDevice pFindFirstDevice;
static PFN_BluetoothFindNextDevice pFindNextDevice;
static PFN_BluetoothFindDeviceClose pFindDeviceClose;
static PFN_BluetoothRemoveDevice pRemoveDevice;
static PFN_BluetoothAuthenticateDevice pAuthenticateDevice;
static PFN_BluetoothEnumerateInstalledServices pEnumerateServices;
static PFN_BluetoothSetServiceState pSetServiceState;

static int weq(const WCHAR* a,const WCHAR* b){ while(*a&&*b){if(*a!=*b)return 0;++a;++b;} return *a==*b; }
static WCHAR* append(WCHAR* d,const WCHAR* s){while(*s)*d++=*s++;*d=0;return d;}
static WCHAR* append_u32(WCHAR* d,DWORD v){WCHAR b[16];int i=0;if(v==0){*d++='0';*d=0;return d;}while(v&&i<15){b[i++]=(WCHAR)('0'+(v%10));v/=10;}while(i)*d++=b[--i];*d=0;return d;}

static WCHAR* append_fixed1(WCHAR* d,float v){
    if(v<0){*d++='-';v=-v;} int n=(int)(v*10.0f+0.5f); d=append_u32(d,(DWORD)(n/10)); *d++='.'; *d++=(WCHAR)('0'+(n%10)); *d=0; return d;
}
static WCHAR* append_signed_pct1(WCHAR* d,float v){ if(v>=0)*d++='+'; d=append_fixed1(d,v*100.0f); *d++='%'; *d=0; return d; }
static WCHAR* append_pct1(WCHAR* d,float v){ d=append_fixed1(d,v*100.0f); *d++='%'; *d=0; return d; }
static WCHAR* append_kg1(WCHAR* d,float v){ d=append_fixed1(d,v); d=append(d,L" kg"); return d; }
static int wstarts(const WCHAR* s,const WCHAR* p){ while(*p){if(*s!=*p)return 0;++s;++p;} return 1; }
static void zmem(void* p,DWORD n){ BYTE* b=(BYTE*)p; while(n--)*b++=0; }
static float f_abs(float v){ return v<0?-v:v; }
static float f_clamp(float v,float lo,float hi){ return v<lo?lo:(v>hi?hi:v); }

static int load_runtime(HMODULE* hidOut, HMODULE* setupOut, HMODULE* userOut){
    HMODULE h=LoadLibraryW(L"hid.dll");
    HMODULE s=LoadLibraryW(L"setupapi.dll");
    HMODULE u=LoadLibraryW(L"user32.dll");
    if(!h||!s||!u) return 0;
    pHidD_GetHidGuid=(PFN_HidD_GetHidGuid)GetProcAddress(h,"HidD_GetHidGuid");
    pHidD_GetAttributes=(PFN_HidD_GetAttributes)GetProcAddress(h,"HidD_GetAttributes");
    pHidD_GetProductString=(PFN_HidD_GetProductString)GetProcAddress(h,"HidD_GetProductString");
    pHidD_SetOutputReport=(PFN_HidD_SetOutputReport)GetProcAddress(h,"HidD_SetOutputReport");
    pSetupDiGetClassDevsW=(PFN_SetupDiGetClassDevsW)GetProcAddress(s,"SetupDiGetClassDevsW");
    pSetupDiEnumDeviceInterfaces=(PFN_SetupDiEnumDeviceInterfaces)GetProcAddress(s,"SetupDiEnumDeviceInterfaces");
    pSetupDiGetDeviceInterfaceDetailW=(PFN_SetupDiGetDeviceInterfaceDetailW)GetProcAddress(s,"SetupDiGetDeviceInterfaceDetailW");
    pSetupDiDestroyDeviceInfoList=(PFN_SetupDiDestroyDeviceInfoList)GetProcAddress(s,"SetupDiDestroyDeviceInfoList");
    pSendInput=(PFN_SendInput)GetProcAddress(u,"SendInput");
    pGetAsyncKeyState=(PFN_GetAsyncKeyState)GetProcAddress(u,"GetAsyncKeyState");
    pMessageBeep=(PFN_MessageBeep)GetProcAddress(u,"MessageBeep");
    if(!pHidD_GetHidGuid||!pHidD_GetAttributes||!pHidD_GetProductString||!pHidD_SetOutputReport||
       !pSetupDiGetClassDevsW||!pSetupDiEnumDeviceInterfaces||!pSetupDiGetDeviceInterfaceDetailW||!pSetupDiDestroyDeviceInfoList||
       !pSendInput||!pGetAsyncKeyState||!pMessageBeep) return 0;
    *hidOut=h; *setupOut=s; *userOut=u; return 1;
}

// Find Nintendo Wii HID interfaces.  WiimoteLib identifies devices by
// Nintendo VID/PID; the HID product string is useful but is not reliable on
// every Windows Bluetooth stack, so v0.6 no longer requires it.
static HANDLE open_balance_board_ex(int* candidateCount,DWORD* lastOpenError){
    if(candidateCount)*candidateCount=0;
    if(lastOpenError)*lastOpenError=0;
    GUID g; pHidD_GetHidGuid(&g);
    HDEVINFO info=pSetupDiGetClassDevsW(&g,NULL,NULL,DIGCF_PRESENT|DIGCF_DEVICEINTERFACE);
    if(info==INVALID_HANDLE_VALUE){if(lastOpenError)*lastOpenError=GetLastError();return INVALID_HANDLE_VALUE;}
    HANDLE result=INVALID_HANDLE_VALUE;
    DWORD idx=0;
    for(;;++idx){
        SP_DEVICE_INTERFACE_DATA di; zmem(&di,sizeof(di)); di.cbSize=sizeof(di);
        if(!pSetupDiEnumDeviceInterfaces(info,NULL,&g,idx,&di)) break;
        DWORD need=0;
        pSetupDiGetDeviceInterfaceDetailW(info,&di,NULL,0,&need,NULL);
        if(need==0 || need>sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W)) continue;
        SP_DEVICE_INTERFACE_DETAIL_DATA_W dd; zmem(&dd,sizeof(dd));
        dd.cbSize=(sizeof(void*)==8)?8:6;
        if(!pSetupDiGetDeviceInterfaceDetailW(info,&di,&dd,sizeof(dd),&need,NULL)) continue;

        // Open with no read/write access first.  This is sufficient for HID
        // identity queries and avoids rejecting a valid collection merely
        // because the full I/O handle is momentarily unavailable.
        HANDLE meta=CreateFileW(dd.DevicePath,0,FILE_SHARE_READ|FILE_SHARE_WRITE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
        if(meta==INVALID_HANDLE_VALUE) continue;
        HIDD_ATTRIBUTES at; zmem(&at,sizeof(at)); at.Size=sizeof(at);
        WCHAR prod[256]; zmem(prod,sizeof(prod));
        int match=0;
        if(pHidD_GetAttributes(meta,&at)){
            match=(at.VendorID==0x057e && (at.ProductID==0x0306 || at.ProductID==0x0330));
        }
        // Prefer the explicit Balance Board friendly name when Windows exposes it,
        // but do not require it (some Bluetooth HID stacks leave it blank).
        if(pHidD_GetProductString(meta,prod,sizeof(prod)) && weq(prod,L"Nintendo RVL-WBC-01")) match=1;
        CloseHandle(meta);
        if(!match) continue;
        if(candidateCount)(*candidateCount)++;

        HANDLE h=CreateFileW(dd.DevicePath,GENERIC_READ|GENERIC_WRITE,FILE_SHARE_READ|FILE_SHARE_WRITE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
        if(h!=INVALID_HANDLE_VALUE){result=h;break;}
        if(lastOpenError)*lastOpenError=GetLastError();
    }
    pSetupDiDestroyDeviceInfoList(info);
    return result;
}
static HANDLE open_balance_board(void){return open_balance_board_ex(NULL,NULL);}

static BOOL send_report(HANDLE h,BYTE id,const BYTE* payload,DWORD n){
    BYTE r[22]; zmem(r,sizeof(r)); r[0]=id;
    for(DWORD i=0;i<n && i<21;i++) r[i+1]=payload[i];
    return pHidD_SetOutputReport(h,r,sizeof(r));
}

static BOOL write_register(HANDLE h,DWORD addr,const BYTE* data,BYTE n){
    BYTE p[21]; zmem(p,sizeof(p));
    p[0]=0x04; // register address space
    p[1]=(BYTE)((addr>>16)&0xFF); p[2]=(BYTE)((addr>>8)&0xFF); p[3]=(BYTE)(addr&0xFF);
    p[4]=n;
    for(BYTE i=0;i<n && i<16;i++) p[5+i]=data[i];
    return send_report(h,0x16,p,21);
}

static BOOL set_stream_mode(HANDLE h){
    BYTE mode[2]={0x04,0x32};
    return send_report(h,0x12,mode,2);
}

static BOOL init_stream(HANDLE h){
    // Standard extension init without encryption.
    BYTE v=0x55; if(!write_register(h,0xA400F0,&v,1)) return FALSE; Sleep(40);
    v=0x00; if(!write_register(h,0xA400FB,&v,1)) return FALSE; Sleep(60);
    BYTE led=0x10; send_report(h,0x11,&led,1); Sleep(20);
    return set_stream_mode(h);
}

typedef struct _RAW4 { float tr,br,tl,bl; } RAW4;
typedef struct _CALIB4 { RAW4 kg0,kg17,kg34; } CALIB4;

// Read extension-register bytes with output report 0x17 / input report 0x21.
// A 32-byte calibration read arrives as two 16-byte packets.
static int read_register_block(HANDLE h,DWORD addr,BYTE* out,DWORD size){
    if(size==0 || size>64) return 0;
    for(DWORD i=0;i<size;i++) out[i]=0;
    BYTE p[6]; zmem(p,sizeof(p));
    p[0]=0x04; // register address space
    p[1]=(BYTE)((addr>>16)&0xFF); p[2]=(BYTE)((addr>>8)&0xFF); p[3]=(BYTE)(addr&0xFF);
    p[4]=(BYTE)((size>>8)&0xFF); p[5]=(BYTE)(size&0xFF);
    if(!send_report(h,0x17,p,6)) return 0;

    DWORD received=0, baseLow=(addr&0xFFFFU);
    BYTE seen[64]; zmem(seen,sizeof(seen));
    BYTE b[22]; DWORD got=0;
    while(received<size){
        zmem(b,sizeof(b)); got=0;
        if(!ReadFile(h,b,sizeof(b),&got,NULL)) return 0;
        if(got<7) continue;
        if(b[0]!=0x21) continue;
        BYTE se=b[3]; BYTE err=(BYTE)(se&0x0F); DWORD n=(DWORD)((se>>4)+1);
        if(err!=0) return 0;
        DWORD off=((DWORD)b[4]<<8)|b[5];
        if(off<baseLow) continue;
        DWORD dst=off-baseLow;
        if(dst>=size) continue;
        if(n>16)n=16;
        for(DWORD i=0;i<n && dst+i<size;i++){
            out[dst+i]=b[6+i];
            if(!seen[dst+i]){seen[dst+i]=1;received++;}
        }
    }
    // Memory reads temporarily suspend normal data reporting; restore 0x32.
    Sleep(10); set_stream_mode(h); Sleep(20);
    return 1;
}

static int load_factory_calibration(HANDLE h,CALIB4* c){
    BYTE b[32];
    if(!read_register_block(h,0xA40020,b,32)) return 0;
    c->kg0.tr =(float)(((DWORD)b[4]<<8)|b[5]);
    c->kg0.br =(float)(((DWORD)b[6]<<8)|b[7]);
    c->kg0.tl =(float)(((DWORD)b[8]<<8)|b[9]);
    c->kg0.bl =(float)(((DWORD)b[10]<<8)|b[11]);
    c->kg17.tr=(float)(((DWORD)b[12]<<8)|b[13]);
    c->kg17.br=(float)(((DWORD)b[14]<<8)|b[15]);
    c->kg17.tl=(float)(((DWORD)b[16]<<8)|b[17]);
    c->kg17.bl=(float)(((DWORD)b[18]<<8)|b[19]);
    c->kg34.tr=(float)(((DWORD)b[20]<<8)|b[21]);
    c->kg34.br=(float)(((DWORD)b[22]<<8)|b[23]);
    c->kg34.tl=(float)(((DWORD)b[24]<<8)|b[25]);
    c->kg34.bl=(float)(((DWORD)b[26]<<8)|b[27]);
    // Sanity check each channel: 0kg < 17kg < 34kg.
    if(!(c->kg0.tr<c->kg17.tr && c->kg17.tr<c->kg34.tr))return 0;
    if(!(c->kg0.br<c->kg17.br && c->kg17.br<c->kg34.br))return 0;
    if(!(c->kg0.tl<c->kg17.tl && c->kg17.tl<c->kg34.tl))return 0;
    if(!(c->kg0.bl<c->kg17.bl && c->kg17.bl<c->kg34.bl))return 0;
    return 1;
}

static int read_sample(HANDLE h, RAW4* out){
    BYTE b[22]; DWORD got=0;
    for(;;){
        zmem(b,sizeof(b)); got=0;
        if(!ReadFile(h,b,sizeof(b),&got,NULL)) return -1;
        if(got<11) continue;
        if(b[0]==0x20){ // status event disables data reporting; restore mode.
            set_stream_mode(h); continue;
        }
        if(b[0]!=0x32) continue;
        // Balance Board extension byte order: TR, BR, TL, BL (big-endian).
        out->tr=(float)(((DWORD)b[3]<<8)|b[4]);
        out->br=(float)(((DWORD)b[5]<<8)|b[6]);
        out->tl=(float)(((DWORD)b[7]<<8)|b[8]);
        out->bl=(float)(((DWORD)b[9]<<8)|b[10]);
        return 1;
    }
}

static int collect_zero(HANDLE h, RAW4* z){
    RAW4 s; z->tr=z->br=z->tl=z->bl=0.0f; int count=0;
    // discard warm-up packets
    for(int i=0;i<12;i++) if(read_sample(h,&s)<0) return 0;
    for(int i=0;i<45;i++){
        if(read_sample(h,&s)<0) return 0;
        z->tr+=s.tr; z->br+=s.br; z->tl+=s.tl; z->bl+=s.bl; ++count;
    }
    if(!count) return 0;
    z->tr/=count; z->br/=count; z->tl/=count; z->bl/=count;
    return 1;
}

static float sensor_raw_to_kg(float raw,float c0,float c17,float c34){
    if(c17<=c0+1.0f || c34<=c17+1.0f) return 0.0f;
    if(raw<=c0) return 0.0f;
    if(raw<c17) return 17.0f*(raw-c0)/(c17-c0);
    return 17.0f + 17.0f*(raw-c17)/(c34-c17);
}

static void raw4_to_kg(const RAW4* raw,const CALIB4* c,RAW4* kg){
    kg->tr=sensor_raw_to_kg(raw->tr,c->kg0.tr,c->kg17.tr,c->kg34.tr);
    kg->br=sensor_raw_to_kg(raw->br,c->kg0.br,c->kg17.br,c->kg34.br);
    kg->tl=sensor_raw_to_kg(raw->tl,c->kg0.tl,c->kg17.tl,c->kg34.tl);
    kg->bl=sensor_raw_to_kg(raw->bl,c->kg0.bl,c->kg17.bl,c->kg34.bl);
}

static void compute_weight_state(const RAW4* raw,const CALIB4* c,const RAW4* tareKg,RAW4* kg,float* total,float* x,float* y){
    raw4_to_kg(raw,c,kg);
    kg->tr-=tareKg->tr;if(kg->tr<0)kg->tr=0;
    kg->br-=tareKg->br;if(kg->br<0)kg->br=0;
    kg->tl-=tareKg->tl;if(kg->tl<0)kg->tl=0;
    kg->bl-=tareKg->bl;if(kg->bl<0)kg->bl=0;
    float t=kg->tr+kg->br+kg->tl+kg->bl; *total=t;
    if(t<0.05f){*x=0;*y=0;return;}
    float right=kg->tr+kg->br, left=kg->tl+kg->bl, front=kg->tr+kg->tl, back=kg->br+kg->bl;
    *x=(right-left)/t;
    *y=(front-back)/t;
}


// ---------- Balance Maze game ----------
#define VK_SPACE 0x20
#define VK_LEFT  0x25
#define VK_UP    0x26
#define VK_RIGHT 0x27
#define VK_DOWN  0x28
#define VK_R     0x52
#define ID_BTN_RESET 1003
#define ID_BTN_MODE 1004
#define MAZE_W 17
#define MAZE_H 15
#define CELL 34
#define BOARD_LEFT 24
#define BOARD_TOP 86
#define DIR_NONE 0
#define DIR_UP 1
#define DIR_RIGHT 2
#define DIR_DOWN 3
#define DIR_LEFT 4
#define RGBX(r,g,b) ((COLORREF)(((BYTE)(r)) | ((DWORD)((BYTE)(g))<<8) | ((DWORD)((BYTE)(b))<<16)))

static const char* g_template[MAZE_H]={
"#################",
"#.......#.......#",
"#.###.#.#.#.###.#",
"#.#...#...#...#.#",
"#.#.#####.#####.#",
"#...#...#.#...#.#",
"###.#.#.#.#.#.###",
"#...#.#..S..#...#",
"###.#.#.#.#.#.###",
"#...#...#.#...#.#",
"#.#.#####.#####.#",
"#.#...#...#...#.#",
"#.###.#.#.#.###.#",
"#.......#.......#",
"#################"};

static HWND g_hwnd=NULL,g_btnCenter=NULL,g_btnReset=NULL,g_btnMode=NULL;
static int g_running=1,g_centered=0,g_weightPresent=0,g_gameStarted=0,g_manualPaused=0,g_cleared=0,g_catMode=0;
static float g_total=0,g_x=0,g_y=0,g_centerX=0,g_centerY=0;
static float g_kgTR=0,g_kgBR=0,g_kgTL=0,g_kgBL=0;
static const float GAME_WEIGHT_THRESHOLD=5.0f;
static const float DIR_THRESHOLD=0.10f;
static BYTE g_dots[MAZE_H][MAZE_W];
static int g_px=9,g_py=7,g_dir=DIR_NONE,g_wanted=DIR_NONE,g_dotsLeft=0,g_score=0;
static UINT64 g_startTick=0,g_finishTick=0,g_lastMoveTick=0;
static const DWORD MOVE_MS=175;

static void draw_line_text(HDC dc,int x,int y,int w,const WCHAR* text){RECT r={x,y,x+w,y+25};DrawTextW(dc,text,-1,&r,DT_LEFT|DT_SINGLELINE|DT_VCENTER);}
static void draw_center_text(HDC dc,int x,int y,int w,const WCHAR* text){RECT r={x,y,x+w,y+28};DrawTextW(dc,text,-1,&r,DT_CENTER|DT_SINGLELINE|DT_VCENTER);}
static int map_open(int x,int y){return x>=0&&x<MAZE_W&&y>=0&&y<MAZE_H&&g_template[y][x]!='#';}
static int ddx(int d){return d==DIR_RIGHT?1:(d==DIR_LEFT?-1:0);}
static int ddy(int d){return d==DIR_DOWN?1:(d==DIR_UP?-1:0);}
static int can_go(int x,int y,int d){if(d==DIR_NONE)return 0;return map_open(x+ddx(d),y+ddy(d));}
static const WCHAR* dir_name(int d){if(d==DIR_UP)return L"上";if(d==DIR_RIGHT)return L"右";if(d==DIR_DOWN)return L"下";if(d==DIR_LEFT)return L"左";return L"なし";}
static const char* dir_ascii(int d){if(d==DIR_UP)return "UP";if(d==DIR_RIGHT)return "RIGHT";if(d==DIR_DOWN)return "DOWN";if(d==DIR_LEFT)return "LEFT";return "NONE";}

// ---------- CSV logging ----------
static HANDLE g_sensorLog=INVALID_HANDLE_VALUE,g_eventLog=INVALID_HANDLE_VALUE,g_summaryLog=INVALID_HANDLE_VALUE;
static int g_loggingReady=0,g_logWriteError=0,g_runId=0,g_runSummaryWritten=0,g_runActive=0,g_inputPhysicalDir=DIR_NONE;
static WCHAR g_logDir[720],g_logSessionName[48];
static UINT64 g_logBaseTick=0,g_lastSensorLogTick=0,g_lastStatsTick=0;
static const DWORD SENSOR_LOG_MS=50; // approximately 20 Hz

typedef struct _RUNSTATS {
    UINT64 activeMs,boardOffMs,pausedMs;
    float weightedTotal,weightedLeftPct,weightedRightPct;
    float maxLeftPct,maxRightPct,maxAbsDx,maxAbsDy;
    DWORD inputCount[5],dotsCollected;
    float rightInputRightPctSum,leftInputLeftPctSum;
    float rightInputDxPctSum,leftInputDxPctSum;
    float maxRightInputDxPct,maxLeftInputDxPct;
    DWORD rightInputLoadCount,leftInputLoadCount;
    DWORD rightCycles,leftCycles;
    UINT64 rightReturnMsSum,leftReturnMsSum;
} RUNSTATS;
static RUNSTATS g_stats;
// A load cycle is: center -> >=10% lateral excursion -> stay within +/-5% of calibrated center for >=0.2 s.
static int g_cycleState=DIR_NONE;
static UINT64 g_cycleStartTick=0,g_cycleCenterTick=0;
static const float CYCLE_OUT_THRESHOLD=0.10f;
static const float CYCLE_CENTER_THRESHOLD=0.05f;
static const DWORD CYCLE_CENTER_STABLE_MS=200;

static char* cappend(char* d,const char* s){while(*s)*d++=*s++;*d=0;return d;}
static char* cappend_u64(char* d,UINT64 v){char b[32];int i=0;if(v==0){*d++='0';*d=0;return d;}while(v&&i<31){b[i++]=(char)('0'+(v%10));v/=10;}while(i)*d++=b[--i];*d=0;return d;}
static char* cappend_u32(char* d,DWORD v){return cappend_u64(d,(UINT64)v);}
static char* cappend_fixed3(char* d,float v){
    if(v<0){*d++='-';v=-v;} DWORD whole=(DWORD)v; float rem=v-(float)whole; DWORD frac=(DWORD)(rem*1000.0f+0.5f);if(frac>=1000){whole++;frac-=1000;}
    d=cappend_u32(d,whole);*d++='.';*d++=(char)('0'+(frac/100)%10);*d++=(char)('0'+(frac/10)%10);*d++=(char)('0'+frac%10);*d=0;return d;
}
static WCHAR* wappend_pad2(WCHAR* d,DWORD v){*d++=(WCHAR)('0'+((v/10)%10));*d++=(WCHAR)('0'+(v%10));*d=0;return d;}
static WCHAR* wappend_pad3(WCHAR* d,DWORD v){*d++=(WCHAR)('0'+((v/100)%10));*d++=(WCHAR)('0'+((v/10)%10));*d++=(WCHAR)('0'+(v%10));*d=0;return d;}
static WCHAR* wappend_pad4(WCHAR* d,DWORD v){*d++=(WCHAR)('0'+((v/1000)%10));*d++=(WCHAR)('0'+((v/100)%10));*d++=(WCHAR)('0'+((v/10)%10));*d++=(WCHAR)('0'+(v%10));*d=0;return d;}
static DWORD cstrlen32(const char* s){DWORD n=0;while(s[n])n++;return n;}
static int file_write_ascii(HANDLE h,const char* s){if(h==INVALID_HANDLE_VALUE||!pWriteFile)return 0;DWORD n=cstrlen32(s),w=0;if(!pWriteFile(h,s,n,&w,NULL)||w!=n){g_logWriteError=1;return 0;}return 1;}
static int make_log_path(WCHAR* out,const WCHAR* file){WCHAR* d=out;for(const WCHAR* s=g_logDir;*s&&d<out+710;)*d++=*s++;*d++='\\';for(const WCHAR* s=file;*s&&d<out+718;)*d++=*s++;*d=0;return 1;}

static int init_logging(void){
    HMODULE k=GetModuleHandleW(L"kernel32.dll");if(!k)return 0;
    pWriteFile=(PFN_WriteFile)GetProcAddress(k,"WriteFile");pGetModuleFileNameW=(PFN_GetModuleFileNameW)GetProcAddress(k,"GetModuleFileNameW");
    pCreateDirectoryW=(PFN_CreateDirectoryW)GetProcAddress(k,"CreateDirectoryW");pGetLocalTime=(PFN_GetLocalTime)GetProcAddress(k,"GetLocalTime");
    if(!pWriteFile||!pGetModuleFileNameW||!pCreateDirectoryW||!pGetLocalTime)return 0;
    WCHAR exe[640];DWORD n=pGetModuleFileNameW(NULL,exe,640);if(n==0||n>=639)return 0;int last=-1;for(DWORD i=0;i<n;i++)if(exe[i]=='\\'||exe[i]=='/')last=(int)i;
    WCHAR base[700];WCHAR* d=base;if(last>=0){for(int i=0;i<=last&&d<base+680;i++)*d++=exe[i];} *d=0;d=append(d,L"BalanceMaze_logs");
    pCreateDirectoryW(base,NULL); // existing directory is fine
    SYSTEMTIME st;zmem(&st,sizeof(st));pGetLocalTime(&st);d=g_logSessionName;d=wappend_pad4(d,st.wYear);d=wappend_pad2(d,st.wMonth);d=wappend_pad2(d,st.wDay);*d++='_';*d=0;d=wappend_pad2(d,st.wHour);d=wappend_pad2(d,st.wMinute);d=wappend_pad2(d,st.wSecond);*d++='_';*d=0;d=wappend_pad3(d,st.wMilliseconds);
    d=g_logDir;for(WCHAR* s=base;*s&&d<g_logDir+680;)*d++=*s++;*d++='\\';for(WCHAR* s=g_logSessionName;*s&&d<g_logDir+718;)*d++=*s++;*d=0;
    if(!pCreateDirectoryW(g_logDir,NULL) && GetLastError()!=183U)return 0;
    WCHAR p[760];make_log_path(p,L"sensor_log.csv");g_sensorLog=CreateFileW(p,GENERIC_WRITE,FILE_SHARE_READ,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    make_log_path(p,L"event_log.csv");g_eventLog=CreateFileW(p,GENERIC_WRITE,FILE_SHARE_READ,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    make_log_path(p,L"summary.csv");g_summaryLog=CreateFileW(p,GENERIC_WRITE,FILE_SHARE_READ,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
    if(g_sensorLog==INVALID_HANDLE_VALUE||g_eventLog==INVALID_HANDLE_VALUE||g_summaryLog==INVALID_HANDLE_VALUE){if(g_sensorLog!=INVALID_HANDLE_VALUE)CloseHandle(g_sensorLog);if(g_eventLog!=INVALID_HANDLE_VALUE)CloseHandle(g_eventLog);if(g_summaryLog!=INVALID_HANDLE_VALUE)CloseHandle(g_summaryLog);return 0;}
    file_write_ascii(g_sensorLog,"time_ms,run_id,raw_tl,raw_tr,raw_bl,raw_br,tl_kg,tr_kg,bl_kg,br_kg,total_kg,left_pct,right_pct,front_pct,back_pct,cop_x_pct,cop_y_pct,center_dx_pct,center_dy_pct,weight_present,game_started,paused,cleared,player_x,player_y,direction,wanted,score,dots_left\r\n");
    file_write_ascii(g_eventLog,"time_ms,run_id,event,direction,player_x,player_y,total_kg,left_pct,right_pct,front_pct,back_pct,cop_x_pct,cop_y_pct,center_dx_pct,center_dy_pct,score,dots_left\r\n");
    file_write_ascii(g_summaryLog,"run_id,end_reason,elapsed_s,active_play_s,completed,score,dots_collected,avg_total_kg,avg_left_pct,avg_right_pct,max_left_pct,max_right_pct,left_ge60_s,right_ge60_s,max_abs_center_dx_pct,max_abs_center_dy_pct,input_up,input_right,input_down,input_left,avg_right_pct_on_right_input,avg_left_pct_on_left_input,avg_right_input_center_shift_pct,avg_left_input_center_shift_pct,max_right_input_center_shift_pct,max_left_input_center_shift_pct,right_load_cycles,left_load_cycles,avg_right_return_s,avg_left_return_s,board_off_s,paused_s\r\n");
    g_logBaseTick=GetTickCount64();g_lastSensorLogTick=0;g_loggingReady=1;return 1;
}

static void current_pcts(float* leftPct,float* rightPct,float* frontPct,float* backPct){
    float left=g_kgTL+g_kgBL,right=g_kgTR+g_kgBR,front=g_kgTL+g_kgTR,back=g_kgBL+g_kgBR,t=left+right;
    if(t>0.05f){*leftPct=left*100.0f/t;*rightPct=right*100.0f/t;*frontPct=front*100.0f/t;*backPct=back*100.0f/t;}else{*leftPct=*rightPct=*frontPct=*backPct=0;}
}
static void log_event_at(UINT64 now,const char* ev,int direction){
    if(!g_loggingReady)return;float lp,rp,fp,bp;current_pcts(&lp,&rp,&fp,&bp);char b[640],*d=b;d=cappend_u64(d,now-g_logBaseTick);*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_runId);*d++=',';*d=0;d=cappend(d,ev);*d++=',';*d=0;d=cappend(d,dir_ascii(direction));*d++=',';*d=0;
    d=cappend_u32(d,(DWORD)g_px);*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_py);*d++=',';*d=0;d=cappend_fixed3(d,g_total);*d++=',';*d=0;d=cappend_fixed3(d,lp);*d++=',';*d=0;d=cappend_fixed3(d,rp);*d++=',';*d=0;d=cappend_fixed3(d,fp);*d++=',';*d=0;d=cappend_fixed3(d,bp);*d++=',';*d=0;
    d=cappend_fixed3(d,g_x*100.0f);*d++=',';*d=0;d=cappend_fixed3(d,g_y*100.0f);*d++=',';*d=0;d=cappend_fixed3(d,g_centered?(g_x-g_centerX)*100.0f:0.0f);*d++=',';*d=0;d=cappend_fixed3(d,g_centered?(g_y-g_centerY)*100.0f:0.0f);*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_score);*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_dotsLeft);d=cappend(d,"\r\n");file_write_ascii(g_eventLog,b);
}
static void reset_stats(UINT64 now){zmem(&g_stats,sizeof(g_stats));g_lastStatsTick=now;g_runSummaryWritten=0;g_inputPhysicalDir=DIR_NONE;g_cycleState=DIR_NONE;g_cycleStartTick=0;g_cycleCenterTick=0;}
static void update_stats_and_sensor_log(const RAW4* raw,UINT64 now){
    if(g_runActive){UINT64 dt=(g_lastStatsTick&&now>g_lastStatsTick)?now-g_lastStatsTick:0;if(dt>500)dt=500;float lp,rp,fp,bp;current_pcts(&lp,&rp,&fp,&bp);
        if(!g_weightPresent)g_stats.boardOffMs+=dt;else if(g_manualPaused)g_stats.pausedMs+=dt;else{g_stats.activeMs+=dt;g_stats.weightedTotal+=g_total*(float)dt;g_stats.weightedLeftPct+=lp*(float)dt;g_stats.weightedRightPct+=rp*(float)dt;if(lp>g_stats.maxLeftPct)g_stats.maxLeftPct=lp;if(rp>g_stats.maxRightPct)g_stats.maxRightPct=rp;
            float adx=f_abs((g_x-g_centerX)*100.0f),ady=f_abs((g_y-g_centerY)*100.0f);if(adx>g_stats.maxAbsDx)g_stats.maxAbsDx=adx;if(ady>g_stats.maxAbsDy)g_stats.maxAbsDy=ady;}
    }
    g_lastStatsTick=now;
    // run_id 0 is the pre-run standing baseline. Once a run ends, stop run-specific sensor rows until a new run starts.
    if(!g_loggingReady||(g_runId>0&&!g_runActive)||now-g_lastSensorLogTick<SENSOR_LOG_MS)return;g_lastSensorLogTick=now;float lp,rp,fp,bp;current_pcts(&lp,&rp,&fp,&bp);char b[900],*d=b;
    d=cappend_u64(d,now-g_logBaseTick);*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_runId);*d++=',';*d=0;d=cappend_fixed3(d,raw->tl);*d++=',';*d=0;d=cappend_fixed3(d,raw->tr);*d++=',';*d=0;d=cappend_fixed3(d,raw->bl);*d++=',';*d=0;d=cappend_fixed3(d,raw->br);*d++=',';*d=0;
    d=cappend_fixed3(d,g_kgTL);*d++=',';*d=0;d=cappend_fixed3(d,g_kgTR);*d++=',';*d=0;d=cappend_fixed3(d,g_kgBL);*d++=',';*d=0;d=cappend_fixed3(d,g_kgBR);*d++=',';*d=0;d=cappend_fixed3(d,g_total);*d++=',';*d=0;d=cappend_fixed3(d,lp);*d++=',';*d=0;d=cappend_fixed3(d,rp);*d++=',';*d=0;d=cappend_fixed3(d,fp);*d++=',';*d=0;d=cappend_fixed3(d,bp);*d++=',';*d=0;
    d=cappend_fixed3(d,g_x*100.0f);*d++=',';*d=0;d=cappend_fixed3(d,g_y*100.0f);*d++=',';*d=0;d=cappend_fixed3(d,g_centered?(g_x-g_centerX)*100.0f:0.0f);*d++=',';*d=0;d=cappend_fixed3(d,g_centered?(g_y-g_centerY)*100.0f:0.0f);*d++=',';*d=0;
    d=cappend_u32(d,(DWORD)g_weightPresent);*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_gameStarted);*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_manualPaused);*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_cleared);*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_px);*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_py);*d++=',';*d=0;d=cappend(d,dir_ascii(g_dir));*d++=',';*d=0;d=cappend(d,dir_ascii(g_wanted));*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_score);*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_dotsLeft);d=cappend(d,"\r\n");file_write_ascii(g_sensorLog,b);
}
// Separate threshold-time counters are kept outside RUNSTATS to retain compact struct layout.
static UINT64 g_left60Ms=0,g_right60Ms=0;
static void update_threshold_times(UINT64 dt){if(!g_runActive||!g_weightPresent||g_manualPaused)return;float lp,rp,fp,bp;current_pcts(&lp,&rp,&fp,&bp);if(lp>=60.0f)g_left60Ms+=dt;if(rp>=60.0f)g_right60Ms+=dt;}
static void update_load_cycles(UINT64 now){
    if(!g_runActive||!g_centered||!g_weightPresent||g_manualPaused){g_cycleState=DIR_NONE;g_cycleStartTick=0;g_cycleCenterTick=0;return;}
    float dx=g_x-g_centerX,adx=f_abs(dx);
    if(g_cycleState==DIR_NONE){
        if(dx>=CYCLE_OUT_THRESHOLD){g_cycleState=DIR_RIGHT;g_cycleStartTick=now;g_cycleCenterTick=0;}
        else if(dx<=-CYCLE_OUT_THRESHOLD){g_cycleState=DIR_LEFT;g_cycleStartTick=now;g_cycleCenterTick=0;}
        return;
    }

    // If the person crosses directly into the opposite excursion without stabilizing at center,
    // discard the incomplete cycle and start timing the new side.
    if(g_cycleState==DIR_RIGHT && dx<=-CYCLE_OUT_THRESHOLD){g_cycleState=DIR_LEFT;g_cycleStartTick=now;g_cycleCenterTick=0;return;}
    if(g_cycleState==DIR_LEFT && dx>=CYCLE_OUT_THRESHOLD){g_cycleState=DIR_RIGHT;g_cycleStartTick=now;g_cycleCenterTick=0;return;}

    if(adx<=CYCLE_CENTER_THRESHOLD){
        if(!g_cycleCenterTick)g_cycleCenterTick=now;
        if(now>=g_cycleCenterTick && now-g_cycleCenterTick>=CYCLE_CENTER_STABLE_MS){
            if(g_cycleState==DIR_RIGHT){g_stats.rightCycles++;if(g_cycleStartTick&&now>=g_cycleStartTick)g_stats.rightReturnMsSum+=now-g_cycleStartTick;}
            else if(g_cycleState==DIR_LEFT){g_stats.leftCycles++;if(g_cycleStartTick&&now>=g_cycleStartTick)g_stats.leftReturnMsSum+=now-g_cycleStartTick;}
            g_cycleState=DIR_NONE;g_cycleStartTick=0;g_cycleCenterTick=0;return;
        }
    }else g_cycleCenterTick=0;
}
static void write_run_summary(UINT64 now,const char* reason){
    if(!g_loggingReady||!g_gameStarted||g_runSummaryWritten)return;char b[1100],*d=b;float active=(float)g_stats.activeMs;float avgT=active>0?g_stats.weightedTotal/active:0,avgL=active>0?g_stats.weightedLeftPct/active:0,avgR=active>0?g_stats.weightedRightPct/active:0;UINT64 end=g_cleared&&g_finishTick?g_finishTick:now;float elapsed=g_startTick&&end>=g_startTick?(float)(end-g_startTick)/1000.0f:0;
    float avgRightOnRight=g_stats.rightInputLoadCount?g_stats.rightInputRightPctSum/(float)g_stats.rightInputLoadCount:0.0f;
    float avgLeftOnLeft=g_stats.leftInputLoadCount?g_stats.leftInputLeftPctSum/(float)g_stats.leftInputLoadCount:0.0f;
    float avgRightShift=g_stats.rightInputLoadCount?g_stats.rightInputDxPctSum/(float)g_stats.rightInputLoadCount:0.0f;
    float avgLeftShift=g_stats.leftInputLoadCount?g_stats.leftInputDxPctSum/(float)g_stats.leftInputLoadCount:0.0f;
    float avgRightReturn=g_stats.rightCycles?(float)g_stats.rightReturnMsSum/(float)g_stats.rightCycles/1000.0f:0.0f;
    float avgLeftReturn=g_stats.leftCycles?(float)g_stats.leftReturnMsSum/(float)g_stats.leftCycles/1000.0f:0.0f;
    d=cappend_u32(d,(DWORD)g_runId);*d++=',';*d=0;d=cappend(d,reason);*d++=',';*d=0;d=cappend_fixed3(d,elapsed);*d++=',';*d=0;d=cappend_fixed3(d,(float)g_stats.activeMs/1000.0f);*d++=',';*d=0;d=cappend_u32(d,(DWORD)(g_cleared?1:0));*d++=',';*d=0;d=cappend_u32(d,(DWORD)g_score);*d++=',';*d=0;d=cappend_u32(d,g_stats.dotsCollected);*d++=',';*d=0;d=cappend_fixed3(d,avgT);*d++=',';*d=0;d=cappend_fixed3(d,avgL);*d++=',';*d=0;d=cappend_fixed3(d,avgR);*d++=',';*d=0;d=cappend_fixed3(d,g_stats.maxLeftPct);*d++=',';*d=0;d=cappend_fixed3(d,g_stats.maxRightPct);*d++=',';*d=0;d=cappend_fixed3(d,(float)g_left60Ms/1000.0f);*d++=',';*d=0;d=cappend_fixed3(d,(float)g_right60Ms/1000.0f);*d++=',';*d=0;d=cappend_fixed3(d,g_stats.maxAbsDx);*d++=',';*d=0;d=cappend_fixed3(d,g_stats.maxAbsDy);*d++=',';*d=0;
    d=cappend_u32(d,g_stats.inputCount[DIR_UP]);*d++=',';*d=0;d=cappend_u32(d,g_stats.inputCount[DIR_RIGHT]);*d++=',';*d=0;d=cappend_u32(d,g_stats.inputCount[DIR_DOWN]);*d++=',';*d=0;d=cappend_u32(d,g_stats.inputCount[DIR_LEFT]);*d++=',';*d=0;
    d=cappend_fixed3(d,avgRightOnRight);*d++=',';*d=0;d=cappend_fixed3(d,avgLeftOnLeft);*d++=',';*d=0;
    d=cappend_fixed3(d,avgRightShift);*d++=',';*d=0;d=cappend_fixed3(d,avgLeftShift);*d++=',';*d=0;
    d=cappend_fixed3(d,g_stats.maxRightInputDxPct);*d++=',';*d=0;d=cappend_fixed3(d,g_stats.maxLeftInputDxPct);*d++=',';*d=0;
    d=cappend_u32(d,g_stats.rightCycles);*d++=',';*d=0;d=cappend_u32(d,g_stats.leftCycles);*d++=',';*d=0;d=cappend_fixed3(d,avgRightReturn);*d++=',';*d=0;d=cappend_fixed3(d,avgLeftReturn);*d++=',';*d=0;
    d=cappend_fixed3(d,(float)g_stats.boardOffMs/1000.0f);*d++=',';*d=0;d=cappend_fixed3(d,(float)g_stats.pausedMs/1000.0f);d=cappend(d,"\r\n");file_write_ascii(g_summaryLog,b);
    log_event_at(now,"RUN_END",DIR_NONE);g_runSummaryWritten=1;g_runActive=0;g_inputPhysicalDir=DIR_NONE;g_cycleState=DIR_NONE;g_cycleStartTick=0;g_cycleCenterTick=0;
}
static void close_logging(UINT64 now,const char* reason){if(g_runActive&&!g_runSummaryWritten)write_run_summary(now,reason);if(g_sensorLog!=INVALID_HANDLE_VALUE){CloseHandle(g_sensorLog);g_sensorLog=INVALID_HANDLE_VALUE;}if(g_eventLog!=INVALID_HANDLE_VALUE){CloseHandle(g_eventLog);g_eventLog=INVALID_HANDLE_VALUE;}if(g_summaryLog!=INVALID_HANDLE_VALUE){CloseHandle(g_summaryLog);g_summaryLog=INVALID_HANDLE_VALUE;}g_loggingReady=0;}

// Persistent off-screen buffer.  The whole frame is rendered here first and then
// copied to the window in one BitBlt, preventing the white erase/draw flash.
static HDC g_backDC=NULL;
static HGDIOBJ g_backBitmap=NULL;
static HGDIOBJ g_backOldBitmap=NULL;
static int g_backW=0,g_backH=0;

static int ensure_backbuffer(HDC screen,int w,int h){
    if(g_backDC && g_backBitmap && g_backW==w && g_backH==h)return 1;
    if(g_backDC){
        if(g_backOldBitmap)SelectObject(g_backDC,g_backOldBitmap);
        if(g_backBitmap)DeleteObject(g_backBitmap);
        DeleteDC(g_backDC);
        g_backDC=NULL;g_backBitmap=NULL;g_backOldBitmap=NULL;g_backW=g_backH=0;
    }
    g_backDC=CreateCompatibleDC(screen);if(!g_backDC)return 0;
    g_backBitmap=CreateCompatibleBitmap(screen,w,h);if(!g_backBitmap){DeleteDC(g_backDC);g_backDC=NULL;return 0;}
    g_backOldBitmap=SelectObject(g_backDC,g_backBitmap);g_backW=w;g_backH=h;return 1;
}
static void free_backbuffer(void){
    if(!g_backDC)return;
    if(g_backOldBitmap)SelectObject(g_backDC,g_backOldBitmap);
    if(g_backBitmap)DeleteObject(g_backBitmap);
    DeleteDC(g_backDC);g_backDC=NULL;g_backBitmap=NULL;g_backOldBitmap=NULL;g_backW=g_backH=0;
}

static void reset_game_state(void){
    g_dotsLeft=0;g_score=0;g_px=9;g_py=7;g_dir=DIR_NONE;g_wanted=DIR_NONE;g_cleared=0;g_finishTick=0;
    for(int y=0;y<MAZE_H;y++)for(int x=0;x<MAZE_W;x++){g_dots[y][x]=(g_template[y][x]=='.')?1:0;if(g_dots[y][x])g_dotsLeft++;}
    g_lastMoveTick=GetTickCount64();
}
static void begin_new_run(void){UINT64 now=GetTickCount64();g_runId++;reset_game_state();g_startTick=now;g_lastMoveTick=now;g_gameStarted=1;g_runActive=1;g_manualPaused=0;g_left60Ms=g_right60Ms=0;reset_stats(now);log_event_at(now,"RUN_START",DIR_NONE);}
static void restart_run(void){UINT64 now=GetTickCount64();if(g_runActive&&!g_runSummaryWritten)write_run_summary(now,"restart");if(g_centered)begin_new_run();else{reset_game_state();g_gameStarted=0;g_runActive=0;}if(g_hwnd)InvalidateRect(g_hwnd,NULL,FALSE);}

static void set_center_start(HWND hwnd){
    if(!g_weightPresent){MessageBoxW(hwnd,L"ボードに足を置き、荷重してから中央設定してください。",L"Balance Maze v0.4.1",MB_OK|MB_ICONWARNING);return;}
    g_centerX=g_x;g_centerY=g_y;g_centered=1;g_wanted=DIR_NONE;g_dir=DIR_NONE;g_inputPhysicalDir=DIR_NONE;
    if(!g_gameStarted)begin_new_run();
    if(g_runActive)log_event_at(GetTickCount64(),"CENTER_SET",DIR_NONE);SetWindowTextW(g_btnCenter,L"現在位置を中央に再設定");InvalidateRect(hwnd,NULL,FALSE);
}

static void update_board_state(const RAW4* kg,float total,float x,float y){
    g_total=total;g_weightPresent=total>GAME_WEIGHT_THRESHOLD;g_x=x;g_y=y;
    g_kgTR=kg->tr;g_kgBR=kg->br;g_kgTL=kg->tl;g_kgBL=kg->bl;
}

static void choose_direction_from_balance(void){
    if(!g_runActive||!g_centered||!g_weightPresent){g_inputPhysicalDir=DIR_NONE;return;}
    float dx=g_x-g_centerX,dy=g_y-g_centerY;float ax=f_abs(dx),ay=f_abs(dy);int nd=DIR_NONE;
    if(ax>=ay && ax>DIR_THRESHOLD)nd=dx>0?DIR_RIGHT:DIR_LEFT;else if(ay>ax && ay>DIR_THRESHOLD)nd=dy>0?DIR_UP:DIR_DOWN;
    int key=DIR_NONE;if(pGetAsyncKeyState(VK_LEFT)&0x8000)key=DIR_LEFT;if(pGetAsyncKeyState(VK_RIGHT)&0x8000)key=DIR_RIGHT;if(pGetAsyncKeyState(VK_UP)&0x8000)key=DIR_UP;if(pGetAsyncKeyState(VK_DOWN)&0x8000)key=DIR_DOWN;if(key!=DIR_NONE)nd=key;
    if(nd!=g_inputPhysicalDir){g_inputPhysicalDir=nd;if(nd!=DIR_NONE){g_wanted=nd;if(g_runActive){float lp,rp,fp,bp;current_pcts(&lp,&rp,&fp,&bp);g_stats.inputCount[nd]++;if(nd==DIR_RIGHT){float shift=(g_x-g_centerX)*100.0f;if(shift<0)shift=0;g_stats.rightInputRightPctSum+=rp;g_stats.rightInputDxPctSum+=shift;if(shift>g_stats.maxRightInputDxPct)g_stats.maxRightInputDxPct=shift;g_stats.rightInputLoadCount++;}else if(nd==DIR_LEFT){float shift=(g_centerX-g_x)*100.0f;if(shift<0)shift=0;g_stats.leftInputLeftPctSum+=lp;g_stats.leftInputDxPctSum+=shift;if(shift>g_stats.maxLeftInputDxPct)g_stats.maxLeftInputDxPct=shift;g_stats.leftInputLoadCount++;}log_event_at(GetTickCount64(),"DIRECTION_INPUT",nd);}}}
    // Center means no new command; the last requested direction is retained.
}

static void game_step(UINT64 now){
    if(!g_runActive||g_manualPaused||g_cleared||!g_weightPresent)return;if(now-g_lastMoveTick<MOVE_MS)return;g_lastMoveTick=now;
    if(can_go(g_px,g_py,g_wanted)){if(g_dir!=g_wanted){g_dir=g_wanted;log_event_at(now,"TURN_SUCCESS",g_dir);}else g_dir=g_wanted;}
    if(!can_go(g_px,g_py,g_dir))return;g_px+=ddx(g_dir);g_py+=ddy(g_dir);
    if(g_dots[g_py][g_px]){g_dots[g_py][g_px]=0;g_dotsLeft--;g_score+=10;g_stats.dotsCollected++;log_event_at(now,"DOT_PICKUP",g_dir);}
    if(g_dotsLeft<=0){g_cleared=1;g_finishTick=now;log_event_at(now,"CLEAR",g_dir);write_run_summary(now,"clear");pMessageBeep(MB_ICONINFORMATION);}
}

static void draw_maze(HDC dc){
    HBRUSH bg=CreateSolidBrush(g_catMode?RGBX(255,239,248):RGBX(8,10,18));RECT pr={BOARD_LEFT,BOARD_TOP,BOARD_LEFT+MAZE_W*CELL,BOARD_TOP+MAZE_H*CELL};FillRect(dc,&pr,bg);DeleteObject(bg);
    HBRUSH wall=CreateSolidBrush(g_catMode?RGBX(190,118,183):RGBX(30,65,190));
    HBRUSH dot=CreateSolidBrush(g_catMode?RGBX(255,174,91):RGBX(255,220,110));
    for(int y=0;y<MAZE_H;y++)for(int x=0;x<MAZE_W;x++){
        int l=BOARD_LEFT+x*CELL,t=BOARD_TOP+y*CELL;
        if(g_template[y][x]=='#'){RECT r={l+2,t+2,l+CELL-2,t+CELL-2};FillRect(dc,&r,wall);}
        else if(g_dots[y][x]){
            HGDIOBJ old=SelectObject(dc,dot);int cx=l+CELL/2,cy=t+CELL/2;
            if(g_catMode){Ellipse(dc,cx-5,cy,cx+5,cy+6);Ellipse(dc,cx-8,cy-6,cx-3,cy-1);Ellipse(dc,cx-2,cy-9,cx+3,cy-4);Ellipse(dc,cx+4,cy-6,cx+9,cy-1);}
            else Ellipse(dc,cx-3,cy-3,cx+4,cy+4);
            SelectObject(dc,old);
        }
    }
    DeleteObject(wall);DeleteObject(dot);
    HBRUSH player=CreateSolidBrush(g_catMode?RGBX(255,190,112):RGBX(75,225,155));HGDIOBJ old=SelectObject(dc,player);
    int pcx=BOARD_LEFT+g_px*CELL+CELL/2,pcy=BOARD_TOP+g_py*CELL+CELL/2;
    if(g_catMode){
        Ellipse(dc,pcx-12,pcy-11,pcx+13,pcy+13);
        MoveToEx(dc,pcx-10,pcy-5,NULL);LineTo(dc,pcx-12,pcy-16);LineTo(dc,pcx-2,pcy-9);
        MoveToEx(dc,pcx+2,pcy-9,NULL);LineTo(dc,pcx+11,pcy-16);LineTo(dc,pcx+10,pcy-4);
        HBRUSH eye=CreateSolidBrush(RGBX(55,38,54));HGDIOBJ oldEye=SelectObject(dc,eye);
        Ellipse(dc,pcx-7,pcy-3,pcx-3,pcy+2);Ellipse(dc,pcx+4,pcy-3,pcx+8,pcy+2);
        SelectObject(dc,oldEye);DeleteObject(eye);
        MoveToEx(dc,pcx-4,pcy+5,NULL);LineTo(dc,pcx-13,pcy+3);MoveToEx(dc,pcx-4,pcy+7,NULL);LineTo(dc,pcx-13,pcy+8);
        MoveToEx(dc,pcx+5,pcy+5,NULL);LineTo(dc,pcx+14,pcy+3);MoveToEx(dc,pcx+5,pcy+7,NULL);LineTo(dc,pcx+14,pcy+8);
    }else Ellipse(dc,pcx-12,pcy-12,pcx+13,pcy+13);
    SelectObject(dc,old);DeleteObject(player);

    SetTextColor(dc,g_catMode?RGBX(77,47,77):RGBX(245,245,250));
    if(!g_centered){draw_center_text(dc,BOARD_LEFT+70,BOARD_TOP+225,MAZE_W*CELL-140,L"自然に立ち、［中央設定して開始］を押してください");}
    else if(!g_weightPresent){draw_center_text(dc,BOARD_LEFT+80,BOARD_TOP+225,MAZE_W*CELL-160,L"ボードから降りています：ゲーム一時停止");}
    else if(g_manualPaused){draw_center_text(dc,BOARD_LEFT+100,BOARD_TOP+225,MAZE_W*CELL-200,L"PAUSE　Spaceで再開");}
    else if(g_cleared){draw_center_text(dc,BOARD_LEFT+120,BOARD_TOP+210,MAZE_W*CELL-240,L"CLEAR!");draw_center_text(dc,BOARD_LEFT+120,BOARD_TOP+250,MAZE_W*CELL-240,L"Rキー / リスタートでもう一度");}
}

static void paint_game(HWND hwnd){
    PAINTSTRUCT ps;HDC screen=BeginPaint(hwnd,&ps);if(!screen)return;
    RECT cr={0,0,1000,760};GetClientRect(hwnd,&cr);int cw=cr.right-cr.left,ch=cr.bottom-cr.top;
    HDC dc=screen;
    if(cw>0&&ch>0&&ensure_backbuffer(screen,cw,ch))dc=g_backDC;
    SetBkMode(dc,TRANSPARENT);
    HBRUSH white=CreateSolidBrush(g_catMode?RGBX(255,248,252):RGBX(250,250,252));RECT full={0,0,cw>0?cw:1000,ch>0?ch:760};FillRect(dc,&full,white);DeleteObject(white);
    SetTextColor(dc,RGBX(20,24,30));draw_line_text(dc,20,12,700,L"BALANCE MAZE v0.4.1  - Wii Balance Board 4方向迷路ゲーム");
    draw_line_text(dc,20,42,700,L"重心移動で方向を予約し、迷路内のすべてのドットを集めるとクリア");
    draw_maze(dc);

    int rx=625;WCHAR buf[180];WCHAR* d;SetTextColor(dc,g_catMode?RGBX(77,47,77):RGBX(20,24,30));
    draw_line_text(dc,rx,88,330,L"Wii Balance Board");
    draw_line_text(dc,rx,68,330,g_catMode?L"モード：猫モード":L"モード：デフォルト");
    d=buf;d=append(d,L"総荷重：");d=append_fixed1(d,g_total);d=append(d,L" kg");draw_line_text(dc,rx,120,330,buf);
    float left=g_kgTL+g_kgBL,right=g_kgTR+g_kgBR,front=g_kgTL+g_kgTR,back=g_kgBL+g_kgBR;
    float tot=left+right;
    if(tot>0.1f){
        d=buf;d=append(d,L"左 ");d=append_fixed1(d,left);d=append(d,L"kg / 右 ");d=append_fixed1(d,right);d=append(d,L"kg");draw_line_text(dc,rx,152,340,buf);
        d=buf;d=append(d,L"前 ");d=append_fixed1(d,front);d=append(d,L"kg / 後 ");d=append_fixed1(d,back);d=append(d,L"kg");draw_line_text(dc,rx,182,340,buf);
    }
    if(g_centered){
        d=buf;d=append(d,L"中央との差 X：");d=append_signed_pct1(d,g_x-g_centerX);draw_line_text(dc,rx,222,330,buf);
        d=buf;d=append(d,L"中央との差 Y：");d=append_signed_pct1(d,g_y-g_centerY);draw_line_text(dc,rx,252,330,buf);
    }else{draw_line_text(dc,rx,222,330,L"中央との差 X：未設定");draw_line_text(dc,rx,252,330,L"中央との差 Y：未設定");}
    d=buf;d=append(d,L"入力予約：");d=append(d,dir_name(g_wanted));draw_line_text(dc,rx,292,330,buf);
    d=buf;d=append(d,L"進行方向：");d=append(d,dir_name(g_dir));draw_line_text(dc,rx,322,330,buf);

    draw_line_text(dc,rx,372,330,L"ゲーム");
    d=buf;d=append(d,L"スコア：");d=append_u32(d,(DWORD)g_score);draw_line_text(dc,rx,404,330,buf);
    d=buf;d=append(d,L"残りドット：");d=append_u32(d,(DWORD)g_dotsLeft);draw_line_text(dc,rx,434,330,buf);
    UINT64 end=(g_cleared?g_finishTick:GetTickCount64());DWORD sec=(g_gameStarted?(DWORD)((end-g_startTick)/1000ULL):0);
    d=buf;d=append(d,L"時間：");d=append_u32(d,sec/60);d=append(d,L"分 ");d=append_u32(d,sec%60);d=append(d,L"秒");draw_line_text(dc,rx,464,330,buf);
    const WCHAR* state=!g_centered?L"状態：中央設定待ち":(!g_weightPresent?L"状態：足を戻すまで停止":(g_manualPaused?L"状態：一時停止":(g_cleared?L"状態：クリア":L"状態：プレイ中")));
    draw_line_text(dc,rx,504,340,state);
    if(g_loggingReady&&!g_logWriteError){d=buf;d=append(d,L"ログ：記録中  ");d=append(d,g_logSessionName);draw_line_text(dc,rx,532,350,buf);}else if(g_logWriteError)draw_line_text(dc,rx,532,350,L"ログ：書き込みエラー");else draw_line_text(dc,rx,532,350,L"ログ：保存できませんでした");

    draw_line_text(dc,rx,568,340,L"操作：前荷重=上 / 後荷重=下");
    draw_line_text(dc,rx,594,340,L"　　　左荷重=左 / 右荷重=右");
    draw_line_text(dc,rx,620,340,L"ログはEXE横の BalanceMaze_logs に保存");
    draw_line_text(dc,20,615,590,L"C=中央設定　Space=一時停止　R=リスタート　ESC=終了");
    if(dc==g_backDC && cw>0 && ch>0)BitBlt(screen,0,0,cw,ch,g_backDC,0,0,SRCCOPY);
    EndPaint(hwnd,&ps);
}

static LRESULT __stdcall game_wndproc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    (void)lp;
    if(msg==WM_COMMAND){
        int id=(int)(wp&0xFFFFU);
        if(id==ID_BTN_CENTER){set_center_start(hwnd);return 0;}
        if(id==ID_BTN_RESET){restart_run();return 0;}
        if(id==ID_BTN_MODE){g_catMode=!g_catMode;SetWindowTextW(g_btnMode,g_catMode?L"デフォルトモードにする":L"猫モードにする");InvalidateRect(hwnd,NULL,FALSE);return 0;}
    }
    if(msg==WM_ERASEBKGND){return 1;} // frame is fully painted by the back buffer
    if(msg==WM_PAINT){paint_game(hwnd);return 0;}
    if(msg==WM_CLOSE){g_running=0;DestroyWindow(hwnd);return 0;}
    if(msg==WM_DESTROY){free_backbuffer();g_running=0;g_hwnd=NULL;PostQuitMessage(0);return 0;}
    return DefWindowProcW(hwnd,msg,wp,lp);
}

static HWND create_game_window(void){
    HINSTANCE inst=(HINSTANCE)GetModuleHandleW(NULL);WNDCLASSEXW wc;zmem(&wc,sizeof(wc));wc.cbSize=sizeof(wc);wc.lpfnWndProc=game_wndproc;wc.hInstance=inst;
    wc.hCursor=LoadCursorW(NULL,(LPCWSTR)(ULONG_PTR)IDC_ARROW_ID);wc.hbrBackground=NULL;wc.lpszClassName=L"BalanceMazeWindow02";
    if(!RegisterClassExW(&wc))return NULL;DWORD style=WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
    HWND w=CreateWindowExW(0,wc.lpszClassName,L"Balance Maze v0.4.1 - Wii Balance Board",style,90,40,1000,735,NULL,NULL,inst,NULL);if(!w)return NULL;
    g_btnCenter=CreateWindowExW(0,L"BUTTON",L"中央設定して開始",WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_PUSHBUTTON,160,650,250,38,w,(HANDLE)(ULONG_PTR)ID_BTN_CENTER,inst,NULL);
    g_btnReset=CreateWindowExW(0,L"BUTTON",L"リスタート",WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_PUSHBUTTON,455,650,170,38,w,(HANDLE)(ULONG_PTR)ID_BTN_RESET,inst,NULL);
    g_btnMode=CreateWindowExW(0,L"BUTTON",L"猫モードにする",WS_CHILD|WS_VISIBLE|WS_TABSTOP|BS_PUSHBUTTON,655,650,190,38,w,(HANDLE)(ULONG_PTR)ID_BTN_MODE,inst,NULL);
    ShowWindow(w,SW_SHOW);UpdateWindow(w);return w;
}
static void pump_ui(void){MSG m;while(PeekMessageW(&m,NULL,0,0,PM_REMOVE)){if(m.message==WM_QUIT){g_running=0;break;}TranslateMessage(&m);DispatchMessageW(&m);}}

static int load_bluetooth(HMODULE* out){
    HMODULE m=LoadLibraryW(L"bthprops.cpl"); if(!m)return 0;
    pFindFirstRadio=(PFN_BluetoothFindFirstRadio)GetProcAddress(m,"BluetoothFindFirstRadio");
    pFindRadioClose=(PFN_BluetoothFindRadioClose)GetProcAddress(m,"BluetoothFindRadioClose");
    pGetRadioInfo=(PFN_BluetoothGetRadioInfo)GetProcAddress(m,"BluetoothGetRadioInfo");
    pFindFirstDevice=(PFN_BluetoothFindFirstDevice)GetProcAddress(m,"BluetoothFindFirstDevice");
    pFindNextDevice=(PFN_BluetoothFindNextDevice)GetProcAddress(m,"BluetoothFindNextDevice");
    pFindDeviceClose=(PFN_BluetoothFindDeviceClose)GetProcAddress(m,"BluetoothFindDeviceClose");
    pRemoveDevice=(PFN_BluetoothRemoveDevice)GetProcAddress(m,"BluetoothRemoveDevice");
    pAuthenticateDevice=(PFN_BluetoothAuthenticateDevice)GetProcAddress(m,"BluetoothAuthenticateDevice");
    pEnumerateServices=(PFN_BluetoothEnumerateInstalledServices)GetProcAddress(m,"BluetoothEnumerateInstalledServices");
    pSetServiceState=(PFN_BluetoothSetServiceState)GetProcAddress(m,"BluetoothSetServiceState");
    if(!pFindFirstRadio||!pFindRadioClose||!pGetRadioInfo||!pFindFirstDevice||!pFindNextDevice||!pFindDeviceClose||!pRemoveDevice||!pAuthenticateDevice||!pEnumerateServices||!pSetServiceState){FreeLibrary(m);return 0;}
    *out=m; return 1;
}
static int is_board_name(const WCHAR* name){ return wstarts(name,L"Nintendo RVL-WBC-01"); }
static int pair_pass(HANDLE radio,ULONGLONG hostAddr,DWORD* lastCode,int* sawBoard){
    BLUETOOTH_DEVICE_SEARCH_PARAMS s; BLUETOOTH_DEVICE_INFO d; zmem(&s,sizeof(s)); zmem(&d,sizeof(d));
    s.dwSize=sizeof(s); s.fReturnAuthenticated=TRUE; s.fReturnRemembered=TRUE; s.fReturnUnknown=TRUE; s.fReturnConnected=TRUE; s.fIssueInquiry=TRUE; s.cTimeoutMultiplier=2; s.hRadio=radio;
    d.dwSize=sizeof(d);
    HANDLE find=pFindFirstDevice(&s,&d); if(!find){*lastCode=GetLastError();return 0;}
    int result=0;
    for(;;){
        if(is_board_name(d.szName)){
            *sawBoard=1;
            if(d.fConnected && d.fAuthenticated){result=1;break;}
            if(d.fRemembered && !d.fAuthenticated){*lastCode=pRemoveDevice(&d.Address);result=0;break;}
            if(!d.fAuthenticated){
                WCHAR pin[6]; for(int i=0;i<6;i++) pin[i]=(WCHAR)((hostAddr>>(8*i))&0xFF);
                DWORD ar=pAuthenticateDevice(NULL,radio,&d,pin,6); *lastCode=ar; if(ar!=0){result=-1;break;}
                DWORD count=0; DWORD er=pEnumerateServices(radio,&d,&count,NULL); *lastCode=er; if(er!=0&&er!=ERROR_MORE_DATA){result=-2;break;}
            }
            GUID hid={0x00001124,0x0000,0x1000,{0x80,0x00,0x00,0x80,0x5F,0x9B,0x34,0xFB}};
            DWORD sr=pSetServiceState(radio,&d,&hid,BLUETOOTH_SERVICE_ENABLE); *lastCode=sr; if(sr!=0){result=-3;break;}
            result=1;break;
        }
        if(!pFindNextDevice(find,&d))break;
    }
    pFindDeviceClose(find); return result;
}

static int try_pair(void){
    HMODULE bth=NULL; if(!load_bluetooth(&bth)) return -10;
    BLUETOOTH_FIND_RADIO_PARAMS rp; rp.dwSize=sizeof(rp); HANDLE radio=NULL; HANDLE rf=pFindFirstRadio(&rp,&radio);
    if(!rf||!radio){if(rf)pFindRadioClose(rf);FreeLibrary(bth);return -11;}
    BLUETOOTH_RADIO_INFO ri; zmem(&ri,sizeof(ri));ri.dwSize=sizeof(ri); DWORD rc=pGetRadioInfo(radio,&ri);
    if(rc!=0){CloseHandle(radio);pFindRadioClose(rf);FreeLibrary(bth);return -(int)(1000+rc);}
    DWORD last=0;int saw=0;int pr=0;
    for(int pass=0;pass<5;pass++){pr=pair_pass(radio,ri.address.ullLong,&last,&saw);if(pr==1||pr<0)break;Sleep(500);}
    CloseHandle(radio);pFindRadioClose(rf);FreeLibrary(bth);
    return pr==1?1:(saw?-(int)(2000+last):0);
}

static int query_board_bt_state(void){
    // bit 0: found, bit 1: remembered, bit 2: authenticated, bit 3: connected
    HMODULE bth=NULL; if(!load_bluetooth(&bth)) return 0;
    BLUETOOTH_FIND_RADIO_PARAMS rp; rp.dwSize=sizeof(rp); HANDLE radio=NULL; HANDLE rf=pFindFirstRadio(&rp,&radio);
    if(!rf||!radio){if(rf)pFindRadioClose(rf);FreeLibrary(bth);return 0;}
    BLUETOOTH_DEVICE_SEARCH_PARAMS s; BLUETOOTH_DEVICE_INFO d; zmem(&s,sizeof(s));zmem(&d,sizeof(d));
    s.dwSize=sizeof(s);s.fReturnAuthenticated=TRUE;s.fReturnRemembered=TRUE;s.fReturnUnknown=FALSE;s.fReturnConnected=TRUE;s.fIssueInquiry=FALSE;s.cTimeoutMultiplier=0;s.hRadio=radio;
    d.dwSize=sizeof(d);int state=0;HANDLE find=pFindFirstDevice(&s,&d);
    if(find){
        for(;;){
            if(is_board_name(d.szName)){
                state|=1;if(d.fRemembered)state|=2;if(d.fAuthenticated)state|=4;if(d.fConnected)state|=8;break;
            }
            if(!pFindNextDevice(find,&d))break;
        }
        pFindDeviceClose(find);
    }
    CloseHandle(radio);pFindRadioClose(rf);FreeLibrary(bth);return state;
}

static HANDLE wait_for_hid(int loops){
    for(int i=0;i<loops;i++){
        HANDLE h=open_balance_board();if(h!=INVALID_HANDLE_VALUE)return h;
        Sleep(500);
    }
    return INVALID_HANDLE_VALUE;
}

static HANDLE connect_or_pair(const WCHAR* title){
    HANDLE h=open_balance_board(); if(h!=INVALID_HANDLE_VALUE) return h;

    int state=query_board_bt_state();
    if((state&4) || (state&2)){
        int r=MessageBoxW(NULL,
            L"Wii Balance Board はWindowsに登録済みです。\n\n"
            L"ボード前面の POWER ボタンを1回押してください。\n"
            L"青いランプが点滅したら［OK］を押してください。\n\n"
            L"接続を最大30秒待ちます。",
            title,MB_OKCANCEL|MB_ICONINFORMATION);
        if(r!=IDOK)return INVALID_HANDLE_VALUE;
        h=wait_for_hid(60); if(h!=INVALID_HANDLE_VALUE)return h;
    }

    int r=MessageBoxW(NULL,
        L"まだ接続できていません。\n\n"
        L"1. Windowsの『デバイスを追加する』画面を閉じる\n"
        L"2. 電池ふた内の赤い SYNC ボタンを押す\n"
        L"3. 青いランプが点滅したら［OK］\n\n"
        L"Wii用の方式で再登録します。",
        title,MB_OKCANCEL|MB_ICONINFORMATION);
    if(r!=IDOK)return INVALID_HANDLE_VALUE;

    int pr=try_pair();
    if(pr==1){
        // Pairing can expose the HID immediately. Give Windows a few seconds first.
        h=wait_for_hid(12); if(h!=INVALID_HANDLE_VALUE)return h;
        MessageBoxW(NULL,
            L"Bluetooth登録は完了しました。\n\n"
            L"赤いSYNCボタンから手を離し、今度はボード前面の POWER ボタンを1回押してください。\n"
            L"青いランプが点滅したら［OK］を押してください。",
            title,MB_OK|MB_ICONINFORMATION);
        h=wait_for_hid(60); if(h!=INVALID_HANDLE_VALUE)return h;
    }
    return INVALID_HANDLE_VALUE;
}



void __stdcall WinMainCRTStartup(void){
    const WCHAR* title=L"Balance Maze v0.4.1";
    HMODULE hid=NULL,setup=NULL,user=NULL;
    if(!load_runtime(&hid,&setup,&user)){MessageBoxW(NULL,L"Windows HID API を読み込めませんでした。",title,MB_OK|MB_ICONERROR);ExitProcess(2);}
    HANDLE board=connect_or_pair(title);
    if(board==INVALID_HANDLE_VALUE){
        int candidates=0;DWORD openErr=0;HANDLE dh=open_balance_board_ex(&candidates,&openErr);if(dh!=INVALID_HANDLE_VALUE){board=dh;}
        else{int state=query_board_bt_state();WCHAR msg[640];WCHAR* d=msg;d=append(d,L"Wii Balance Board のHIDを開けません。\n\nBluetooth状態: ");
            if(state&8)d=append(d,L"接続済み");else if(state&4)d=append(d,L"登録済み・未接続");else if(state&2)d=append(d,L"記憶済み・未接続");else d=append(d,L"未検出");
            d=append(d,L"\nNintendo HID候補数: ");d=append_u32(d,(DWORD)candidates);d=append(d,L"\nHID open エラー: ");d=append_u32(d,openErr);
            MessageBoxW(NULL,msg,title,MB_OK|MB_ICONERROR);FreeLibrary(user);FreeLibrary(setup);FreeLibrary(hid);ExitProcess(3);}
    }
    int r=MessageBoxW(NULL,L"接続しました。\n\nまずボードから降りた状態にしてください。\n［OK］を押すと工場校正値と空荷重ゼロ点を取得します。\n\nその後、ゲーム画面を表示します。",title,MB_OKCANCEL|MB_ICONINFORMATION);
    if(r!=IDOK){CloseHandle(board);FreeLibrary(user);FreeLibrary(setup);FreeLibrary(hid);ExitProcess(0);}
    if(!init_stream(board)){MessageBoxW(NULL,L"Balance Board のデータ送信を開始できませんでした。",title,MB_OK|MB_ICONERROR);CloseHandle(board);FreeLibrary(user);FreeLibrary(setup);FreeLibrary(hid);ExitProcess(4);}
    CALIB4 calib;if(!load_factory_calibration(board,&calib)){MessageBoxW(NULL,L"工場キャリブレーション値を読み取れませんでした。",title,MB_OK|MB_ICONERROR);CloseHandle(board);FreeLibrary(user);FreeLibrary(setup);FreeLibrary(hid);ExitProcess(5);}
    RAW4 zero;if(!collect_zero(board,&zero)){MessageBoxW(NULL,L"センサー値を読み取れませんでした。",title,MB_OK|MB_ICONERROR);CloseHandle(board);FreeLibrary(user);FreeLibrary(setup);FreeLibrary(hid);ExitProcess(6);}
    RAW4 tareKg;raw4_to_kg(&zero,&calib,&tareKg);reset_game_state();g_gameStarted=0;int logOk=init_logging();
    g_hwnd=create_game_window();if(!g_hwnd){if(logOk)close_logging(GetTickCount64(),"window_error");MessageBoxW(NULL,L"ゲーム画面を作成できませんでした。",title,MB_OK|MB_ICONERROR);CloseHandle(board);FreeLibrary(user);FreeLibrary(setup);FreeLibrary(hid);ExitProcess(7);}
    if(!logOk)MessageBoxW(g_hwnd,L"ログ保存フォルダを作成できませんでした。\nゲームはそのままプレイできますが、この回のCSVは保存されません。",title,MB_OK|MB_ICONWARNING);
    RAW4 raw,kg;float total=0,x=0,y=0;UINT64 lastPaint=0;int cWas=0,spaceWas=0,rWas=0;
    while(g_running){
        pump_ui();if(!g_running)break;
        if(read_sample(board,&raw)<0){MessageBoxW(g_hwnd,L"Balance Board との接続が切れました。\n再接続後、ゲームを起動し直してください。",title,MB_OK|MB_ICONWARNING);break;}
        compute_weight_state(&raw,&calib,&tareKg,&kg,&total,&x,&y);int prevWeight=g_weightPresent;update_board_state(&kg,total,x,y);UINT64 now=GetTickCount64();
        if(g_runActive&&prevWeight!=g_weightPresent)log_event_at(now,g_weightPresent?"BOARD_ON":"BOARD_OFF",DIR_NONE);
        if(g_runActive&&g_lastStatsTick){UINT64 sdt=now>g_lastStatsTick?now-g_lastStatsTick:0;if(sdt>500)sdt=500;update_threshold_times(sdt);}update_load_cycles(now);update_stats_and_sensor_log(&raw,now);
        if(pGetAsyncKeyState(VK_ESCAPE)&0x8000){g_running=0;break;}
        int cNow=(pGetAsyncKeyState(VK_C)&0x8000)?1:0;if(cNow&&!cWas)set_center_start(g_hwnd);cWas=cNow;
        int spNow=(pGetAsyncKeyState(VK_SPACE)&0x8000)?1:0;if(spNow&&!spaceWas&&g_runActive&&!g_cleared){g_manualPaused=!g_manualPaused;log_event_at(now,g_manualPaused?"PAUSE":"RESUME",DIR_NONE);}spaceWas=spNow;
        int rNow=(pGetAsyncKeyState(VK_R)&0x8000)?1:0;if(rNow&&!rWas)restart_run();rWas=rNow;
        choose_direction_from_balance();game_step(now);
        if(now-lastPaint>=40){InvalidateRect(g_hwnd,NULL,FALSE);lastPaint=now;}
    }
    UINT64 endTick=GetTickCount64();if(g_loggingReady)close_logging(endTick,"exit");if(g_hwnd)DestroyWindow(g_hwnd);CloseHandle(board);FreeLibrary(user);FreeLibrary(setup);FreeLibrary(hid);ExitProcess(0);
}

