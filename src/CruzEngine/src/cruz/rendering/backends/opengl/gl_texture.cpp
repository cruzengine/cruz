#include "gl_texture.h"

GlTexture::GlTexture(Texture* cpuTexture)
    : cpuTexture(cpuTexture)
{}

GlTexture::~GlTexture() {
    if (m_handle != 0)
        glDeleteTextures(1, &m_handle);
}

void GlTexture::Upload() {
    if (!cpuTexture || m_handle != 0) return;

    glGenTextures(1, &m_handle);
    glBindTexture(GL_TEXTURE_2D, m_handle);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, cpuTexture->GetWidth(), cpuTexture->GetHeight(),
                 0, GL_RGBA, GL_UNSIGNED_BYTE, cpuTexture->GetData().data());

    glBindTexture(GL_TEXTURE_2D, 0);
}
