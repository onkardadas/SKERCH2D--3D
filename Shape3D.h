#pragma once
#include "MeshClass.h"

class Shape3D
{
public:
    Mesh mesh;
    virtual ~Shape3D() {}
    virtual void build() = 0;
};