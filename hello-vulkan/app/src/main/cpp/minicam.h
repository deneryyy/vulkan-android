#include <glm/glm.hpp>

namespace vkt {
class MiniCam {
 private:
  glm::vec3 pos;
  glm::vec3 front;
  glm::vec3 up;

 public:
  MiniCam();
  glm::mat4 getViewMatrix();
};
}  // namespace vkt
