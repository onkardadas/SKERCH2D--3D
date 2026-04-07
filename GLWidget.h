#pragma once

#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <QMatrix4x4>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QVector3D>
#include <QVector>
#include <QString>
#include <QWidget>

#include "Square.h"
#include "RectangleShape.h"
#include "Circle.h"
#include "Cube.h"
#include "Cuboid.h"
#include "Sphere.h"
#include "MeshClass.h"

class GLWidget : public QOpenGLWidget, protected QOpenGLFunctions
{
    Q_OBJECT

public:
    explicit GLWidget(QWidget* parent = nullptr);
    ~GLWidget();

    void setShapeType(int type);
    void clearScene();
    void setMode3D(bool enabled);
    bool hasShape() const;
    void downloadSTL(QWidget* parent = nullptr);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    enum ShapeType { NONE = 0, SQUARE = 1, RECTANGLE = 2, CIRCLE = 3 };
    ShapeType currentShape;

    // 2D shapes
    Square square2D;
    RectangleShape rectangle2D;
    Circle circle2D;

    // 3D shapes
    Cube cube3D;
    Cuboid cuboid3D;
    Sphere sphere3D;

    struct VertexData
    {
        QVector3D position;
        QVector3D color;
    };

    QVector<VertexData> coloredVertices2D;
    QVector<VertexData> coloredVertices3D;
    QVector<VertexData> coloredControlPoints;

    QVector<QVector3D> controlPoints;

    QOpenGLShaderProgram program;
    QOpenGLBuffer vbo;
    QOpenGLVertexArrayObject vao;
    QMatrix4x4 matrix;

    bool show3D;
    float rotX, rotY, rotZ;

    bool dragging;
    bool creatingShape;
    int selectedControlPoint;
    QPoint lastMousePos;
    bool rotating3D;

    QVector3D startPoint;
    QVector3D endPoint;

private:
    static QVector3D clampPoint(const QVector3D& p);

    QVector3D getCurrentCenter();

    void uploadVertices(const QVector<VertexData>& data);
    void drawVertices(const QVector<VertexData>& data, GLenum mode);

    void buildShapeFromDrag();
    void buildControlPoints();
    void updateCurrentShape();

    QVector3D screenToWorld2D(const QPoint& pos);
    int getNearestControlPoint(const QVector3D& worldPos);
    void stretchByMouse(const QVector3D& worldPos);

    QVector<VertexData> makeColoredOutlineFromMesh(const Mesh& mesh);
    QVector<VertexData> makeColoredRainbowFromMesh(const Mesh& mesh);
    QVector<VertexData> makeColoredPoints(const QVector<QVector3D>& points, QVector3D color);

    void refreshVisuals(bool doUpdate = false);

    void setSquareFromBounds(float left, float right, float bottom, float top);
    void setRectangleFromBounds(float left, float right, float bottom, float top);
    void setSquareFromFixedCorner(const QVector3D& fixedCorner, const QVector3D& draggedCorner);
};