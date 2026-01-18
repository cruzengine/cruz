#include <cruz/core/camera.h>

Mat4 Camera::GetVPMatrix() const {
    return GetProjectionMatrix() * GetViewMatrix();
}