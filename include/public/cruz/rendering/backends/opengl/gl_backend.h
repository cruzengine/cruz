#pragma once
#include <cruz/core/rendering_backend.h>
#include "gl_texture.h"
#include <unordered_map>

class GlBackend : public RenderingBackend {
public:
    void Initialize() override;
    void Resize(int width, int height) override;
    void Update(float dt) override;
    void Clear(const float color[4]) override;
    void SetViewport(int x, int y, int w, int h) override;
    void SetPipeline(const PipelineSettings& s) override;
    Shader* CreateShader(const std::string& vs, const std::string& fs) override;
    void UseShader(Shader* shader) override;
    void SetUniformMat4(Shader* shader, const std::string& name, const Mat4& mat) override;

    void Draw(const std::vector<Vertex>& verts) override;
    void Draw(const std::vector<ColoredVertex>& verts) override;
    void Draw(const std::vector<TexturedVertex>& verts) override;

    void UploadTexture(const Texture& tex) override;
    void BindTexture(const Texture& tex) override;
    void UnbindTexture() override;

    const Mat4& GetProjection() const;

    ~GlBackend();

private:
    GLuint vao = 0, vbo = 0;
    GLuint m_texVAO = 0, m_texVBO = 0;

    std::unordered_map<const Texture*, GlTexture> gpuTextures;
    GLuint currentTexture = 0;

    const Mat4 m_projection;

    void UploadVertices(const std::vector<Vertex>& verts);
    void DrawUploadedVertices();
};
