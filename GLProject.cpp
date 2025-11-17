// GLProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

// GLProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <learnopengl/shader_m.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include "Polygon.cpp"

using namespace glm;

int width = 800;
int height = 600;

float hourAngle = 0.0f;
float minuteAngle = 0.0f;
float secondAngle = 0.0f;

vec3 cameraPos = vec3(0.0f, 0.0f, 4.0f);
vec3 cameraFront = vec3(0.0f, 0.0f, -1.0f);
vec3 cameraUp = vec3(0.0f, 1.0f, 0.0f);

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    const float cameraSpeed = 0.02f;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPos -= normalize(cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPos += normalize(cross(cameraFront, cameraUp)) * cameraSpeed;

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        hourAngle += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        minuteAngle += 0.01f;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        secondAngle += 0.01f;
}

int main()
{
    glfwInit();
    GLFWwindow* window = glfwCreateWindow(width, height, "Wall Clock", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    glEnable(GL_DEPTH_TEST);

    Shader ourShader("./shaders/vs/L3.vs", "./shaders/fs/L3.fs");

    std::vector<vec3> wallVertices = {
        vec3(-1.5f, -1.5f, -0.1f),
        vec3(1.5f, -1.5f, -0.1f),
        vec3(1.5f, 1.5f, -0.1f),
        vec3(-1.5f, 1.5f, -0.1f)
    };
    Polygon wall = Polygon(wallVertices, vec3(0.6f, 0.6f, 0.6f));

    std::vector<vec3> clockFace = {
        vec3(-1.0f, -1.0f, 0.0f),
        vec3(1.0f, -1.0f, 0.0f),
        vec3(1.0f, 1.0f, 0.0f),
        vec3(-1.0f, 1.0f, 0.0f)
    };
    Polygon clock = Polygon(clockFace, vec3(0.2f, 0.2f, 0.2f));

    std::vector<vec3> hourHand = {
        vec3(0.02f, 0.0f, 0.01f),
        vec3(-0.02f, 0.0f, 0.01f),
        vec3(-0.02f, 0.5f, 0.01f),
        vec3(0.02f, 0.5f, 0.01f)
    };
    Polygon hour = Polygon(hourHand, vec3(1.0f, 0.0f, 0.0f));

    std::vector<vec3> minuteHand = {
        vec3(0.015f, 0.0f, 0.01f),
        vec3(-0.015f, 0.0f, 0.01f),
        vec3(-0.015f, 0.7f, 0.01f),
        vec3(0.015f, 0.7f, 0.01f)
    };
    Polygon minute = Polygon(minuteHand, vec3(0.0f, 1.0f, 0.0f));

    std::vector<vec3> secondHand = {
        vec3(0.01f, 0.0f, 0.01f),
        vec3(-0.01f, 0.0f, 0.01f),
        vec3(-0.01f, 0.9f, 0.01f),
        vec3(0.01f, 0.9f, 0.01f)
    };
    Polygon second = Polygon(secondHand, vec3(0.0f, 0.0f, 1.0f));

    std::vector<Polygon> numbers;
    for (int i = 1; i <= 12; ++i) {
        float angle = radians(30.0f * i);
        float radius = 0.85f;
        float x = radius * cos(angle);
        float y = radius * sin(angle);

        std::vector<vec3> digitShape;
        switch (i) {
        case 1:
            digitShape = {
                vec3(x + 0.01f, y + 0.05f, 0.02f),
                vec3(x - 0.01f, y + 0.05f, 0.02f),
                vec3(x - 0.01f, y - 0.05f, 0.02f),
                vec3(x + 0.01f, y - 0.05f, 0.02f)
            };
            break;
        case 2:
            digitShape = {
                vec3(x + 0.03f, y + 0.05f, 0.02f),
                vec3(x - 0.03f, y + 0.05f, 0.02f),
                vec3(x - 0.03f, y + 0.02f, 0.02f),
                vec3(x + 0.03f, y + 0.02f, 0.02f)
            };
            break;
        case 3:
            digitShape = {
                vec3(x + 0.03f, y + 0.05f, 0.02f),
                vec3(x - 0.03f, y + 0.05f, 0.02f),
                vec3(x - 0.03f, y + 0.02f, 0.02f),
                vec3(x + 0.03f, y + 0.02f, 0.02f)
            };
            break;
        default:
            digitShape = {
                vec3(x + 0.02f, y + 0.02f, 0.02f),
                vec3(x - 0.02f, y + 0.02f, 0.02f),
                vec3(x - 0.02f, y - 0.02f, 0.02f),
                vec3(x + 0.02f, y - 0.02f, 0.02f)
            };
            break;
        }

        numbers.push_back(Polygon(digitShape, vec3(1.0f, 1.0f, 0.0f)));
    }

    ourShader.use();
    mat4 projection = perspective(radians(45.0f), (float)width / (float)height, 0.1f, 100.0f);
    ourShader.setMat4("projection", projection);

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.3f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        mat4 view = lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        ourShader.setMat4("view", view);

        mat4 identity = mat4(1.0f);

        wall.transformation(identity);
        wall.draw(ourShader);

        clock.transformation(identity);
        clock.draw(ourShader);

        mat4 hourTransform = rotate(identity, hourAngle, vec3(0.0f, 0.0f, 1.0f));
        hour.transformation(hourTransform);
        hour.draw(ourShader);

        mat4 minuteTransform = rotate(identity, minuteAngle, vec3(0.0f, 0.0f, 1.0f));
        minute.transformation(minuteTransform);
        minute.draw(ourShader);

        mat4 secondTransform = rotate(identity, secondAngle, vec3(0.0f, 0.0f, 1.0f));
        second.transformation(secondTransform);
        second.draw(ourShader);

        for (auto& number : numbers) {
            number.transformation(identity);
            number.draw(ourShader);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
