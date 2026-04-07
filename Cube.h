#pragma once
#include "Shape3D.h"
#include <QVector3D>

class Cube : public Shape3D
{
public:
    float side = 1.0f;
    QVector3D center = QVector3D(0, 0, 0);

    Cube(float s = 1.0f, QVector3D c = QVector3D(0, 0, 0))
        : side(s), center(c) {
    }

    void build() override
    {
        mesh.clear();

        float h = side / 2.0f;

        int A = mesh.addVertex(Vertex(center.x() - h, center.y() + h, center.z() + h));
        int B = mesh.addVertex(Vertex(center.x() - h, center.y() - h, center.z() + h));
        int C = mesh.addVertex(Vertex(center.x() + h, center.y() - h, center.z() + h));
        int D = mesh.addVertex(Vertex(center.x() + h, center.y() + h, center.z() + h));

        int A2 = mesh.addVertex(Vertex(center.x() - h, center.y() + h, center.z() - h));
        int B2 = mesh.addVertex(Vertex(center.x() - h, center.y() - h, center.z() - h));
        int C2 = mesh.addVertex(Vertex(center.x() + h, center.y() - h, center.z() - h));
        int D2 = mesh.addVertex(Vertex(center.x() + h, center.y() + h, center.z() - h));

        mesh.addTriangle(A, B, C);  mesh.addTriangle(A, C, D);     // Front
        mesh.addTriangle(A2, C2, B2); mesh.addTriangle(A2, D2, C2); // Back
        mesh.addTriangle(A, B, B2);  mesh.addTriangle(A, B2, A2);   // Left
        mesh.addTriangle(D, C, C2);  mesh.addTriangle(D, C2, D2);   // Right
        mesh.addTriangle(A, D, D2);  mesh.addTriangle(A, D2, A2);   // Top
        mesh.addTriangle(B, C, C2);  mesh.addTriangle(B, C2, B2);   // Bottom
    }
};