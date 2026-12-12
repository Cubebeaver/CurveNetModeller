#include "surface_curvature_view.h"

using namespace gl_engine;

SurfaceCurvatureView::SurfaceCurvatureView() {
    std::vector<float> emptyVerts;
    std::vector<GLuint> emptyIdxs;
    mesh = std::make_unique<Mesh>(emptyVerts, emptyIdxs);
    mesh->AddAttribPointer(3, GL_FLOAT, false)
         .AddAttribPointer(4, GL_FLOAT, false)
         .FinishVertexAttribs();

    material = std::make_unique<Material>(SharedShaders::Get("solid_vertex_color"));
}

void SurfaceCurvatureView::Update(const ISurface& surfaceModel, int resolution) {
    const std::vector<glm::vec3>& points = GenRenderPoints(surfaceModel, resolution);
    const std::vector<glm::vec3>& normals = GenRenderNormals(surfaceModel, resolution);
    const std::vector<float>& curvatures = GenRenderCurvatures(surfaceModel, resolution);

    if (points.size() != normals.size() || normals.size() != curvatures.size())
        std::cout << "[-] Na itt valami nagyon félrement ¯\\_(ツ)_/¯" << std::endl;

    std::vector<float> verts;
    verts.reserve(points.size() * 3 * 2);

    for (int i = 0; i < points.size(); i++) {
        verts.push_back(points[i].x);
        verts.push_back(points[i].y);
        verts.push_back(points[i].z);

        if (curvatures[i] > 0) { // Zöld ha pozitív
            verts.push_back(0.0f); verts.push_back(1.0f); verts.push_back(0.5f); verts.push_back(1.0f);
        }
        else if (curvatures[i] < 0) { // Narancs ha negatív
            verts.push_back(1.0f); verts.push_back(0.5f); verts.push_back(0.0f); verts.push_back(1.0f);
        }
        else { // Fekete / áltátszó ha 0 a görbület
            verts.push_back(0.0f); verts.push_back(0.0f); verts.push_back(0.0f); verts.push_back(0.0f);
        }

        verts.push_back(points[i].x + normals[i].x * std::abs(curvatures[i]));
        verts.push_back(points[i].y + normals[i].y * std::abs(curvatures[i]));
        verts.push_back(points[i].z + normals[i].z * std::abs(curvatures[i]));

        if (curvatures[i] > 0) { // Zöld ha pozitív
            verts.push_back(0.0f); verts.push_back(1.0f); verts.push_back(0.5f); verts.push_back(1.0f);
        }
        else if (curvatures[i] < 0) { // Narancs ha negatív
            verts.push_back(1.0f); verts.push_back(0.5f); verts.push_back(0.0f); verts.push_back(1.0f);
        }
        else { // Fekete / áltátszó ha 0 a görbület
            verts.push_back(0.0f); verts.push_back(0.0f); verts.push_back(0.0f); verts.push_back(0.0f);
        }
    }

    std::vector<GLuint> idxs;
    idxs.reserve(points.size() * 2);

    for (int i = 0; i < points.size(); i++) {
        idxs.push_back(2 * i);
        idxs.push_back(2 * i + 1);
    }

    mesh->Replace(verts, idxs);
}

void SurfaceCurvatureView::Draw() {
    material->Bind();
    material->SetMat4("Model", glm::mat4(1.0f));
    material->SetMat4("View", Camera::activeCamera->matView);
    material->SetMat4("Projection", Camera::activeCamera->matProjection);
    mesh->Draw(GL_LINES);
}

std::vector<glm::vec3> SurfaceCurvatureView::GenRenderPoints(const ISurface& surface, int resolution) {
    std::vector<glm::vec3> surfacePoints;
    surfacePoints.reserve(resolution * resolution);

    for (int v = 0; v < resolution; v++) {
        float tv = (static_cast<float>(v) + 0.5f) / resolution;
        for (int u = 0; u < resolution; u++) {
            float tu = (static_cast<float>(u) + 0.5f) / resolution;
            surfacePoints.push_back(surface.Evaluate(tu, tv));
        }
    }

    return surfacePoints;
}

std::vector<glm::vec3> SurfaceCurvatureView::GenRenderNormals(const ISurface& surface, int resolution) {
    std::vector<glm::vec3> surfaceNormals;
    surfaceNormals.reserve(resolution * resolution);

    for (int v = 0; v < resolution; v++) {
        float tv = (static_cast<float>(v) + 0.5f) / resolution;
        for (int u = 0; u < resolution; u++) {
            float tu = (static_cast<float>(u) + 0.5f) / resolution;
            surfaceNormals.push_back(surface.EvaluateNormal(tu, tv));
        }
    }

    return surfaceNormals;
}

std::vector<float> SurfaceCurvatureView::GenRenderCurvatures(const ISurface& surface, int resolution) {
    std::vector<float> surfaceCurvatures;
    surfaceCurvatures.reserve(resolution * resolution);

    for (int v = 0; v < resolution; v++) {
        float tv = (static_cast<float>(v) + 0.5f) / resolution;
        for (int u = 0; u < resolution; u++) {
            float tu = (static_cast<float>(u) + 0.5f) / resolution;
            surfaceCurvatures.push_back(surface.EvaluateGaussianCurvature(tu, tv));
        }
    }

    return surfaceCurvatures;
}
