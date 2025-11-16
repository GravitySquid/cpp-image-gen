// Generate images & frames in PPM format
// As per Tsoding @tsoding on X, @XorDev on X
//
// Can use magick display to create animation:
//    magick -delay 20 -loop 0 *.ppm animation.gif
//
// Can use ffmpeg to create video:
//    ffmpeg -i output-%02d.ppm -r 60 output.mp4
//
//
#include <stdio.h>
#include <cmath>
#include <cstdint>

struct vec2;
struct vec3;
struct vec4;

struct vec2 {
    float x, y;
    vec2(float a=0, float b=0) : x(a), y(b) {}
    vec2 operator*(float s) const { return {x*s, y*s}; }
    vec2 operator/(float s) const { return *this * (1.f/s); }
    vec2 operator+(float s) const { return {x+s, y+s}; }
    vec2 operator+(const vec2& o) const { return {x+o.x, y+o.y}; }
    vec2 operator-(const vec2& o) const { return {x-o.x, y-o.y}; }
    vec2 yx() const { return {y, x}; }
};

struct vec3 {
    float x, y, z;
    vec3(float a=0, float b=0, float c=0) : x(a), y(b), z(c) {}
    vec3(vec2 a, float c=0) : x(a.x), y(a.y), z(c) {}
    vec3 operator*(float s) const { return {x*s, y*s, z*s}; }
    vec3 operator/(float s) const { return *this * (1.f/s); }
    vec3 operator/(const vec3& o) const { return {x/o.x, y/o.y, z/o.z}; }
    vec3 operator+(const vec3& o) const { return {x+o.x, y+o.y, z+o.z}; }
    vec2 xy() const { return {x, y}; }
    vec2 yx() const { return {y, x}; }
    vec4 xyyx() const;
};

struct vec4 {
    float x, y, z, w;
    vec4(float a=0, float b=0, float c=0, float d=0) : x(a), y(b), z(c), w(d) {}
    vec4(vec3 a, float w) : x(a.x), y(a.y), z(a.z), w(w) {}
    vec4(vec2 a, vec2 b) : x(a.x), y(a.y), z(b.x), w(b.y) {}
    vec4 operator+(float s) const { return {x+s, y+s, z+s, w+s}; }
};
inline vec4 vec3::xyyx() const { return {x, y, y, x}; }


// MATH — GLSL PARITY
inline float dot(vec2 a, vec2 b) { return a.x*b.x + a.y*b.y; }
inline float dot(vec3 a, vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }

// cos/sin for float, vec2, vec3, vec4
inline float  cos(float x) { return std::cosf(x); }
inline vec2   cos(vec2 v)  { return {std::cosf(v.x), std::cosf(v.y)}; }
inline vec3   cos(vec3 v)  { return {std::cosf(v.x), std::cosf(v.y), std::cosf(v.z)}; }
inline vec4   cos(vec4 v)  { return {std::cosf(v.x), std::cosf(v.y), std::cosf(v.z), std::cosf(v.w)}; }

inline float  sin(float x) { return std::sinf(x); }
inline vec2   sin(vec2 v)  { return {std::sinf(v.x), std::sinf(v.y)}; }
inline vec3   sin(vec3 v)  { return {std::sinf(v.x), std::sinf(v.y), std::sinf(v.z)}; }
inline vec4   sin(vec4 v)  { return {std::sinf(v.x), std::sinf(v.y), std::sinf(v.z), std::sinf(v.w)}; }


inline float  exp(float x) { return std::expf(x); }
inline vec2   exp(vec2 v)  { return {std::expf(v.x), std::expf(v.y)}; }
inline vec3   exp(vec3 v)  { return {std::expf(v.x), std::expf(v.y), std::expf(v.z)}; }
inline vec4   exp(vec4 v)  { return {std::expf(v.x), std::expf(v.y), std::expf(v.z), std::expf(v.w)}; }

inline float  tanh(float x) { return std::tanhf(x); }
inline vec2   tanh(vec2 v)  { return {std::tanhf(v.x), std::tanhf(v.y)}; }
inline vec3   tanh(vec3 v)  { return {std::tanhf(v.x), std::tanhf(v.y), std::tanhf(v.z)}; }
inline vec4   tanh(vec4 v)  { return {std::tanhf(v.x), std::tanhf(v.y), std::tanhf(v.z), std::tanhf(v.w)}; }

int basicPpm();
int checkerBoardPpm();
int multiMovingCheckerBoardPpm();
int xorDevFramesPpm();

int main()
{
    //return basicPpm();
    //return checkerBoardPpm();
    // return  multiMovingCheckerBoardPpm();
    return xorDevFramesPpm();
}

int basicPpm()
{
    const char *output_path = "images/output.ppm";
    FILE *f = fopen(output_path, "wb");

    int factor = 60;
    int w = 16*factor;
    int h = 9*factor;

    fprintf(f,"P6\n");          // ppm file type identifier
    fprintf(f,"%d %d\n",w,h);   // width & height in decimal format
    fprintf(f,"255\n");         // maxVal - max colour value

    // raster of "h" rows of "w" pixels - left to right.
    // Each pixel triplet red, green, blue - in binaryd
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x)  {
            fputc(0xFF, f); //Red
            fputc(0x00, f); //Green
            fputc(0x00, f); //Blue
        }
    }
    fclose(f);
    printf("Generated %s\n", output_path);

    return 0;
};

