#include "Camera.h"

glm::mat4 Camera::getPerspectiveMatrix(glm::vec2 screenSize) {
    glm::mat4 projection = glm::perspective(
        zoom, // FOV
        screenSize.x / screenSize.y,         // širina / visina prozora
        1.0f,                // near
        100.0f               // far
    );
    //return projection;
    return glm::mat4(1);
}

void Camera::setZoom(float zoom) {
    this->zoom = zoom;
}