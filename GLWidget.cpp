#include "GLWidget.h"
#include "STLExporter.h"

#include <QtMath>
#include <algorithm>
#include <QFileDialog>
#include <QMessageBox>

QVector3D GLWidget::clampPoint(const QVector3D& p)
{
    float margin = 4.7f;
    float x = qBound(-margin, p.x(), margin);
    float y = qBound(-margin, p.y(), margin);
    return QVector3D(x, y, 0.0f);
}

GLWidget::GLWidget(QWidget* parent)
    : QOpenGLWidget(parent),
    vbo(QOpenGLBuffer::VertexBuffer)
{
    currentShape = NONE;
    show3D = false;

    dragging = false;
    creatingShape = false;
    rotating3D = false;
    selectedControlPoint = -1;

    rotX = 20.0f;
    rotY = -25.0f;
    rotZ = 0.0f;

    setFocusPolicy(Qt::StrongFocus);
}

GLWidget::~GLWidget()
{
    makeCurrent();
    vbo.destroy();
    vao.destroy();
    doneCurrent();
}

void GLWidget::setShapeType(int type)
{
    clearScene();
    currentShape = static_cast<ShapeType>(type);
    show3D = false;
    update();
}

void GLWidget::clearScene()
{
    controlPoints.clear();
    coloredVertices2D.clear();
    coloredVertices3D.clear();
    coloredControlPoints.clear();

    square2D.mesh.clear();
    rectangle2D.mesh.clear();
    circle2D.mesh.clear();

    cube3D.mesh.clear();
    cuboid3D.mesh.clear();
    sphere3D.mesh.clear();

    dragging = false;
    creatingShape = false;
    rotating3D = false;
    selectedControlPoint = -1;

    update();
}

void GLWidget::setMode3D(bool enabled)
{
    show3D = enabled;

    if (currentShape != NONE && hasShape())
        updateCurrentShape();

    update();
}

bool GLWidget::hasShape() const
{
    if (currentShape == SQUARE) return !square2D.mesh.vertices.isEmpty();
    if (currentShape == RECTANGLE) return !rectangle2D.mesh.vertices.isEmpty();
    if (currentShape == CIRCLE) return !circle2D.mesh.vertices.isEmpty();
    return false;
}

void GLWidget::initializeGL()
{
    initializeOpenGLFunctions();

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_PROGRAM_POINT_SIZE);

    const char* vertexShaderSource =
        "#version 330 core\n"
        "layout(location = 0) in vec3 position;\n"
        "layout(location = 1) in vec3 color;\n"
        "out vec3 fragColor;\n"
        "uniform mat4 matrix;\n"
        "void main() {\n"
        "   gl_Position = matrix * vec4(position, 1.0);\n"
        "   fragColor = color;\n"
        "   gl_PointSize = 12.0;\n"
        "}\n";

    const char* fragmentShaderSource =
        "#version 330 core\n"
        "in vec3 fragColor;\n"
        "out vec4 FragColor;\n"
        "void main() {\n"
        "   FragColor = vec4(fragColor, 1.0);\n"
        "}\n";

    program.addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShaderSource);
    program.addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShaderSource);
    program.link();

    vao.create();
    vbo.create();
}

void GLWidget::resizeGL(int w, int h)
{
    glViewport(0, 0, w, h);
}

QVector<GLWidget::VertexData> GLWidget::makeColoredOutlineFromMesh(const Mesh& mesh)
{
    QVector<VertexData> result;

    for (const Vertex& v : mesh.vertices)
    {
        result.push_back({
            QVector3D(v.x, v.y, v.z),
            QVector3D(1.0f, 1.0f, 1.0f)
            });
    }

    return result;
}

