#define UNICODE
#define _UNICODE

#include <windows.h>

const UINT_PTR TIMER_ID = 1;

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    static POINT lastMousePos = { 0, 0 };
    static bool isCursorVisible = true;

    switch (msg) {
    case WM_CREATE:
        SetTimer(hwnd, TIMER_ID, 3000, NULL);
        GetCursorPos(&lastMousePos);
        return 0;

    case WM_MOUSEMOVE:
        {
            POINT currentPos;
            GetCursorPos(&currentPos);

            if (currentPos.x != lastMousePos.x || currentPos.y != lastMousePos.y) {
                lastMousePos = currentPos;

                if (!isCursorVisible) {
                    ShowCursor(TRUE);
                    isCursorVisible = true;
                }
                // Сбрасываем таймер
                SetTimer(hwnd, TIMER_ID, 3000, NULL);
            }
        }
        return 0;

    case WM_TIMER:
        if (wParam == TIMER_ID) {
            if (isCursorVisible) {
                ShowCursor(FALSE);
                isCursorVisible = false;
            }
            KillTimer(hwnd, TIMER_ID);
        }
        return 0;

    case WM_LBUTTONDOWN:
        PostQuitMessage(0);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int) {
    const WCHAR CLASS_NAME[] = L"FullscreenClickToClose";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = CreateSolidBrush(RGB(0, 0, 0));
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClass(&wc);

    // --- ЛОГИКА ОПРЕДЕЛЕНИЯ МОНИТОРА ---
    
    // 1. Узнаем, где сейчас мышка
    POINT pt;
    GetCursorPos(&pt);

    // 2. Получаем хендл монитора, на котором находится мышка
    HMONITOR hMonitor = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);

    // 3. Получаем информацию о координатах этого монитора
    MONITORINFO mi = { sizeof(MONITORINFO) };
    GetMonitorInfo(hMonitor, &mi);

    // Вычисляем координаты и размеры для окна
    int x = mi.rcMonitor.left;
    int y = mi.rcMonitor.top;
    int width = mi.rcMonitor.right - mi.rcMonitor.left;
    int height = mi.rcMonitor.bottom - mi.rcMonitor.top;
    
    // ------------------------------------

    HWND hwnd = CreateWindowEx(
        WS_EX_TOPMOST, 
        CLASS_NAME,
        L"Black Screen",
        WS_POPUP | WS_VISIBLE, 
        x, y, width, height, // Используем координаты конкретного монитора
        NULL, NULL, hInstance, NULL
    );

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}