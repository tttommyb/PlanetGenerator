#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "Shader.h"
#include <filesystem>
#include "stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <list>

std::list<glm::vec3>* points = new std::list<glm::vec3>();

float* vertices;

void cubeGeneration();

float yOffset = 0.0;
float xOffset = 0.0;
float alpha = 0.2f;
 
int subdivisions = 2;

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Template", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to init GLAD\n";
        return -1;
    }

    std::cout << "Current path is " << std::filesystem::current_path()<< std::endl;

    Shader ourShader("../../../Data/Shaders/shader.vs", "../../../Data/Shaders/shader.fs");

    cubeGeneration();
    vertices = new float[points->size() * 3];

    int i = 0;
    for (glm::vec3 point : *points)
    {
        vertices[i] = point.x;
        vertices[i + 1] = point.y;
        vertices[i + 2] = point.z;

        i += 3;
        std::cout << i << std::endl;
    }
    delete points;
    
    glViewport(0, 0, 800, 600);


    unsigned int VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    unsigned int VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);
    glEnableVertexAttribArray(0);

    ourShader.use();

    ourShader.setFloat("xOffset", xOffset);
    ourShader.setFloat("yOffset", yOffset);

    ourShader.use();

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::rotate(model, glm::radians(0.0f), glm::vec3(1.0f, 0.0f, 0.0f));

    int modelLoc = glGetUniformLocation(ourShader.ID, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    glm::mat4 view = glm::mat4(1.0f);
    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -20.0f));

    int viewLoc = glGetUniformLocation(ourShader.ID, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    glm::mat4 projection;
    projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);

    int projectionLoc = glGetUniformLocation(ourShader.ID, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

    glEnable(GL_DEPTH_TEST);


    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        ourShader.use();
       
        glBindVertexArray(VAO);
      

        glDrawArrays(GL_TRIANGLES, 0, points->size());

        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}


void cubeGeneration() 
{
    subdivisions++;
    float spacing = 2 / (subdivisions);
    glm::vec3* position;

    for(float z = -0.5; z <= 0.5; z += 1)
    {
       
        for (int xz = 0; xz < subdivisions; xz++)
        {
            for (int yz = 0; yz < subdivisions; yz++)
            {
                points->push_back(glm::vec3((xz * spacing) - 1, (yz * spacing) - 1, z));
            }
        }
    }

    for (float x = -0.5; x <= 0.5; x += 1)
    {
        for (int zx = 0; zx < subdivisions; zx++)
        {
            for (int yx = 0; yx < subdivisions; yx++)
            {
                points->push_back(glm::vec3(x, (yx * spacing) - 1, (zx * spacing) - 1));
            }
        }
    }

    for (float y = -0.5; y <= 0.5; y += 1)
    {
        for (int xy = 0; xy < subdivisions; xy++)
        {
            for (int zy = 0; zy < subdivisions; zy++)
            {
                points->push_back(glm::vec3((xy * spacing) - 1, y, (zy * spacing) - 1));
            }
        }
    }


 
   
}