QVector<GLWidget::VertexData> GLWidget::makeColoredRainbowFromMesh(const Mesh& mesh)
{
    QVector<VertexData> result;

    QVector<QVector3D> rainbow = {
        QVector3D(1.0f, 0.0f, 0.0f),
        QVector3D(1.0f, 0.5f, 0.0f),
        QVector3D(1.0f, 1.0f, 0.0f),
        QVector3D(0.0f, 1.0f, 0.0f),
        QVector3D(0.0f, 1.0f, 1.0f),
        QVector3D(0.0f, 0.0f, 1.0f),
        QVector3D(0.6f, 0.0f, 1.0f)
    };

    int colorIndex = 0;

    for (const Triangle& t : mesh.triangles)
    {
        QVector3D color = rainbow[colorIndex % rainbow.size()];
        colorIndex++;

        Vertex v1 = mesh.vertices[t.v1];
        Vertex v2 = mesh.vertices[t.v2];
        Vertex v3 = mesh.vertices[t.v3];

        result.push_back({ QVector3D(v1.x, v1.y, v1.z), color });
        result.push_back({ QVector3D(v2.x, v2.y, v2.z), color });
        result.push_back({ QVector3D(v3.x, v3.y, v3.z), color });
    }

    return result;
}

QVector<GLWidget::VertexData> GLWidget::makeColoredPoints(const QVector<QVector3D>& points, QVector3D color)
{
    QVector<VertexData> result;
    for (const auto& p : points)
        result.push_back({ p, color });
    return result;
}

QVector3D GLWidget::getCurrentCenter()
{
    if (currentShape == SQUARE) return square2D.center;
    if (currentShape == RECTANGLE) return rectangle2D.center;
    if (currentShape == CIRCLE) return circle2D.center;
    return QVector3D(0, 0, 0);
}

void GLWidget::uploadVertices(const QVector<VertexData>& data)
{
    if (data.isEmpty()) return;

    vao.bind();
    vbo.bind();

    vbo.allocate(data.constData(), static_cast<int>(data.size() * sizeof(VertexData)));

    program.enableAttributeArray(0);
    program.setAttributeBuffer(0, GL_FLOAT, offsetof(VertexData, position), 3, sizeof(VertexData));

    program.enableAttributeArray(1);
    program.setAttributeBuffer(1, GL_FLOAT, offsetof(VertexData, color), 3, sizeof(VertexData));

    vbo.release();
    vao.release();
}

void GLWidget::drawVertices(const QVector<VertexData>& data, GLenum mode)
{
    if (data.isEmpty()) return;

    uploadVertices(data);

    vao.bind();
    glDrawArrays(mode, 0, data.size());
    vao.release();
}

void GLWidget::refreshVisuals(bool doUpdate)
{
    if (currentShape == SQUARE)
    {
        coloredVertices2D = makeColoredOutlineFromMesh(square2D.mesh);
        coloredVertices3D = makeColoredRainbowFromMesh(cube3D.mesh);
    }
    else if (currentShape == RECTANGLE)
    {
        coloredVertices2D = makeColoredOutlineFromMesh(rectangle2D.mesh);
        coloredVertices3D = makeColoredRainbowFromMesh(cuboid3D.mesh);
    }
    else if (currentShape == CIRCLE)
    {
        coloredVertices2D = makeColoredOutlineFromMesh(circle2D.mesh);
        coloredVertices3D = makeColoredRainbowFromMesh(sphere3D.mesh);
    }

    buildControlPoints();

    if (doUpdate)
        update();
}

void GLWidget::setSquareFromBounds(float left, float right, float bottom, float top)
{
    float side = qMax(right - left, top - bottom);

    QVector3D center((left + right) / 2.0f, (top + bottom) / 2.0f, 0.0f);

    square2D.side = side;
    square2D.center = center;
    square2D.build();

    cube3D.side = side;
    cube3D.center = center;
    cube3D.build();
}

void GLWidget::setRectangleFromBounds(float left, float right, float bottom, float top)
{
    rectangle2D.width = right - left;
    rectangle2D.height = top - bottom;
    rectangle2D.center = QVector3D((left + right) / 2.0f, (top + bottom) / 2.0f, 0.0f);
    rectangle2D.build();

    cuboid3D.width = rectangle2D.width;
    cuboid3D.height = rectangle2D.height;
    cuboid3D.depth = (rectangle2D.width + rectangle2D.height) / 2.0f;
    cuboid3D.center = rectangle2D.center;
    cuboid3D.build();
}

