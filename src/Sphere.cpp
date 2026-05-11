#include "Sphere.h"
#include "stb_perlin.h"

Sphere::Sphere(int sv, bool trrn, float rad)
{
    subdivisions = sv;
    radius = rad;
    gen_terrain = trrn;

    for (int face = 0; face < 6; face++)
    {
        faces[face].resize(subdivisions + 1);

        for (int i = 0; i <= subdivisions; i++)
        {
            faces[face][i].resize(subdivisions + 1);
        }
    }

    cubeGeneration();
    connectPoints();

    if(trrn)
    {
        //generateTerrain();
    }

    vertices = new float[points.size() * 6];

    int i = 0;
    for (Vertex point : points)
    {
        vertices[i] = point.position.x;
        vertices[i + 1] = point.position.y;
        vertices[i + 2] = point.position.z;
        vertices[i + 3] = point.colour.x;
        vertices[i + 4] = point.colour.y;
        vertices[i + 5] = point.colour.z;

        i += 6;
    }


    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);


    glBufferData(GL_ARRAY_BUFFER, points.size() * 6 * sizeof(float), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, order.size() * sizeof(uint32_t), order.data(), GL_STATIC_DRAW);


    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);


    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);


 
}

void Sphere::cubeGeneration()
{
    for (int face = 0; face < 6; face++)
    {
        for (int i = 0; i <= subdivisions; i++)
        {
            for (int j = 0; j <= subdivisions; j++)
            {
                Key key = cubeKey(face, i, j);
                glm::vec3 cube_pos = cubePosFromKey(key, subdivisions);
                glm::vec3 world_pos = cubeToSphere(cube_pos);

                faces[face][i][j] = getVertex(key, world_pos * (1.0f), face);
            }
        }
    }

}


Sphere::Key Sphere::cubeKey(int face, int i, int j)
{
    int u = i * 2 - subdivisions;
    int v = j * 2 - subdivisions;

    switch (face)
    {
    case 0: return{ u, v, subdivisions };
    case 1: return{ -u, v, -subdivisions };

    case 2: return{ subdivisions, v, -u };
    case 3: return{ -subdivisions, v, u };

    case 4: return{ u, subdivisions, -v };
    case 5: return{ u, -subdivisions, v };
    }
    return{ 0, 0,0 };


}

glm::vec3 Sphere::cubePosFromKey(const Key& k, int N)
{
    return glm::vec3(k.x / float(N), k.y / float(N), k.z / float(N));
}


//https://mathproofs.blogspot.com/2005/07/mapping-cube-to-sphere.html
glm::vec3 Sphere::cubeToSphere(const glm::vec3& p)
{
    glm::vec3 p2 = p * p;
    
    if (gen_terrain) {
        return glm::vec3(
            p.x * sqrt(1.0f - (p2.y + p2.z) * 0.5f + (p2.y * p2.z) / 3.0f),
            p.y * sqrt(1.0f - (p2.z + p2.x) * 0.5f + (p2.z * p2.x) / 3.0f),
            p.z * sqrt(1.0f - (p2.x + p2.y) * 0.5f + (p2.x * p2.y) / 3.0f)
        );
    }
    else {
        return glm::vec3(
            p.x * sqrt(1.0f - (p2.y + p2.z) * 0.5f + (p2.y * p2.z) / 3.0f),
            p.y * sqrt(1.0f - (p2.z + p2.x) * 0.5f + (p2.z * p2.x) / 3.0f),
            p.z * sqrt(1.0f - (p2.x + p2.y) * 0.5f + (p2.x * p2.y) / 3.0f)
        ) * radius;
    }

}

int Sphere::getVertex(Key key, glm::vec3 position, int face)
{
    auto it = vertex_map.find(key);
    if (it != vertex_map.end())
    {
        return it->second;
    }

    int new_index = static_cast<int>(points.size());


    Vertex vert;
    vert.position = position;
    if (face < 2)
    {
        vert.colour = glm::vec3(1.0f, 0.0f, 0.0f);
    }
    else if (face < 4)
    {
        vert.colour = glm::vec3(0.0f, 1.0f, 0.0f);
    }
    else if (face < 6)
    {
        vert.colour = glm::vec3(0.0f, 0.0f, 1.0f);
    }


    //vert.colour = glm::vec3((rand() % 100) / 100.0f, (rand() % 100) / 100.0f, (rand() % 100) / 100.0f);

    points.push_back(vert);
    vertex_map.emplace(key, new_index);
    return new_index;
}



void Sphere::connectPoints()
{
    for (int face = 0; face < 6; face++)
    {
        for (int i = 0; i < subdivisions; i++)
        {
            for (int j = 0; j < subdivisions; j++)
            {
                int a = faces[face][i][j];
                int b = faces[face][i + 1][j];
                int c = faces[face][i][j + 1];
                int d = faces[face][i + 1][j + 1];
                

                order.push_back(a);
                order.push_back(b);
                order.push_back(c);

                order.push_back(b);
                order.push_back(d);
                order.push_back(c);
            }
        }
    }
}

void Sphere::generateTerrain()
{
    float scale;

    for (Vertex& v : points)
    {
        float n = stb_perlin_fbm_noise3(v.position.x * scale,
            v.position.y * scale,
            v.position.z * scale,
            2.2f, 0.55f, 8);  // no tiling

        float height = pow(abs(n), 3) * glm::sign(n);
        v.position += glm::normalize(v.position) * (height + radius);
       
        

    }

}
