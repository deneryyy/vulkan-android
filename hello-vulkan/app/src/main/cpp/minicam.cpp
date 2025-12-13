#include "minicam.h"

#include <glm/ext/matrix_transform.hpp>

namespace vkt {
MiniCam::MiniCam()
    : pos(glm::vec3(2.0F)),
      front(glm::vec3(-2.0F, -2.0F, -2.0F)),
      up(glm::vec3(0.0F, 0.0F, 1.0F)) {}

glm::mat4 MiniCam::getViewMatrix() {
  return glm::lookAt(this->pos, this->pos + this->front, this->up);
}
}  // namespace vkt
