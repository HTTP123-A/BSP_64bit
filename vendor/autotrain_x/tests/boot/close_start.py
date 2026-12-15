# close_start.py : closes the message box of our own start program (copy in obj/run/pc_b2) with WM_CLOSE, nothing by force
import ctypes as C,ctypes.wintypes as W
u=C.WinDLL('user32'); k=C.WinDLL('kernel32'); k.OpenProcess.restype=W.HANDLE
def f(h,l):
    p=W.DWORD(); u.GetWindowThreadProcessId(h,C.byref(p)); b=C.create_unicode_buffer(500); n=W.DWORD(500); q=k.OpenProcess(0x1000,0,p.value)
    if q: k.QueryFullProcessImageNameW(W.HANDLE(q),0,b,C.byref(n)); k.CloseHandle(W.HANDLE(q))
    if 'pc_b2\\Battlestations Pacific x64.exe' in b.value and u.IsWindowVisible(h): print('close',p.value,u.PostMessageW(W.HWND(h),0x10,0,0))
    return True
u.EnumWindows(C.WINFUNCTYPE(C.c_bool,W.HWND,W.LPARAM)(f),0)
