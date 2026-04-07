#pragma once
#include "Shape3D.h"
#include <QVector3D>

class Cuboid : public Shape3D
{
public:
    float width = 2.0f;
    float height = 1.0f;
    float depth = 1.2f;
    QVector3D center = QVector3D(0, 0, 0);

    void build() override
    {
        mesh.clear();

        float hw = width / 2.0f;
        float hh = height / 2.0f;
        float hd = depth / 2.0f;

        int A = mesh.addVertex(Vertex(center.x() - hw, center.y() + hh, center.z() + hd));
        int B = mesh.addVertex(Vertex(center.x() - hw, center.y() - hh, center.z() + hd));
        int C = mesh.addVertex(Vertex(center.x() + hw, center.y() - hh, center.z() + hd));
        int D = mesh.addVertex(Vertex(center.x() + hw, center.y() + hh, center.z() + hd));

        int A2 = mesh.addVertex(Vertex(center.x() - hw, center.y() + hh, center.z() - hd));
        int B2 = mesh.addVertex(Vertex(center.x() - hw, center.y() - hh, center.z() - hd));
        int C2 = mesh.addVertex(Vertex(center.x() + hw, center.y() - hh, center.z() - hd));
        int D2 = mesh.addVertex(Vertex(center.x() + hw, center.y() + hh, center.z() - hd));

        mesh.addTriangle(A, B, C);  mesh.addTriangle(A, C, D);
        mesh.addTriangle(A2, C2, B2); mesh.addTriangle(A2, D2, C2);
        mesh.addTriangle(A, B, B2);  mesh.addTriangle(A, B2, A2);
        mesh.addTriangle(D, C, C2);  mesh.addTriangle(D, C2, D2);
        mesh.addTriangle(A, D, D2);  mesh.addTriangle(A, D2, A2);
        mesh.addTriangle(B, C, C2);  mesh.addTriangle(B, C2, B2);
    }
};