void GLWidget::setSquareFromFixedCorner(const QVector3D& fixedCorner, const QVector3D& draggedCorner)
{
    float dx = draggedCorner.x() - fixedCorner.x();
    float dy = draggedCorner.y() - fixedCorner.y();

    float side = qMax(qAbs(dx), qAbs(dy));
    side = qMax(side, 0.05f);

    float signX = (dx >= 0.0f) ? 1.0f : -1.0f;
    float signY = (dy >= 0.0f) ? 1.0f : -1.0f;

    QVector3D correctedDragged(
        fixedCorner.x() + signX * side,
        fixedCorner.y() + signY * side,
        0.0f
    );

    float left = qMin(fixedCorner.x(), correctedDragged.x());
    float right = qMax(fixedCorner.x(), correctedDragged.x());
    float bottom = qMin(fixedCorner.y(), correctedDragged.y());
    float top = qMax(fixedCorner.y(), correctedDragged.y());

    setSquareFromBounds(left, right, bottom, top);
}

void GLWidget::paintGL()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (currentShape == NONE || !hasShape())
        return;

    program.bind();
    matrix.setToIdentity();

    float aspect = float(width()) / float(height());

    if (!show3D)
    {
        if (aspect >= 1.0f)
            matrix.ortho(-5.0f * aspect, 5.0f * aspect, -5.0f, 5.0f, -10.0f, 10.0f);
        else
            matrix.ortho(-5.0f, 5.0f, -5.0f / aspect, 5.0f / aspect, -10.0f, 10.0f);

        program.setUniformValue("matrix", matrix);

        if (currentShape == CIRCLE)
        {
            QVector<VertexData> boundary;
            for (int i = 1; i < coloredVertices2D.size(); i++)
                boundary.push_back(coloredVertices2D[i]);

            drawVertices(boundary, GL_LINE_LOOP);
        }
        else
        {
            drawVertices(coloredVertices2D, GL_LINE_LOOP);
        }

        drawVertices(coloredControlPoints, GL_POINTS);
    }
    else
    {
        if (aspect >= 1.0f)
            matrix.ortho(-5.0f * aspect, 5.0f * aspect, -5.0f, 5.0f, -20.0f, 20.0f);
        else
            matrix.ortho(-5.0f, 5.0f, -5.0f / aspect, 5.0f / aspect, -20.0f, 20.0f);

        QVector3D center = getCurrentCenter();

        matrix.translate(center);
        matrix.rotate(rotX, 1.0f, 0.0f, 0.0f);
        matrix.rotate(rotY, 0.0f, 1.0f, 0.0f);
        matrix.rotate(rotZ, 0.0f, 0.0f, 1.0f);
        matrix.translate(-center);

        program.setUniformValue("matrix", matrix);

        drawVertices(coloredVertices3D, GL_TRIANGLES);
    }

    program.release();
}

void GLWidget::buildShapeFromDrag()
{
    float x1 = startPoint.x();
    float y1 = startPoint.y();
    float x2 = endPoint.x();
    float y2 = endPoint.y();

    float left = qMin(x1, x2);
    float right = qMax(x1, x2);
    float bottom = qMin(y1, y2);
    float top = qMax(y1, y2);

    if (currentShape == SQUARE)
    {
        float width = qAbs(x2 - x1);
        float height = qAbs(y2 - y1);
        float side = qMax(width, height);

        float signX = (x2 >= x1) ? 1.0f : -1.0f;
        float signY = (y2 >= y1) ? 1.0f : -1.0f;

        float finalX = x1 + signX * side;
        float finalY = y1 + signY * side;

        left = qMin(x1, finalX);
        right = qMax(x1, finalX);
        bottom = qMin(y1, finalY);
        top = qMax(y1, finalY);

        setSquareFromBounds(left, right, bottom, top);
    }
    else if (currentShape == RECTANGLE)
    {
        setRectangleFromBounds(left, right, bottom, top);
    }
    else if (currentShape == CIRCLE)
    {
        float width = right - left;
        float height = top - bottom;
        float diameter = qMax(width, height);
        float radius = diameter / 2.0f;

        QVector3D center((left + right) / 2.0f, (top + bottom) / 2.0f, 0.0f);

        circle2D.radius = radius;
        circle2D.center = center;
        circle2D.build();

        sphere3D.radius = radius;
        sphere3D.center = center;
        sphere3D.build();
    }

    refreshVisuals(false);
}

