#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "Shader.h"
#include <filesystem>
#include "stb_image.h"
#define STB_PERLIN_IMPLEMENTATION
#include "stb_perlin.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <list>
#include "Sphere.h"
#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

void processInput(GLFWwindow* window);

struct TerrainParams {
    float noiseScale = 2.0f;
    float heightScale = 1.0f;
    int octaves = 5;
    float persistance = 0.5f;
    float lacunarity = 2.0f;
    float oceanLevel = 0.5f;
    float frequency = 2.0f;
    float amplitude = 0.4f;
} terrain;

float yOffset = 10.0;
float xOffset = 0.0;
float alpha = 0.2f;
 
int subdivisions = 100;

float yaw = 0.0;
float pitch = 0.0;
float zoom = -20.0;

float radius = 5.0f;


int main() {

    srand(time(NULL));

    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(1920, 1080, "Planet Generator", nullptr, nullptr);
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

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");


    std::cout << "Current path is " << std::filesystem::current_path()<< std::endl;

    Shader ourShader("../../../Data/Shaders/shader.vs", "../../../Data/Shaders/shader.fs");

    std::unique_ptr<Sphere> planet_surface = std::make_unique<Sphere>(subdivisions, true, radius);
    std::unique_ptr<Sphere> water = std::make_unique<Sphere>(subdivisions, false, radius + 0.99);
    

 
    glViewport(0, 0, 1920, 1080);


    ourShader.use();

    ourShader.setFloat("xOffset", xOffset);
    ourShader.setFloat("yOffset", yOffset);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::rotate(model, glm::radians(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

    int modelLoc = glGetUniformLocation(ourShader.ID, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    glm::mat4 view = glm::mat4(1.0f);
    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -20.0f));

    int viewLoc = glGetUniformLocation(ourShader.ID, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    glm::mat4 projection;
    projection = glm::perspective(glm::radians(45.0f), 1920.0f / 1080.0f, 0.1f, 100.0f);

    int projectionLoc = glGetUniformLocation(ourShader.ID, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));



    glEnable(GL_DEPTH_TEST);

    glPointSize(8.0f);


    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.0f, 0.0f, 0.0f, 0.1f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Planet Terrain");

        ImGui::SliderFloat("Noise Scale", &terrain.noiseScale, 0.1f, 10.0f);
        ImGui::SliderFloat("Height Scale", &terrain.heightScale, 0.0f, 5.0f);
        ImGui::SliderInt("Octaves", &terrain.octaves, 1, 8);
        ImGui::SliderFloat("Persistance", &terrain.persistance, 0.1f, 0.9f);
        ImGui::SliderFloat("Lacunarity", &terrain.lacunarity, 1.5f, 3.0f);
        ImGui::SliderFloat("Ocean Level", &terrain.oceanLevel, 0.0f, 1.0f);
        ImGui::SliderFloat("Frequency", &terrain.frequency, 0.0f, 5.0f);
        ImGui::SliderFloat("Amplitude", &terrain.amplitude, 0.0f, 1.0f);
        

        ImGui::End();



        ourShader.use();

        ourShader.setFloat("uNoiseScale", terrain.noiseScale);
        ourShader.setFloat("uHeightScale", terrain.heightScale);
        ourShader.setInt("uOctaves", terrain.octaves);
        ourShader.setFloat("uPersistance", terrain.persistance);
        ourShader.setFloat("uLacunarity", terrain.lacunarity);
        ourShader.setFloat("uOceanLevel", terrain.oceanLevel);
        ourShader.setFloat("uBaseFrequency", terrain.frequency);
        ourShader.setFloat("uBaseAmplitude", terrain.amplitude);
      

        processInput(window);


        view = glm::mat4(1.0f);
        view = glm::translate(view, glm::vec3(0.0f, 0.0f, zoom));


        model = glm::mat4(1.0f);

        model = glm::rotate(model, glm::radians(yaw), glm::vec3(0.0f, 1.0f, 0.0f));
        //model = glm::rotate(model, glm::radians(pitch), glm::vec3(100.0f, 0.0f, 0.0f));
       
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));




        ourShader.setFloat("time", glfwGetTime());

        ourShader.setFloat("radius", radius);

        glBindVertexArray(planet_surface->getVAO());
        glDrawElements(GL_TRIANGLES, planet_surface->getOrderSize(), GL_UNSIGNED_INT, 0);
        //glDrawArrays(GL_POINTS, 0, planet_surface->points.size());
      
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
    {
        yaw += 0.2f;
        if (yaw < 0)
        {
            yaw = 360;
        }


    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
    {
        yaw -= 0.2f;
        if (yaw > 360)
        {
            yaw = 0;
        }
    }

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
    {
        pitch += 0.4f;
        if (pitch > 360)
        {
            pitch = 0;
        }


    }
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
    {
        pitch -= 0.4f;
        if (pitch < 0)
        {
            pitch = 360;
        }
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
    {
        if (zoom < -10.0)
        {
            zoom += 0.5f;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
    {
        if (zoom > -50)
        {
            zoom -= 0.5f;
        }
    }
} 

