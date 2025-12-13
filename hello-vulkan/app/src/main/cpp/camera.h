#include <glm/detail/qualifier.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float3.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

namespace vkt {
const float YAW = -90.0F;
const float PITCH = 0.0F;
const float ROLL = 0.0F;
const float SPEED = 5.5F;
const float SENSITIVITY = 0.1F;
const float FOV = 90.0F;

enum CameraMovement { FORWARD, BACKWARD, LEFT, RIGHT, UP, DOWN };

class Camera {
 public:
  glm::vec3 position;
  glm::vec3 front;
  glm::vec3 up;
  glm::vec3 right;
  glm::vec3 worldUp;

  float yaw;
  float pitch;
  float roll;

  float movementSpeed;
  float mouseSensitivity;
  float fov;

  Camera(glm::vec3 position = glm::vec3(2.0F, 2.0F, 2.0F),
         glm::vec3 up = glm::vec3(0.0F, 1.0F, 0.0F), float yaw = YAW,
         float pitch = PITCH, float roll = ROLL);

  Camera(float posX, float posY, float posZ, float upX, float upY, float upZ,
         float yaw, float pitch, float roll);

  glm::mat4 getViewMatrix();

  void processKeyboard(CameraMovement direction, float deltaTime);
  void processMouseMovement(float xoffset, float yoffset,
                            bool constrainPitch = true);
  void processMouseScroll(float yoffset);

 private:
  void updateCameraVectors();
};

}  // namespace vkt
