#pragma once
#include <QString>
#include "MeshClass.h"

class STLExporter
{
public:
    static bool saveASCII(const Mesh& mesh, const QString& fileName);
};