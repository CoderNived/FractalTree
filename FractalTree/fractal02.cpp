#include <windows.h>
#include <cmath>

constexpr double PI = 3.14159265358979323846;
const double DEG_TO_RAD = PI / 180.0;

//--------------------------------------------------
// Draw a line (same as canvas lineTo)
void drawLine(HDC hdc, double x1, double y1, double x2, double y2) {
    MoveToEx(hdc, (int)x1, (int)y1, NULL);
    LineTo(hdc, (int)x2, (int)y2);
}

//--------------------------------------------------
// Recursive tree (same logic as JS)
void drawTree(HDC hdc, double x1, double y1, double angle, int depth) {
    if (depth == 0) return;

    double x2 = x1 + cos(angle * DEG_TO_RAD) * depth * 10.0;
    double y2 = y1 + sin(angle * DEG_TO_RAD) * depth * 10.0;

    drawLine(hdc, x1, y1, x2, y2);

    drawTree(hdc, x2, y2, angle - 20, depth - 1);
    drawTree(hdc, x2, y2, angle + 20, depth - 1);
}

//--------------------------------------------------
// Window Procedure
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        // Background (like canvas fillStyle)
        HBRUSH bg = CreateSolidBrush(RGB(192, 192, 192)); // #C0C0C0
        FillRect(hdc, &ps.rcPaint, bg);
        DeleteObject(bg);

        // Pen
        HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
        SelectObject(hdc, pen);

        // Draw tree (same as JS)
        drawTree(hdc, 300, 500, -90, 9);

        DeleteObject(pen);
        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

//--------------------------------------------------
// Main
int main() {
    const char CLASS_NAME[] = "CanvasTree";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(NULL);
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        "Fractal Tree (Canvas -> C++)",
        WS_OVERLAPPEDWINDOW,
        100, 100, 600, 500,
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