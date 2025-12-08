#pragma once

#include <GLES3/gl3.h>
#include <cruz/core/texture.h>

class WebGLTexture {
public:
    WebGLTexture(Texture* tex);
    ~WebGLTexture();

    void Upload();
    void Bind();
    void Unbind();

    GLuint GetHandle() const { return handle; }

private:
    Texture* texture;
    GLuint handle = 0;
};
