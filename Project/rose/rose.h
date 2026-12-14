
/*
 *   Header [rose.h]
 */

#ifndef ROSE_ROSE_HEADER_GUARD
#define ROSE_ROSE_HEADER_GUARD

#include "rose_math.h"
#include "rose_enums.h"
#include <stdint.h>
#include <stdbool.h>

#define ROSE_CAMERA_DEFAULT            \
((ROSE_Camera) {                       \
.fov_degrees = 70.0f,                  \
.near_plane  = 0.1f,                   \
.far_plane   = 100.0f,                 \
.position    = ROSE_VEC3_ZERO,         \
.orientation = ROSE_QUAT_IDENTITY, })

#define ROSE_COLOR_RGBA(R, G, B, A)    \
((ROSE_Color) {                        \
.r = (((float)(R)) / 255.0f),          \
.g = (((float)(G)) / 255.0f),          \
.b = (((float)(B)) / 255.0f),          \
.a = (((float)(A)) / 255.0f), })

#define ROSE_COLOR_WHITE  ROSE_COLOR_RGBA(255, 255, 255, 255)
#define ROSE_COLOR_BLACK  ROSE_COLOR_RGBA(  0,   0,   0, 255)
#define ROSE_COLOR_RED    ROSE_COLOR_RGBA(255,   0,   0, 255)
#define ROSE_COLOR_GREEN  ROSE_COLOR_RGBA(  0, 255,   0, 255)
#define ROSE_COLOR_BLUE   ROSE_COLOR_RGBA(  0,   0, 255, 255)
#define ROSE_COLOR_CYAN   ROSE_COLOR_RGBA(  0, 255, 255, 255)
#define ROSE_COLOR_PURPLE ROSE_COLOR_RGBA(255,   0, 255, 255)
#define ROSE_COLOR_YELLOW ROSE_COLOR_RGBA(255, 255,   0, 255)
#define ROSE_COLOR_TRANS  ROSE_COLOR_RGBA(255, 255, 255,   0)

typedef struct ROSE_Image   ROSE_Image;
typedef struct ROSE_Texture ROSE_Texture;
typedef struct ROSE_Shape   ROSE_Shape;
typedef struct ROSE_Sprite  ROSE_Sprite;
typedef struct ROSE_Font    ROSE_Font;
typedef struct ROSE_Text    ROSE_Text;
typedef struct ROSE_Mesh    ROSE_Mesh;

typedef struct ROSE_Color {
	float r, g, b, a;
} ROSE_Color;

typedef struct ROSE_Vertex2D { // ROSE_Vec2 ?
	float x, y;
	float u, v;
	ROSE_Color color;
} ROSE_Vertex2D;

typedef struct ROSE_Vertex3D { // ROSE_Vec3 / ROSE_Vec2 ?
	float x, y, z;
	float u, v;
	ROSE_Color color;
} ROSE_Vertex3D;

typedef struct ROSE_Camera {
	float fov_degrees;
	float near_plane;
	float far_plane;
	ROSE_Vec3 position;
	ROSE_Quat orientation;
} ROSE_Camera;

void ROSE_Init(const char* title, unsigned width, unsigned height);
void ROSE_Quit(void);
void ROSE_WindowVSync(bool vsync);
bool ROSE_WindowMinimized(void);
bool ROSE_WindowIsOpen(void);
//void   ROSE_WindowMaxFPS(float max); // set global fps cap to value passed to 'max' (vsync overrides if vsync is enabled if max fps is set to higher than refresh rate)
//float  ROSE_WindowFPS(void);         // returns the current framerate, averaged over the last maybe ~0.5 seconds or over the last ~10 to ~20 frames.
//float  ROSE_FrameDelta(void);        // returns amount of time since last frame (units?).
//double ROSE_Time(void);              // returns total time elapsed since ROSE_Init() was called (units?).
//int64_t ROSE__Ticks(); // ???
void ROSE_FrameClear(ROSE_Color color);
void ROSE_FrameRender(void);

