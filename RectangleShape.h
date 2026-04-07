#pragma once
#include "Shape2D.h"
#include <QVector3D>

class RectangleShape : public Shape2D
{
public:
    QVector3D center = QVector3D(0, 0, 0);
    float width = 2.0f;
    float height = 1.0f;

    RectangleShape(float w = 2.0f, float h = 1.0f, QVector3D c = QVector3D(0, 0, 0))
        : center(c), width(w), height(h) {
    }

    void build() override
    {
        mesh.clear();

        float hw = width / 2.0f;
        float hh = height / 2.0f;

        int A = mesh.addVertex(Vertex(center.x() - hw, center.y() + hh, 0));
        int B = mesh.addVertex(Vertex(center.x() - hw, center.y() - hh, 0));
        int C = mesh.addVertex(Vertex(center.x() + hw, center.y() - hh, 0));
        int D = mesh.addVertex(Vertex(center.x() + hw, center.y() + hh, 0));

        mesh.addTriangle(A, B, C);
        mesh.addTriangle(A, C, D);
    }
};