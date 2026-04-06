#include <windows.h>
#include <cmath>

//--------------------------------------------------
// Recursive tree function
void drawTree(HDC hdc, int x1, int y1, double angle, int depth) {
    if (depth == 0) return;

    int x2 = x1 + (int)(cos(angle * M_PI / 180.0) * depth * 10.0);
    int y2 = y1 + (int)(sin(angle * M_PI / 180.0) * depth * 10.0);

    MoveToEx(hdc, x1, y1, NULL);
    LineTo(hdc, x2, y2);

    drawTree(hdc, x2, y2, angle - 20, depth - 1);
    drawTree(hdc, x2, y2, angle + 20, depth - 1);
}

//--------------------------------------------------
// Window Procedure
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            // Set color
            HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
            SelectObject(hdc, pen);

            // Draw tree (same as Java)
            drawTree(hdc, 400, 500, -90, 9);

            DeleteObject(pen);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

//--------------------------------------------------
// Main
int main() {
    const char CLASS_NAME[] = "FractalTreeWindow";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        "Fractal Tree",
        WS_OVERLAPPEDWINDOW,
        100, 100, 800, 600,
        NULL, NULL, GetModuleHandle(NULL), NULL
    );

    ShowWindow(hwnd, SW_SHOW);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}