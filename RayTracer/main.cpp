#include <iostream>
#include <cmath>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>

#define PI 3.1415926535

struct Vec3
{
    float x, y, z;

    Vec3(float x = 0.0f, float y = 0.0f, float z = 0.0f)
        : x(x), y(y), z(z)
    {}

    float Dot(const Vec3& vec) const
    {
        return x * vec.x + y * vec.y + z * vec.z;
    }

    float Lenght() const
    {
        return std::sqrt(x * x + y * y + z * z);
    }

    Vec3 Normalize() const
    {
        float lenght = Lenght();
        if (lenght <= 0.0f)
            return Vec3(0.0f, 0.0f, 0.0f);
        return Vec3(x / lenght, y / lenght, z / lenght);
    }

    Vec3 operator+(const Vec3& vec) const { return Vec3(x + vec.x, y + vec.y, z + vec.z);}
    Vec3 operator-(const Vec3& vec) const { return Vec3(x - vec.x, y - vec.y, z - vec.z);}
    Vec3 operator*(float scalar) const { return Vec3(x * scalar, y * scalar, z * scalar);}
    Vec3 operator/(float scalar) const { return Vec3(x / scalar, y / scalar, z / scalar);}
};

struct Color
{
    float r, g, b;

    Color(float r = 0.0f, float g = 0.0f, float b = 0.0f)
        : r(r), g(g), b(b)
    {}

};

struct Image
{
    float width, height;
    std::vector<Color> screen;

    Image(float width, float height)
        : width(width), height(height), screen(height * width)
    {}

    void PutPixel(float x, float y, const Color& c)
    {
        screen[y * width + x] = c;
    }

    void CreatePPM(std::string& name)
    {
        std::ofstream file(name);

        if (!file.is_open()) {
            std::cerr << "Error!\n";
            return ;
        }

        file << "P3\n";
        file << width << " " << height << "\n";
        file << "255\n";

        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                const Color c = screen[y * width + x];

                float r = static_cast<int>(c.r * 255.0f);
                float g = static_cast<int>(c.g * 255.0f);
                float b = static_cast<int>(c.b * 255.0f);

                file << r << " " << g << " " << b << "\n";
            }
        }
        file.close();
    }

};

struct Pos
{
    Vec3 pos;
    Vec3 normal;
};

struct Ray
{
    Vec3 origin;
    Vec3 dir;

    Ray(const Vec3& o, const Vec3& d)
       : origin(o), dir(d)
    {}

    Vec3 At(float t) const
    {
        return origin + (dir * t);
    }
};

struct Sphere
{
    Vec3 center;
    float radius;

    Sphere(const Vec3& c, float r)
        : center(c), radius(r)
    {}

    bool Hit(const Ray& r, float min, float max, Pos& p) const
    {
        Vec3 oc = r.origin - center;

        float a = r.dir.Dot(r.dir);
        float b = 2.0f * oc.Dot(r.dir);
        float c = oc.Dot(oc) - radius * radius;

        float D = b * b - 4.0f * a * c;

        if (D < 0.0f || a < 0.0f)
            return false;

        float t = (-b - std::sqrt(D)) / (2.0f * a);

        if (t < min || t > max) {
            t = (-b + std::sqrt(D)) / (2.0f * a);

            if (t < min || t > max)
                return false;
        }
        p.pos = r.At(t);
        p.normal = (p.pos - center).Normalize();
        return true;
    }

};

struct Camera
{
    Vec3 origin;
    Vec3 horizon;
    Vec3 vertical;
    Vec3 startPoint;

    Camera(float aspectRatio, float verticalFov)
    {
        float alfa = PI * verticalFov / 180.f;
        float height = 2.0f * std::tan(alfa / 2.0f);
        float width = aspectRatio * height;

        origin = Vec3(0.0f, 0.0f, 0.0f);
        horizon = Vec3(width, 0.0f, 0.0f);
        vertical = Vec3(0.0f, height, 0.0f);

        startPoint = origin - horizon / 2.0f - vertical / 2.0f - Vec3(0.0f, 0.0f, 1.0f);
    }

    Ray GetRay(float u, float v)
    {
        Vec3 dir = startPoint + vertical * v + horizon * u;
        return Ray(origin, dir.Normalize());
    }
};

int main()
{
    const int width = 1600;
    const int height = 1200;
    Image image(width, height);
    Camera camera(static_cast<float>(width) / height, 45.0f);
    Sphere sphere(Vec3(0.0f, 0.0f, -4.0f), 0.5f);

    // 30 image
    int count = 30;
    for (int i = 0; i < count; i++) {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {

                float u = static_cast<float>(x) / (width - 1);
                float v = 1.0 - static_cast<float>(y) / (height - 1);

                float t = static_cast<float>(y) / (height - 1);
                Ray r = camera.GetRay(u, v);
                Pos p;

                if (sphere.Hit(r, 0.0001f, 10000.f, p)) {
                    float alfa = 2.0f * PI * i / static_cast<float>(count);

                    // Rotate formule
                    Vec3 L = Vec3(std::sin(alfa), 1.0f, std::cos(alfa)).Normalize();
                    float D = std::max(0.0f, L.Dot(p.normal));
                    image.PutPixel(x, y, Color(D, 0.0f, 0.0f));
                }
                else
                    image.PutPixel(x, y, Color(0.02f, 0.03 + 0.08f * (1.f - t), 0.10f + 0.15f * (1.f - t)));
            }
        }

        std::string name = "image" + std::to_string(i) + ".ppm";
        image.CreatePPM(name);
    }
    return 0;

}