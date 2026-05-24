#include "Camera.h"
#include "MyGLM.h"

Camera::Camera(glm::vec3 position, glm::vec3 front, glm::vec3 up, glm::vec3 right)
    : Transform(position, front, up, right) {}

glm::mat4 Camera::getPerspectiveMatrix(glm::vec2 screenSize) {
    glm::mat4 projection = glm::perspective(
        glm::radians(zoom), // FOV
        screenSize.x / screenSize.y,         // širina / visina prozora
        1.0f,                // near
        100.0f               // far
    );
    float ratio = screenSize.x / screenSize.y;
    //glm::mat4 projection = glm::frustum(-0.5f*ratio, 0.5f*ratio, -0.5f, 0.5f, 1.0f, 100.0f);
    //glm::mat4 projection = MyGLM::frustum(-0.5f * ratio, 0.5f * ratio, -0.5f, 0.5f, 1.0f, 100.0f);
    return projection;
}

float Camera::getZoom() {
    return zoom;
}

void Camera::setZoom(float zoom) {
    if (zoom > 120.0f)
        zoom = 120.0f;
    else if (zoom < 3.0f)
        zoom = 3.0f;
    this->zoom = (zoom);
}