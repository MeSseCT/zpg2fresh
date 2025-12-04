#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>

#include "Model.h"
#include <vector>
#include <stdexcept>
#include <string>

Model::~Model() {
    if (VBO) glDeleteBuffers(1, &VBO);
    if (VAO) glDeleteVertexArrays(1, &VAO);
}

Model::Model(Model&& o) noexcept {
    VAO = o.VAO; VBO = o.VBO; vertexCount = o.vertexCount; type = o.type;
    o.VAO = 0; o.VBO = 0; o.vertexCount = 0;
}
Model& Model::operator=(Model&& o) noexcept {
    if (this != &o) {
        if (VBO) glDeleteBuffers(1, &VBO);
        if (VAO) glDeleteVertexArrays(1, &VAO);
        VAO = o.VAO; VBO = o.VBO; vertexCount = o.vertexCount; type = o.type;
        o.VAO = 0; o.VBO = 0; o.vertexCount = 0;
    }
    return *this;
}

Model Model::createPosColor6(const float* data, size_t bytes) {
    Model m; m.type = ModelType::PosColor6;
    m.vertexCount = static_cast<GLsizei>(bytes / (6 * sizeof(float)));
    glGenVertexArrays(1, &m.VAO);
    glBindVertexArray(m.VAO);

    glGenBuffers(1, &m.VBO);
    glBindBuffer(GL_ARRAY_BUFFER, m.VBO);
    glBufferData(GL_ARRAY_BUFFER, bytes, data, GL_STATIC_DRAW);

    // loc0: position, loc1: color
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));

    glBindVertexArray(0);
    return m;
}

Model Model::createPosNorm6(const float* data, size_t bytes) {
    Model m; m.type = ModelType::PosNorm6;
    m.vertexCount = static_cast<GLsizei>(bytes / (6 * sizeof(float)));
    glGenVertexArrays(1, &m.VAO);
    glBindVertexArray(m.VAO);

    glGenBuffers(1, &m.VBO);
    glBindBuffer(GL_ARRAY_BUFFER, m.VBO);
    glBufferData(GL_ARRAY_BUFFER, bytes, data, GL_STATIC_DRAW);

    // loc0: position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)0);

    // loc1: color disabled
    glDisableVertexAttribArray(1);

    // loc2: normal (offset 3 float)
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));

    glBindVertexArray(0);
    return m;
}


Model Model::createPosNormTex8(const float* data, size_t bytes) {
    Model m; 
    m.type = ModelType::PosNormTex8;
    m.vertexCount = static_cast<GLsizei>(bytes / (8 * sizeof(float)));

    glGenVertexArrays(1, &m.VAO);
    glBindVertexArray(m.VAO);

    glGenBuffers(1, &m.VBO);
    glBindBuffer(GL_ARRAY_BUFFER, m.VBO);
    glBufferData(GL_ARRAY_BUFFER, bytes, data, GL_STATIC_DRAW);

    const GLsizei stride = 8 * sizeof(float);

    // layout(location=0): position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);

    // layout(location=1): color — not used
    glDisableVertexAttribArray(1);

    // layout(location=2): normal (offset 3 float)
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));

    // layout(location=3): uv (offset 6 float)
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));

    glBindVertexArray(0);
    return m;
}




// obj 
Model Model::fromOBJ(const char* name, const char* assetsSubdir, bool triangulate)
{
    const std::string baseDir   = assetsSubdir ? assetsSubdir : "assets/";
    const std::string inputfile = baseDir + (name ? name : "");

    tinyobj::ObjReaderConfig cfg;
    cfg.mtl_search_path = baseDir;   // .mtl
    cfg.triangulate     = triangulate;

    tinyobj::ObjReader reader;
    if (!reader.ParseFromFile(inputfile, cfg)) {
        std::string msg;
        if (!reader.Error().empty())   msg += "Err: "  + reader.Error()  + "\n";
        if (!reader.Warning().empty()) msg += "Warn: " + reader.Warning() + "\n";
        throw std::runtime_error("Failed to load OBJ: " + inputfile + "\n" + msg);
    }

    const auto& attrib = reader.GetAttrib();
    const auto& shapes = reader.GetShapes();

    // layout per-vertex: pos(3) + norm(3) + uv(2) = 8 floats
    std::vector<float> verts;
    verts.reserve( shapes.size() * 3 * 8 * 128 );

    for (const auto& sh : shapes) {
        for (const auto& idx : sh.mesh.indices) {
            // position
            if (idx.vertex_index >= 0) {
                const int vi = 3 * idx.vertex_index;
                verts.push_back( (vi+0 < (int)attrib.vertices.size()) ? attrib.vertices[vi+0] : 0.f );
                verts.push_back( (vi+1 < (int)attrib.vertices.size()) ? attrib.vertices[vi+1] : 0.f );
                verts.push_back( (vi+2 < (int)attrib.vertices.size()) ? attrib.vertices[vi+2] : 0.f );
            } else {
                verts.insert(verts.end(), {0.f,0.f,0.f});
            }

            // normal
            if (idx.normal_index >= 0) {
                const int ni = 3 * idx.normal_index;
                verts.push_back( (ni+0 < (int)attrib.normals.size()) ? attrib.normals[ni+0] : 0.f );
                verts.push_back( (ni+1 < (int)attrib.normals.size()) ? attrib.normals[ni+1] : 0.f );
                verts.push_back( (ni+2 < (int)attrib.normals.size()) ? attrib.normals[ni+2] : 0.f );
            } else {
                verts.insert(verts.end(), {0.f,0.f,0.f});
            }

            // texcoord
            if (idx.texcoord_index >= 0) {
                const int ti = 2 * idx.texcoord_index;
                verts.push_back( (ti+0 < (int)attrib.texcoords.size()) ? attrib.texcoords[ti+0] : 0.f );
                verts.push_back( (ti+1 < (int)attrib.texcoords.size()) ? attrib.texcoords[ti+1] : 0.f );
            } else {
                verts.insert(verts.end(), {0.f,0.f});
            }
        }
    }

    Model m;
    m.type = ModelType::PosNormTex8;
    m.vertexCount = static_cast<GLsizei>(verts.size() / 8);

    glGenVertexArrays(1, &m.VAO);
    glBindVertexArray(m.VAO);

    glGenBuffers(1, &m.VBO);
    glBindBuffer(GL_ARRAY_BUFFER, m.VBO);
    glBufferData(GL_ARRAY_BUFFER, verts.size()*sizeof(float), verts.data(), GL_STATIC_DRAW);

    const GLsizei stride = 8 * sizeof(float);

    // layout(location=0): position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);

    // layout(location=2): normal (location 2)
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3*sizeof(float)));

    // layout(location=3): texcoord
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6*sizeof(float)));

    glBindVertexArray(0);
    return m;
}

void Model::bind() const   { glBindVertexArray(VAO); }
void Model::unbind() const { glBindVertexArray(0); }
