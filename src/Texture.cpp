#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "Texture.h"
#include <iostream>

GLuint CreateTexture2D(const char* path, bool flipY, bool genMipmaps) {
    stbi_set_flip_vertically_on_load(flipY);
    int w=0,h=0,ch=0;
    unsigned char* px = stbi_load(path, &w, &h, &ch, 4);
    if (!px) {
        std::cerr << "Failed to load texture: " << path << "\n";
        return 0;
    }

    GLuint tex=0;
    glGenTextures(1, &tex);
    glActiveTexture(GL_TEXTURE0);            // default 0
    glBindTexture(GL_TEXTURE_2D, tex);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
    if (genMipmaps) glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, genMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(px);
    glBindTexture(GL_TEXTURE_2D, 0);
    return tex;
}

GLuint CreateCubemapTexture(const char* posx,
                            const char* negx,
                            const char* posy,
                            const char* negy,
                            const char* posz,
                            const char* negz,
                            bool flipY) {
    const char* faces[6] = { posx, negx, posy, negy, posz, negz };
    GLenum targets[6] = {
        GL_TEXTURE_CUBE_MAP_POSITIVE_X,
        GL_TEXTURE_CUBE_MAP_NEGATIVE_X,
        GL_TEXTURE_CUBE_MAP_POSITIVE_Y,
        GL_TEXTURE_CUBE_MAP_NEGATIVE_Y,
        GL_TEXTURE_CUBE_MAP_POSITIVE_Z,
        GL_TEXTURE_CUBE_MAP_NEGATIVE_Z
    };

    stbi_set_flip_vertically_on_load(flipY);
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_CUBE_MAP, tex);

    int w = 0, h = 0, ch = 0;
    for (int i = 0; i < 6; ++i) {
        unsigned char* data = stbi_load(faces[i], &w, &h, &ch, 4);
        if (!data) {
            std::cerr << "Failed to load cubemap face: " << faces[i] << "\n";
            glDeleteTextures(1, &tex);
            glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
            return 0;
        }
        glTexImage2D(targets[i], 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        stbi_image_free(data);
    }

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
    return tex;
}
