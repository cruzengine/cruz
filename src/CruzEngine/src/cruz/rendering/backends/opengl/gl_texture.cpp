#include <cruz/rendering/backends/opengl/gl_texture.h>

GlTexture::GlTexture() {}

GlTexture::~GlTexture() {
    if (handle != 0) glDeleteTextures(1, &handle);
}

bool GlTexture::IsUploaded() const {
    return handle != 0;
}

GLuint GlTexture::GetHandle() const {
    return handle;
}

void GlTexture::Upload(const Texture& tex) {
    if (handle != 0) return;

    glGenTextures(1, &handle);
    glBindTexture(GL_TEXTURE_2D, handle);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, tex.GetWidth(), tex.GetHeight(), 0,
        GL_RGBA, GL_UNSIGNED_BYTE, tex.GetData().data());

    glBindTexture(GL_TEXTURE_2D, 0);
}
