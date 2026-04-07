#include "STLExporter.h"
#include <QFile>
#include <QTextStream>
#include <QVector3D>

static QVector3D computeNormal(const Vertex& a, const Vertex& b, const Vertex& c)
{
    QVector3D v1(b.x - a.x, b.y - a.y, b.z - a.z);
    QVector3D v2(c.x - a.x, c.y - a.y, c.z - a.z);

    QVector3D normal = QVector3D::crossProduct(v1, v2).normalized();
    return normal;
}

bool STLExporter::saveASCII(const Mesh& mesh, const QString& fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&file);
    out << "solid shape\n";

    for (const Triangle& t : mesh.triangles)
    {
        Vertex a = mesh.vertices[t.v1];
        Vertex b = mesh.vertices[t.v2];
        Vertex c = mesh.vertices[t.v3];

        QVector3D n = computeNormal(a, b, c);

        out << "  facet normal " << n.x() << " " << n.y() << " " << n.z() << "\n";
        out << "    outer loop\n";
        out << "      vertex " << a.x << " " << a.y << " " << a.z << "\n";
        out << "      vertex " << b.x << " " << b.y << " " << b.z << "\n";
        out << "      vertex " << c.x << " " << c.y << " " << c.z << "\n";
        out << "    endloop\n";
        out << "  endfacet\n";
    }

    out << "endsolid shape\n";
    file.close();
    return true;
}