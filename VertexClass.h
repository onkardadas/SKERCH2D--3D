#pragma once

struct Vertex
{
    float x, y, z;

    Vertex(float px = 0.0f, float py = 0.0f, float pz = 0.0f)
        : x(px), y(py), z(pz) {
    }
};