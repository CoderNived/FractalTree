#include <windows.h>
#include <vector>
#include <cmath>
#include <string>

constexpr double PI = 3.14159265358979323846;

//--------------------------------------------------
// Simple Bitmap Class (same concept as before)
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
        width = w; height = h;

        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;

        void* bits = nullptr;

        HDC dc = GetDC(nullptr);
        bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        hdc = CreateCompatibleDC(dc);
        SelectObject(hdc, bmp);
        ReleaseDC(nullptr, dc);

        return bmp && hdc;
    }

    void setPen(COLORREF color) {
        if (pen) DeleteObject(pen);
        pen = CreatePen(PS_SOLID, 1, color);
        SelectObject(hdc, pen);
    }

    HDC getDC() { return hdc; }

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

        GetDIBits(hdc, bmp, 0, height, pixels.data(),
                  (BITMAPINFO*)&bi, DIB_RGB_COLORS);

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

//--------------------------------------------------
// 3D Vector
struct Vec3 {
    double x, y, z;
};

//--------------------------------------------------
// Rotation matrix
void ang2mat(double hang, double vang, double m[9]) {
    m[6] = cos(vang)*sin(hang); m[0] = cos(hang);
    m[7] = sin(vang);           m[1] = 0;
    m[8] = cos(vang)*cos(hang); m[2] = -sin(hang);

    m[3] = m[7]*m[2] - m[8]*m[1];
    m[4] = m[8]*m[0] - m[6]*m[2];
    m[5] = m[6]*m[1] - m[7]*m[0];
}

//--------------------------------------------------
// Transform vector
Vec3 transform(const Vec3& v, double m[9]) {
    return {
        v.x*m[0] + v.y*m[1] + v.z*m[2],
        v.x*m[3] + v.y*m[4] + v.z*m[5],
        v.x*m[6] + v.y*m[7] + v.z*m[8]
    };
}

//--------------------------------------------------
// Projection (3D → 2D)
POINT project(const Vec3& p, int width, int height) {
    double dist = 200.0;

    double scale = dist / (dist + p.z);
    int x = (int)(p.x * scale + width / 2);
    int y = (int)(-p.y * scale + height / 2);

    return {x, y};
}

//--------------------------------------------------
// Recursive tree
void tree(Bitmap& bmp, int mb, int n, double blen,
          Vec3 pos, double ang_yx, double ang_yz, double angle)
{
    n++;
    if (n > mb) return;

    double len = (blen / n) * 0.75;

    double mat[9];
    Vec3 axis{0, 0, 1};

    ang2mat(ang_yz, ang_yx, mat);
    axis = transform(axis, mat);

    Vec3 end{
        pos.x + len * axis.x,
        pos.y - len * axis.y,
        pos.z + len * axis.z
    };

    // Project and draw line
    POINT p1 = project(pos, 800, 600);
    POINT p2 = project(end, 800, 600);

    MoveToEx(bmp.getDC(), p1.x, p1.y, nullptr);
    LineTo(bmp.getDC(), p2.x, p2.y);

    // Recursive branching
    tree(bmp, mb, n, blen, end, ang_yx - angle, ang_yz, angle);
    tree(bmp, mb, n, blen, end, ang_yx + angle, ang_yz, angle);
    tree(bmp, mb, n, blen, end, ang_yx, ang_yz - angle, angle);
    tree(bmp, mb, n, blen, end, ang_yx, ang_yz + angle, angle);
}

//--------------------------------------------------
// Main
int main() {
    Bitmap bmp;
    bmp.create(800, 600);
    bmp.setPen(RGB(255, 255, 255));

    Vec3 root{0, -100, 0};

    int maxBranches = 6;
    double angle = 2 * PI / 8;
    double branchLen = 80;

    tree(bmp, maxBranches, 0, branchLen,
         root, PI/2, 0, angle);

    // ✅ Save to your folder
    bmp.save("D:/FractalTree/output/fracTree.bmp");

    return 0;
}