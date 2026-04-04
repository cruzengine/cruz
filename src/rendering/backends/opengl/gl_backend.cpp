#include <cruz/rendering/backends/opengl/gl_backend.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cruz/rendering/backends/opengl/gl_shader.h>

void GlBackend::Initialize() {
    platform->MakeContextCurrent();
    gladLoadGLLoader((GLADloadproc)platform->GetProcAddress());

    glEnable(GL_MULTISAMPLE);

    glGenVertexArrays(1, &m_texVAO);
    glGenBuffers(1, &m_texVBO);

    platform->AddResizeCallback([this](int w, int h) {
        glViewport(0, 0, w, h);
    });
}

const Mat4& GlBackend::GetProjection() const {
    return m_projection;
}

void GlBackend::Resize(int width, int height) {
    if (width > 0 && height > 0) glViewport(0, 0, width, height);
}

void GlBackend::Update(float dt) {
    if (platform->WindowShouldClose()) return;
    if (platform->GetKeyPressed(GLFW_KEY_ESCAPE)) platform->SetWindowShouldClose(true);
}

void GlBackend::Clear(const float color[4]) {
    glClearColor(color[0], color[1], color[2], color[3]);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void GlBackend::SetViewport(int x, int y, int w, int h) {
    glViewport(x, y, w, h);
}

void GlBackend::SetPipeline(const PipelineSettings& s) {
    if (s.depthTest) glEnable(GL_DEPTH_TEST); else glDisable(GL_DEPTH_TEST);
    if (s.blend) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
    else glDisable(GL_BLEND);
}

Shader* GlBackend::CreateShader(const std::string& vs, const std::string& fs) {
    GLShader* shader = new GLShader();
    shader->Compile(vs, fs);
    return shader;
}

void GlBackend::UseShader(Shader* shader) {
    GLShader* gls = (GLShader*)shader;
    gls->Use();
}

void GlBackend::SetUniformMat4(Shader* shader, const std::string& name, const Mat4& mat) {
    GLShader* gls = (GLShader*)shader;
    gls->SetUniformMat4(name, mat.data);
}

void GlBackend::Draw(const std::vector<Vertex>& verts) {
    if (verts.empty()) return;
    UploadVertices(verts);
    DrawUploadedVertices();
}

void GlBackend::UploadVertices(const std::vector<Vertex>& verts) {
    if (vao) {
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
    }

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(Vertex), verts.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void GlBackend::Draw(const std::vector<ColoredVertex>& verts) {
    if (verts.empty()) return;

    if (vao) {
        glDeleteBuffers(1, &vbo);
        glDeleteVertexArrays(1, &vao);
    }

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(ColoredVertex), verts.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ColoredVertex), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(ColoredVertex), (void*)offsetof(ColoredVertex, r));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    glDrawArrays(GL_TRIANGLES, 0, verts.size());

}

void GlBackend::Draw(const std::vector<TexturedVertex>& verts) {
    if (verts.empty()) return;

    glBindVertexArray(m_texVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_texVBO);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(TexturedVertex), verts.data(), GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(TexturedVertex), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, sizeof(TexturedVertex), (void*)offsetof(TexturedVertex, r));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(TexturedVertex), (void*)offsetof(TexturedVertex, u));
    glEnableVertexAttribArray(2);

    glDrawArrays(GL_TRIANGLES, 0, verts.size());
}

void GlBackend::DrawUploadedVertices() {
    if (!vao) return;
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, GLsizei(3));
    glBindVertexArray(0);
}

void GlBackend::UploadTexture(const Texture& tex) {
    auto& gpu = gpuTextures[&tex];
    if (!gpu.IsUploaded()) gpu.Upload(tex);
}

void GlBackend::BindTexture(const Texture& tex) {
    auto& gpu = gpuTextures[&tex];
    if (!gpu.IsUploaded()) gpu.Upload(tex);

    GLuint h = gpu.GetHandle();
    if (h != currentTexture) {
        glBindTexture(GL_TEXTURE_2D, h);
        currentTexture = h;
    }
}

void GlBackend::UnbindTexture() {
    if (currentTexture != 0) {
        glBindTexture(GL_TEXTURE_2D, 0);
        currentTexture = 0;
    }
}

GlBackend::~GlBackend() {
    if (vao) glDeleteVertexArrays(1, &vao);
    if (vbo) glDeleteBuffers(1, &vbo);
    if (m_texVAO) glDeleteVertexArrays(1, &m_texVAO);
    if (m_texVBO) glDeleteBuffers(1, &m_texVBO);
}
