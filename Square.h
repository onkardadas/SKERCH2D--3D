#pragma once
#include "Shape2D.h"
#include <QVector3D>

class Square : public Shape2D
{
public:
    QVector3D center = QVector3D(0, 0, 0);
    float side = 1.0f;

    Square(float s = 1.0f, QVector3D c = QVector3D(0, 0, 0))
        : center(c), side(s) {
    }

    void build() override
    {
        mesh.clear();

        float h = side / 2.0f;

        int A = mesh.addVertex(Vertex(center.x() - h, center.y() + h, 0));
        int B = mesh.addVertex(Vertex(center.x() - h, center.y() - h, 0));
        int C = mesh.addVertex(Vertex(center.x() + h, center.y() - h, 0));
        int D = mesh.addVertex(Vertex(center.x() + h, center.y() + h, 0));

        mesh.addTriangle(A, B, C);
        mesh.addTriangle(A, C, D);
    }
};