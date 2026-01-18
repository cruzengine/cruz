#pragma once
#include <string>
#include <vector>
#include <cruz/core/asset.h>
#include <optional>

class Texture : public Asset {
public:
    Texture(const std::string& name, int width, int height, std::vector<unsigned char>&& data);
    static Texture* LoadFromPNG(const std::string& path, const std::string& name);

    int GetWidth() const;
    int GetHeight() const;
    const std::vector<unsigned char>& GetData() const;

private:
    int m_width;
    int m_height;
    std::vector<unsigned char> m_data;
};