void GLWidget::buildControlPoints()
{
    controlPoints.clear();

    if (currentShape == SQUARE)
    {
        float h = square2D.side / 2.0f;
        QVector3D c = square2D.center;

        controlPoints << QVector3D(c.x() - h, c.y() + h, 0.0f)
            << QVector3D(c.x() - h, c.y() - h, 0.0f)
            << QVector3D(c.x() + h, c.y() - h, 0.0f)
            << QVector3D(c.x() + h, c.y() + h, 0.0f);
    }
    else if (currentShape == RECTANGLE)
    {
        float hw = rectangle2D.width / 2.0f;
        float hh = rectangle2D.height / 2.0f;
        QVector3D c = rectangle2D.center;

        controlPoints << QVector3D(c.x() - hw, c.y() + hh, 0.0f)
            << QVector3D(c.x() - hw, c.y() - hh, 0.0f)
            << QVector3D(c.x() + hw, c.y() - hh, 0.0f)
            << QVector3D(c.x() + hw, c.y() + hh, 0.0f);
    }
    else if (currentShape == CIRCLE)
    {
        QVector3D c = circle2D.center;
        float r = circle2D.radius;

        controlPoints << QVector3D(c.x() - r, c.y(), 0.0f)
            << QVector3D(c.x() + r, c.y(), 0.0f)
            << QVector3D(c.x(), c.y() - r, 0.0f)
            << QVector3D(c.x(), c.y() + r, 0.0f);
    }

    coloredControlPoints = makeColoredPoints(controlPoints, QVector3D(1.0f, 1.0f, 0.0f));
}

void GLWidget::updateCurrentShape()
{
    if (currentShape == SQUARE)
    {
        cube3D.side = square2D.side;
        cube3D.center = square2D.center;
        cube3D.build();
    }
    else if (currentShape == RECTANGLE)
    {
        cuboid3D.width = rectangle2D.width;
        cuboid3D.height = rectangle2D.height;
        cuboid3D.depth = (rectangle2D.width + rectangle2D.height) / 2.0f;
        cuboid3D.center = rectangle2D.center;
        cuboid3D.build();
    }
    else if (currentShape == CIRCLE)
    {
        sphere3D.radius = circle2D.radius;
        sphere3D.center = circle2D.center;
        sphere3D.build();
    }

    refreshVisuals(true);
}

QVector3D GLWidget::screenToWorld2D(const QPoint& pos)
{
    float aspect = float(width()) / float(height());

    float x, y;

    if (aspect >= 1.0f)
    {
        x = (float(pos.x()) / float(width())) * (10.0f * aspect) - (5.0f * aspect);
        y = 5.0f - (float(pos.y()) / float(height())) * 10.0f;
    }
    else
    {
        x = (float(pos.x()) / float(width())) * 10.0f - 5.0f;
        y = (5.0f / aspect) - (float(pos.y()) / float(height())) * (10.0f / aspect);
    }

    return clampPoint(QVector3D(x, y, 0.0f));
}

int GLWidget::getNearestControlPoint(const QVector3D& worldPos)
{
    float minDist = 9999.0f;
    int index = -1;

    for (int i = 0; i < controlPoints.size(); i++)
    {
        float d = (controlPoints[i] - worldPos).length();
        if (d < 0.4f && d < minDist)
        {
            minDist = d;
            index = i;
        }
    }

    return index;
}

void GLWidget::stretchByMouse(const QVector3D& worldPos)
{
    if (selectedControlPoint == -1)
        return;

    QVector3D dragged = clampPoint(worldPos);

    if (currentShape == CIRCLE && controlPoints.size() == 4)
    {
        float r = (dragged - circle2D.center).length();
        circle2D.radius = qMax(r, 0.05f);
        circle2D.build();

        sphere3D.radius = circle2D.radius;
        sphere3D.center = circle2D.center;
        sphere3D.build();

        refreshVisuals(true);
        return;
    }

    if (controlPoints.size() < 4)
        return;

    QVector3D fixedCorner;

    switch (selectedControlPoint)
    {
    case 0: fixedCorner = controlPoints[2]; break;
    case 1: fixedCorner = controlPoints[3]; break;
    case 2: fixedCorner = controlPoints[0]; break;
    case 3: fixedCorner = controlPoints[1]; break;
    default: return;
    }

    float left = qMin(fixedCorner.x(), dragged.x());
    float right = qMax(fixedCorner.x(), dragged.x());
    float bottom = qMin(fixedCorner.y(), dragged.y());
    float top = qMax(fixedCorner.y(), dragged.y());

    if (currentShape == RECTANGLE)
    {
        setRectangleFromBounds(left, right, bottom, top);
    }
    else if (currentShape == SQUARE)
    {
        setSquareFromFixedCorner(fixedCorner, dragged);
    }

    refreshVisuals(true);
}

