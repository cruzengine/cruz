#pragma once
#include <glad/glad.h>
#include <cruz/core/texture.h>

class GlTexture {
public:
    GlTexture();
    ~GlTexture();
    void Upload(const Texture& tex);
    GLuint GetHandle() const;
    bool IsUploaded() const;

private:
    GLuint handle = 0;
};
