#pragma once
#include <glad/glad.h>
#include <iostream>
#include "Shader.h"
#include <filesystem>
#include "stb_image.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <list>

class Sphere
{
private:

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 colour;
        glm::vec3 normal;
        int biome; // 0-Grassy 1-Desert 2-Snowy 
    };

    struct Key
    {
        int x, y, z;

        bool operator==(const Key& other) const {
            return x == other.x &&
                y == other.y &&
                z == other.z;
        }
    };

    struct KeyHash {
        size_t operator()(const Key& k) const {
            return ((k.x * 73856093) ^
                (k.y * 19349663) ^
                (k.z * 83492791));
        }
    };

    std::vector<std::vector<int>> faces[6];
    std::unordered_map<Key, int, KeyHash> vertex_map;
    std::vector<uint32_t> order;
    int subdivisions;
    float radius = 1.0f;

    float* vertices;

    unsigned int VAO;
    unsigned int VBO;
    unsigned int EBO;

    bool gen_terrain = false;

public:
    Sphere(int subdivisions, bool generate_terrain, float radius);
    void cubeGeneration();
    void connectPoints();
    int getVertex(Key key, glm::vec3 position, int face);
    Key cubeKey(int face, int i, int j);
    glm::vec3 cubePosFromKey(const Key& k, int N);
    glm::vec3 cubeToSphere(const glm::vec3& p);
    void generateTerrain();
    float fbm(glm::vec3 pos);
    unsigned int getVAO()
    {
        return VAO;
    }
    unsigned int getOrderSize()
    {
        return order.size();
    }

    std::vector<Vertex> points;



};