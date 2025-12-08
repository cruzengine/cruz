#include "webgl_texture.h"

WebGLTexture::WebGLTexture(Texture* tex) : texture(tex) {}

WebGLTexture::~WebGLTexture() {
    if (handle != 0) glDeleteTextures(1, &handle);
}

void WebGLTexture::Upload() {
    if (!texture || handle != 0) return;

    glGenTextures(1, &handle);
    glBindTexture(GL_TEXTURE_2D, handle);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texture->GetWidth(), texture->GetHeight(),
                 0, GL_RGBA, GL_UNSIGNED_BYTE, texture->GetData().data());

    glBindTexture(GL_TEXTURE_2D, 0);
}

void WebGLTexture::Bind() {
    if (!texture) return;
    if (handle == 0) Upload();
    glBindTexture(GL_TEXTURE_2D, handle);
}

void WebGLTexture::Unbind() {
    glBindTexture(GL_TEXTURE_2D, 0);
}
