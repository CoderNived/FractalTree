#include <windows.h>
#include <vector>
#include <cmath>
#include <string>

constexpr double PI = 3.14159265358979323846;

//------------------------------------------------------------
// Utility: Degree → Radian
inline double degToRad(double deg) {
    return deg * PI / 180.0;
}

//------------------------------------------------------------
// 2D Vector
struct Vec2 {
    double x, y;

    Vec2(double x = 0, double y = 0) : x(x), y(y) {}

    Vec2 rotated(double angle) const {
        double s = sin(angle);
        double c = cos(angle);
        return {
            x * c - y * s,
            x * s + y * c
        };
    }
};

//------------------------------------------------------------
// Bitmap Wrapper (RAII)
class Bitmap {
private:
    HBITMAP bmp = nullptr;
    HDC hdc = nullptr;
    HPEN pen = nullptr;
    int width = 0, height = 0;

public:
    ~Bitmap() {
        if (pen) DeleteObject(pen);
        if (hdc) DeleteDC(hdc);
        if (bmp) DeleteObject(bmp);
    }

    bool create(int w, int h) {
        width = w;
        height = h;

        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h; // top-down
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        bi.bmiHeader.biCompression = BI_RGB;

        void* bits = nullptr;

        HDC screenDC = GetDC(nullptr);
        bmp = CreateDIBSection(screenDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        hdc = CreateCompatibleDC(screenDC);
        SelectObject(hdc, bmp);
        ReleaseDC(nullptr, screenDC);

        return bmp && hdc;
    }

    void setPen(COLORREF color) {
        if (pen) DeleteObject(pen);
        pen = CreatePen(PS_SOLID, 1, color);
        SelectObject(hdc, pen);
    }

    HDC getDC() const { return hdc; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }

    void save(const std::string& path) {
        BITMAP bm;
        GetObject(bmp, sizeof(bm), &bm);

        std::vector<DWORD> pixels(width * height);

        BITMAPINFOHEADER bi{};
        bi.biSize = sizeof(BITMAPINFOHEADER);
        bi.biWidth = width;
        bi.biHeight = height;
        bi.biPlanes = 1;
        bi.biBitCount = 32;
        bi.biCompression = BI_RGB;

        GetDIBits(hdc, bmp, 0, height, pixels.data(),
                  reinterpret_cast<BITMAPINFO*>(&bi), DIB_RGB_COLORS);

        HANDLE file = CreateFileA(path.c_str(), GENERIC_WRITE, 0, nullptr,
                                  CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);

        BITMAPFILEHEADER fh{};
        fh.bfType = 0x4D42;
        fh.bfOffBits = sizeof(fh) + sizeof(bi);
        fh.bfSize = fh.bfOffBits + pixels.size() * sizeof(DWORD);

        DWORD written;
        WriteFile(file, &fh, sizeof(fh), &written, nullptr);
        WriteFile(file, &bi, sizeof(bi), &written, nullptr);
        WriteFile(file, pixels.data(), pixels.size() * sizeof(DWORD), &written, nullptr);

        CloseHandle(file);
    }
};

//------------------------------------------------------------
// Fractal Tree
class FractalTree {
private:
    double angle = degToRad(24.0);

    void drawBranch(HDC hdc, Vec2 start, double length, double angleRad) {
        if (length < 2.0) return;

        Vec2 direction(0, -length);
        Vec2 rotated = direction.rotated(angleRad);

        Vec2 end(start.x + rotated.x, start.y + rotated.y);

        MoveToEx(hdc, (int)start.x, (int)start.y, nullptr);
        LineTo(hdc, (int)end.x, (int)end.y);

        drawBranch(hdc, end, length * 0.75, angleRad - angle);
        drawBranch(hdc, end, length * 0.75, angleRad + angle);
    }

public:
    void render(Bitmap& bmp) {
        HDC hdc = bmp.getDC();

        Vec2 root(bmp.getWidth() / 2.0, bmp.getHeight() - 10);
        double initialLength = 130.0;

        drawBranch(hdc, root, initialLength, 0.0);
    }
};

//------------------------------------------------------------
// Main
int main() {
    ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);

    Bitmap bmp;
    if (!bmp.create(640, 512)) return -1;

    bmp.setPen(RGB(255, 255, 0));

    FractalTree tree;
    tree.render(bmp);

    BitBlt(GetDC(GetConsoleWindow()), 0, 20, 640, 512,
           bmp.getDC(), 0, 0, SRCCOPY);

   bmp.save("D:\\FractalTree\\output\\fracTree.bmp");

    system("pause");
    return 0;
}