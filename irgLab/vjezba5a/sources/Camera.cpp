#include "Camera.h"

Camera::Camera(glm::vec3 position, glm::vec3 front, glm::vec3 up, glm::vec3 right)
    : Transform(position, front, up, right) {}

glm::mat4 Camera::getPerspectiveMatrix(glm::vec2 screenSize) {
    //glm::mat4 projection = glm::perspective(
    //    zoom, // FOV
    //    screenSize.x / screenSize.y,         // širina / visina prozora
    //    1.0f,                // near
    //    100.0f               // far
    //);
    float ratio = screenSize.x / screenSize.y;
    glm::mat4 projection = glm::frustum(-0.5f*ratio, 0.5f*ratio, -0.5f, 0.5f, 1.0f, 100.0f);
    return projection;
    //return glm::mat4(1);
}

void Camera::setZoom(float zoom) {
    this->zoom = zoom;
}