#pragma once
#include <GL/glew.h>

GLuint CreateTexture2D(const char* path, bool flipY = true, bool genMipmaps = true);

// faces in order: +x, -x, +y, -y, +z, -z
GLuint CreateCubemapTexture(const char* posx,
                            const char* negx,
                            const char* posy,
                            const char* negy,
                            const char* posz,
                            const char* negz,
                            bool flipY = false);
