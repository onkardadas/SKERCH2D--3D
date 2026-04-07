#pragma once
#include "MeshClass.h"

class Shape2D
{
public:
    Mesh mesh;
    virtual ~Shape2D() {}
    virtual void build() = 0;
};