int checkerBoardPpm()
{
    const char *output_path = "images/output.ppm";
    FILE *f = fopen(output_path, "wb");

    int factor = 60;
    int w = 16*factor;
    int h = 9*factor;

    fprintf(f,"P6\n");          // ppm file type identifier
    fprintf(f,"%d %d\n",w,h);   // width & height in decimal format
    fprintf(f,"255\n");         // maxVal - max colour value

    // raster of "h" rows of "w" pixels - left to right.
    // Each pixel triplet red, green, blue - in binaryd
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x){
            // Check if block is even numbered
            if ((x/factor + y/factor)%2) {
                // Red pixel
                fputc(0xFF, f); //Red
                fputc(0x00, f); //Blue
                fputc(0x00, f); //Green
            }
            else {
                // Black pixel
                fputc(0x00, f); //Red
                fputc(0x00, f); //Blue
                fputc(0x00, f); //Green
            }
        }
    }
    fclose(f);
    printf("Generated %s\n", output_path);

    return 0;
};

int multiMovingCheckerBoardPpm()
{
    int factor = 60;
    int w = 16*factor;
    int h = 9*factor;
    char frameBuffer[256];

    for (int i = 0; i < factor; ++i)
    {
        snprintf(frameBuffer, sizeof(frameBuffer), "images/output-%02d.ppm", i);
        const char *output_path = frameBuffer;
        FILE *f = fopen(output_path, "wb");

        fprintf(f,"P6\n");
        fprintf(f,"%d %d\n",w,h);
        fprintf(f,"255\n");
        for (int y = 0; y < h; ++y)
        {
            for (int x = 0; x < w; ++x)
            {
                // Check if block is even numbered
                if (((x+i)/factor + (y+i)/factor)%2)
                {
                    // Red pixel
                    fputc(0xFF, f); //Red
                    fputc(0x00, f); //Blue
                    fputc(0x00, f); //Green
                }
                else {
                    // Black pixel
                    fputc(0x00, f); //Red
                    fputc(0x00, f); //Blue
                    fputc(0x00, f); //Green
                }
            }
        }
        fclose(f);
        printf("Generated %s\n", output_path);
    }
    return 0;
};

int xorDevFramesPpm()
{
    int factor = 60;
    int w = 16*factor;
    int h = 9*factor;
    char frameBuffer[256];

    for (int i = 0; i < factor; ++i)
    {
        snprintf(frameBuffer, sizeof(frameBuffer), "images/output-%02d.ppm", i);
        const char *output_path = frameBuffer;
        FILE *f = fopen(output_path, "wb");

        fprintf(f,"P6\n");
        fprintf(f,"%d %d\n",w,h);
        fprintf(f,"255\n");
        vec2 resolution = {(float)w,(float)h};
        float t = (float) i /factor;
        for (int y = 0; y < h; ++y)
        {
            for (int x = 0; x < w; ++x)
            {
                // Set pixel
                vec2 fragCoord = {(float)x, (float)y};
                vec2 p=(fragCoord * 2 - resolution) / resolution.y;
                float l = 0.0f;
                l += fabsf(0.7f - dot(p,p));
                float brightness = 1.0f - l;
                vec3 v = p * brightness / 0.2f;
                vec3 o = vec3(0.0f);

//vec2 p=(FC.xy*2.-r)/r.y,l,v=p*(1.-(l+=abs(.7-dot(p,p))))/.2;
// for(float i;i++<8.;
//      o+=(sin(v.xyyx)+1.)*abs(v.x-v.y)*.2)
//      v+=cos(v.yx*i+vec2(0,i)+t)/i+.7;
//      o=tanh(exp(p.y*vec4(1,-1,-2,0))*exp(-4.*l.x)/o);
//
                for (float i = 1.0f; i <= 8.0f; i++) {

                    vec4 tmp = (sin(v.xyyx()) + 1.0f);
                    vec3 wave = vec3(tmp.x,tmp.y,tmp.z);
                    float diff = std::abs(v.x - v.y);
                    o = o + wave * diff * 0.2f;
                    v = v + cos(v.yx() * i + vec2(0.0f, i) + t) / i + 0.7f;
                }
                vec3 gradient = exp(vec3(1.0f, -1.0f, -2.0f) * p.y);
                o = tanh(gradient * exp(-4.0f * l) / o);
                uint8_t r = (o.x > 1.0f) ? 255 : (uint8_t)(o.x * 255.0f + 0.5f);
                uint8_t g = (o.x > 1.0f) ? 255 : (uint8_t)(o.y * 255.0f + 0.5f);
                uint8_t b = (o.x > 1.0f) ? 255 : (uint8_t)(o.z * 255.0f + 0.5f);
                fputc(r, f); //Red
                fputc(g, f); //Green
                fputc(b, f); //Blue
            }
        }
        fclose(f);
        printf("Generated %s\n", output_path);
    }
    return 0;
};
