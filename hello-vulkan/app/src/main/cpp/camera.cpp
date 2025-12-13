#include "camera.h"

namespace vkt {
  Camera::Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch,
                 float roll)
      : front(glm::vec3(-2.0F, -2.0F, -2.0F)),
        movementSpeed(SPEED),
        mouseSensitivity(SENSITIVITY),
        fov(FOV) {
    this->position = position;
    this->worldUp = up;
    this->yaw = yaw;
    this->pitch = pitch;
    this->roll = roll;
    updateCameraVectors();
  }

  Camera::Camera(float posX, float posY, float posZ, float upX, float upY,
                 float upZ, float yaw, float pitch, float roll)
      : front(glm::vec3(0.0f, 0.0f, -1.0f)),
        movementSpeed(SPEED),
        mouseSensitivity(SENSITIVITY),
        fov(FOV) {
    this->position = glm::vec3(posX, posY, posZ);
    this->worldUp = glm::vec3(upX, upY, upZ);
    this->yaw = yaw;
    this->pitch = pitch;
    this->roll = roll;
    updateCameraVectors();
  }

  glm::mat4 Camera::getViewMatrix() {
    glm::mat4 rollMat =
        glm::rotate(glm::mat4(1.0F), glm::radians(this->roll), this->front);
    return glm::lookAt(position, position + front, glm::mat3(rollMat) * up);
  }

  void Camera::processKeyboard(CameraMovement direction, float deltaTick) {
    float velocity = movementSpeed * deltaTick;
    if (direction == FORWARD) position += front * velocity;
    if (direction == BACKWARD) position -= front * velocity;
    if (direction == LEFT) {
      roll -= 2.0F;
      if (roll < -10.0F) roll = -10.0F;
      position -= right * velocity;
    }
    if (direction == RIGHT) {
      roll += 2.0F;
      if (roll > 10.0F) roll = 10.0F;
      position += right * velocity;
    }
    if (direction == UP) position += worldUp * velocity;
    if (direction == DOWN) position -= worldUp * velocity;
  }

  void Camera::processMouseMovement(float xoffset, float yoffset,
                                    bool constrainPitch) {
    xoffset *= mouseSensitivity;
    yoffset *= mouseSensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (constrainPitch) {
      if (pitch > 89.0F) pitch = 89.0F;
      if (pitch < -89.0F) pitch = -89.0F;
    }

    updateCameraVectors();
  }

  void Camera::processMouseScroll(float yoffset) {
    movementSpeed += (float)yoffset;
    if (movementSpeed < 1.0f) movementSpeed = 1.0f;
    if (movementSpeed > 25.0f) movementSpeed = 25.0f;
  }

  void Camera::updateCameraVectors() {
    glm::vec3 front;
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    this->front = glm::normalize(front);
    this->right = glm::normalize(glm::cross(this->front, worldUp));
    this->up = glm::normalize(glm::cross(right, this->front));
  }
}
