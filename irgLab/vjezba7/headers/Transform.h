#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>

class Curve;

class Transform {
private:
public:
    glm::vec3 position;
    glm::vec3 front;
    glm::vec3 up;
    glm::vec3 right;
    glm::vec3 scale;
    glm::mat4 rotation;
    float pitch = 0.0f;
    float yaw = 90.0f;

    Transform() = default;
    Transform(glm::vec3 position, glm::vec3 front, glm::vec3 view_up, glm::vec3 right = glm::vec3(0.0f));

    glm::mat4 getModelMatrix();
    glm::mat4 getViewMatrix();

    void rotateFPS(float offset, float yOffset, bool constrainPitch = true);
    void rotate(glm::mat4& rot);

    void globalMove(glm::vec3 delta);
    void localMove(glm::vec3 delta);

    void setOrientation(glm::vec3 orient, glm::vec3 view_up);
    void setPosition(glm::vec3 position);
    void setScale(glm::vec3 s);

    void update(float deltaTime);

    void registerAnimation(Curve krivulja);
};