//bool      ROSE_MousePressing(ROSE_BUTTON button);
//bool      ROSE_MousePressed(ROSE_BUTTON button);
//bool      ROSE_MouseReleased(ROSE_BUTTON button);
//float     ROSE_MouseScroll(void);
//ROSE_Vec2 ROSE_MousePosition(void);
//ROSE_Vec2 ROSE_MouseVelocity(void);
//void      ROSE_MouseCursorHide(void);
//void      ROSE_MouseCursorReveal(void);
//
//bool      ROSE_KeyboardPressing(ROSE_SCANCODE scancode);
//bool      ROSE_KeyboardPressed(ROSE_SCANCODE scancode);
//bool      ROSE_KeyboardReleased(ROSE_SCANCODE scancode);

ROSE_Image*   ROSE_ImageCreate(unsigned width, unsigned height);
void          ROSE_ImageDestroy(ROSE_Image* image);
ROSE_Image*   ROSE_ImageLoadPNG(const char* path);
void          ROSE_ImageSavePNG(const ROSE_Image* image, const char* path);
ROSE_Color    ROSE_ImageGetPixel(const ROSE_Image* image, unsigned xpos, unsigned ypos);
void          ROSE_ImageSetPixel(ROSE_Image* image, unsigned xpos, unsigned ypos, ROSE_Color color);
void          ROSE_ImageFill(ROSE_Image* image, ROSE_Color color);
void          ROSE_ImageResize(ROSE_Image* image, unsigned width, unsigned height);
void          ROSE_ImageSize(const ROSE_Image* image, unsigned* out_width, unsigned* out_height);
uint32_t*     ROSE_ImageCopyPixels(const ROSE_Image* image);

ROSE_Texture* ROSE_TextureCreate(const ROSE_Image* image);
void          ROSE_TextureDestroy(ROSE_Texture* texture);

ROSE_Shape*   ROSE_ShapeCreate(const ROSE_Vertex2D* vertices, unsigned count);
void          ROSE_ShapeDestroy(ROSE_Shape* shape);
void          ROSE_ShapeDraw(const ROSE_Shape* shape, float xpos, float ypos, float scale, ROSE_Color color, const ROSE_Texture* texture, ROSE_PRIMITIVE primitive); // vec2 position

ROSE_Sprite*  ROSE_SpriteCreate(const ROSE_Image* image);
void          ROSE_SpriteDestroy(ROSE_Sprite* sprite);
void          ROSE_SpriteRegion(ROSE_Sprite* sprite, unsigned xpos, unsigned ypos, unsigned width, unsigned height);
void          ROSE_SpriteDraw(const ROSE_Sprite* sprite, float xpos, float ypos, float scale, ROSE_Color color); // vec 2 position

ROSE_Font*    ROSE_FontCreate(const char* path, unsigned size);
void          ROSE_FontDestroy(ROSE_Font* font);

ROSE_Text*    ROSE_TextCreate(ROSE_Font* font, const char* format, ...);
void          ROSE_TextDestroy(ROSE_Text* text);
void          ROSE_TextUpdate(ROSE_Text* text, const char* format, ...);
void          ROSE_TextSize(const ROSE_Text* text, unsigned* width, unsigned* height);
void          ROSE_TextDraw(const ROSE_Text* text, float xpos, float ypos, float scale, ROSE_Color color); // vec 2 position

ROSE_Mesh*    ROSE_MeshCreate(const ROSE_Vertex3D* vertices, unsigned count);
void          ROSE_MeshDestroy(ROSE_Mesh* mesh);
void          ROSE_MeshUpdate(ROSE_Mesh* mesh, const ROSE_Vertex3D* vertices, unsigned count);
void          ROSE_MeshDraw(ROSE_Mesh* mesh, ROSE_Vec3 position, float scale, ROSE_Quat orientation, ROSE_Color color, const ROSE_Texture* texture, ROSE_PRIMITIVE primitive, ROSE_Camera camera);

// i probably do want to use draw info structs

#endif /* ROSE_ROSE_HEADER_GUARD */

