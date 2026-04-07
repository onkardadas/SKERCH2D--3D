#pragma once
#include "Shape3D.h"
#include <QtMath>
#include <QVector3D>

class Sphere : public Shape3D
{
public:
    float radius = 1.0f;
    int stacks = 20;
    int slices = 30;
    QVector3D center = QVector3D(0, 0, 0);

    void build() override
    {
        mesh.clear();

        for (int i = 0; i < stacks; i++)
        {
            float phi1 = M_PI * i / stacks;
            float phi2 = M_PI * (i + 1) / stacks;

            for (int j = 0; j < slices; j++)
            {
                float theta1 = 2.0f * M_PI * j / slices;
                float theta2 = 2.0f * M_PI * (j + 1) / slices;

                Vertex p1(
                    center.x() + radius * qSin(phi1) * qCos(theta1),
                    center.y() + radius * qCos(phi1),
                    center.z() + radius * qSin(phi1) * qSin(theta1)
                );

                Vertex p2(
                    center.x() + radius * qSin(phi2) * qCos(theta1),
                    center.y() + radius * qCos(phi2),
                    center.z() + radius * qSin(phi2) * qSin(theta1)
                );

                Vertex p3(
                    center.x() + radius * qSin(phi2) * qCos(theta2),
                    center.y() + radius * qCos(phi2),
                    center.z() + radius * qSin(phi2) * qSin(theta2)
                );

                Vertex p4(
                    center.x() + radius * qSin(phi1) * qCos(theta2),
                    center.y() + radius * qCos(phi1),
                    center.z() + radius * qSin(phi1) * qSin(theta2)
                );

                int i1 = mesh.addVertex(p1);
                int i2 = mesh.addVertex(p2);
                int i3 = mesh.addVertex(p3);
                int i4 = mesh.addVertex(p4);

                mesh.addTriangle(i1, i2, i3);
                mesh.addTriangle(i1, i3, i4);
            }
        }
    }
};