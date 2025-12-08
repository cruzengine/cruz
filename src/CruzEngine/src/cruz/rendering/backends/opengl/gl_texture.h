#pragma once
#include <cruz/core/texture.h>
#include <glad/glad.h>

class GlTexture {
public:
    GlTexture(Texture* cpuTexture);
    ~GlTexture();

    void Upload();
    bool IsUploaded() const { return m_handle != 0; }
    GLuint GetHandle() const { return m_handle; }

private:
    Texture* cpuTexture;
    GLuint m_handle = 0;
};
