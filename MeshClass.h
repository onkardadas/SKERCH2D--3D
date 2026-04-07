#pragma once
#include <QVector>
#include <cmath>
#include "VertexClass.h"
#include "TriangleClass.h"

class Mesh
{
public:
    QVector<Vertex> vertices;
    QVector<Triangle> triangles;

    void clear()
    {
        vertices.clear();
        triangles.clear();
    }

    bool isSameVertex(const Vertex& a, const Vertex& b, float eps = 0.0001f) const
    {
        return (std::fabs(a.x - b.x) < eps &&
            std::fabs(a.y - b.y) < eps &&
            std::fabs(a.z - b.z) < eps);
    }

    int addVertex(const Vertex& v)
    {
        for (int i = 0; i < vertices.size(); i++)
        {
            if (isSameVertex(vertices[i], v))
                return i;
        }

        vertices.push_back(v);
        return vertices.size() - 1;
    }

    void addTriangle(int a, int b, int c)
    {
        triangles.push_back(Triangle(a, b, c));
    }
};