void GLWidget::mousePressEvent(QMouseEvent* event)
{
    if (show3D)
    {
        if (event->button() == Qt::LeftButton)
        {
            rotating3D = true;
            lastMousePos = event->pos();
        }
        return;
    }

    if (currentShape == NONE)
        return;

    QVector3D worldPos = screenToWorld2D(event->pos());
    selectedControlPoint = getNearestControlPoint(worldPos);

    if (selectedControlPoint != -1 && hasShape())
    {
        dragging = true;
        return;
    }

    creatingShape = true;
    startPoint = worldPos;
    endPoint = worldPos;

    controlPoints.clear();
    coloredVertices2D.clear();
    coloredVertices3D.clear();
    coloredControlPoints.clear();

    square2D.mesh.clear();
    rectangle2D.mesh.clear();
    circle2D.mesh.clear();

    cube3D.mesh.clear();
    cuboid3D.mesh.clear();
    sphere3D.mesh.clear();
}

void GLWidget::mouseMoveEvent(QMouseEvent* event)
{
    if (show3D && rotating3D)
    {
        QPoint delta = event->pos() - lastMousePos;
        rotY += delta.x() * 0.5f;
        rotX += delta.y() * 0.5f;
        lastMousePos = event->pos();
        update();
        return;
    }

    if (currentShape == NONE)
        return;

    QVector3D worldPos = screenToWorld2D(event->pos());

    if (dragging)
    {
        stretchByMouse(worldPos);
        return;
    }

    if (creatingShape)
    {
        endPoint = worldPos;
        buildShapeFromDrag();
        update();
    }
}

void GLWidget::mouseReleaseEvent(QMouseEvent* event)
{
    Q_UNUSED(event);

    if (show3D)
    {
        rotating3D = false;
        return;
    }

    if (creatingShape)
    {
        creatingShape = false;
        updateCurrentShape();
        return;
    }

    if (dragging && selectedControlPoint != -1)
    {
        updateCurrentShape();
    }

    dragging = false;
    selectedControlPoint = -1;
    update();
}

void GLWidget::keyPressEvent(QKeyEvent* event)
{
    if (!show3D)
    {
        QOpenGLWidget::keyPressEvent(event);
        return;
    }

    switch (event->key())
    {
    case Qt::Key_A: rotY -= 5.0f; break;
    case Qt::Key_D: rotY += 5.0f; break;
    case Qt::Key_W: rotX -= 5.0f; break;
    case Qt::Key_S: rotX += 5.0f; break;
    case Qt::Key_Q: rotZ -= 5.0f; break;
    case Qt::Key_E: rotZ += 5.0f; break;
    case Qt::Key_R:
        rotX = 20.0f;
        rotY = -25.0f;
        rotZ = 0.0f;
        break;
    default:
        QOpenGLWidget::keyPressEvent(event);
        return;
    }

    update();
}

void GLWidget::downloadSTL(QWidget* parent)
{
    Mesh exportMesh;

    if (currentShape == SQUARE)
    {
        cube3D.build();
        exportMesh = cube3D.mesh;
    }
    else if (currentShape == RECTANGLE)
    {
        cuboid3D.build();
        exportMesh = cuboid3D.mesh;
    }
    else if (currentShape == CIRCLE)
    {
        sphere3D.build();
        exportMesh = sphere3D.mesh;
    }
    else
    {
        QMessageBox::warning(parent, "No Shape", "Please draw a shape first.");
        return;
    }

    if (exportMesh.vertices.isEmpty() || exportMesh.triangles.isEmpty())
    {
        QMessageBox::warning(parent, "Empty Mesh", "No 3D mesh is available to export.");
        return;
    }

    QString fileName = QFileDialog::getSaveFileName(
        parent,
        "Save STL File",
        "shape.stl",
        "STL Files (*.stl)"
    );

    if (fileName.isEmpty())
        return;

    bool ok = STLExporter::saveASCII(exportMesh, fileName);

    if (ok)
        QMessageBox::information(parent, "Success", "STL file exported successfully.");
    else
        QMessageBox::critical(parent, "Error", "Failed to save STL file.");
}