#pragma once
#include "Shape2D.h"
#include <QVector3D>
#include <QtMath>

class Circle : public Shape2D
{
public:
    QVector3D center = QVector3D(0, 0, 0);
    float radius = 1.0f;
    int segments = 60;

    Circle(float r = 1.0f, QVector3D c = QVector3D(0, 0, 0))
        : center(c), radius(r) {
    }

    void build() override
    {
        mesh.clear();

        int centerIndex = mesh.addVertex(Vertex(center.x(), center.y(), 0));

        QVector<int> outerIndices;

        for (int i = 0; i < segments; i++)
        {
            float theta = (2.0f * M_PI * i) / segments;
            float x = center.x() + radius * qCos(theta);
            float y = center.y() + radius * qSin(theta);

            outerIndices.push_back(mesh.addVertex(Vertex(x, y, 0)));
        }

        for (int i = 0; i < segments; i++)
        {
            int next = (i + 1) % segments;
            mesh.addTriangle(centerIndex, outerIndices[i], outerIndices[next]);
        }
    }
};