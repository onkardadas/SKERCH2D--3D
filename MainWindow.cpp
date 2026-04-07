#include "MainWindow.h"
#include "GLWidget.h"

#include <QDockWidget>
#include <QListWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QMenuBar>
#include <QActionGroup>
#include <QSize>
#include <QMenu>
#include <QAction>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("2D to 3D Shape Transformation");
    resize(1400, 900);

    // ===== OpenGL Widget =====
    glWidget = new GLWidget(this);
    setCentralWidget(glWidget);

    // ===== Left Dock =====
    QDockWidget* dock = new QDockWidget("SHAPE", this);
    dock->setAllowedAreas(Qt::LeftDockWidgetArea);
    dock->setFeatures(QDockWidget::NoDockWidgetFeatures);

    QWidget* dockWidget = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(dockWidget);

    QLabel* title = new QLabel("SHAPE");
    title->setStyleSheet("color:white; font-size:30px; font-weight:bold; margin:10px;");
    layout->addWidget(title);

    shapeList = new QListWidget();
    shapeList->setIconSize(QSize(40, 40));
    shapeList->setStyleSheet(
        "QListWidget { background-color:#2c2c2c; color:white; font-size:18px; border-radius:8px; }"
        "QListWidget::item { height:55px; padding:8px; }"
        "QListWidget::item:selected { background-color:#444; }"
    );

    shapeList->addItem(new QListWidgetItem(QIcon(":/SKETCH2D3D/icons/square.png"), "Square"));
    shapeList->addItem(new QListWidgetItem(QIcon(":/SKETCH2D3D/icons/rectangle.png"), "Rectangle"));
    shapeList->addItem(new QListWidgetItem(QIcon(":/SKETCH2D3D/icons/circle.png"), "Circle"));

    layout->addWidget(shapeList);
    dockWidget->setLayout(layout);
    dock->setWidget(dockWidget);
    addDockWidget(Qt::LeftDockWidgetArea, dock);

    // ===== Menu =====
    QMenu* fileMenu = menuBar()->addMenu("File");
    QMenu* viewMenu = menuBar()->addMenu("View");

    QAction* downloadAction = new QAction("Download STL", this);
    fileMenu->addAction(downloadAction);

    QAction* clearAction = new QAction("Clear", this);
    fileMenu->addAction(clearAction);

    QAction* view2D = new QAction("2D", this);
    QAction* view3D = new QAction("3D", this);

    view2D->setCheckable(true);
    view3D->setCheckable(true);
    view2D->setChecked(true);

    QActionGroup* viewGroup = new QActionGroup(this);
    viewGroup->addAction(view2D);
    viewGroup->addAction(view3D);

    viewMenu->addAction(view2D);
    viewMenu->addAction(view3D);

    connect(view2D, &QAction::triggered, this, [=]() {
        glWidget->setMode3D(false);
        });

    connect(view3D, &QAction::triggered, this, [=]() {
        glWidget->setMode3D(true);
        });

    connect(downloadAction, &QAction::triggered, this, [=]() {
        glWidget->downloadSTL(this);
        });

    connect(clearAction, &QAction::triggered, this, [=]() {
        glWidget->clearScene();
        });

    // ===== Shape Selection =====
    connect(shapeList, &QListWidget::currentRowChanged, this, [=](int row) {
        if (row == 0) glWidget->setShapeType(1); // Square
        if (row == 1) glWidget->setShapeType(2); // Rectangle
        if (row == 2) glWidget->setShapeType(3); // Circle
        });

    setStyleSheet(
        "QMainWindow { background-color:#1e1e1e; }"
        "QMenuBar { background-color:#1e1e1e; color:white; font-size:18px; }"
        "QMenuBar::item:selected { background-color:#333; }"
        "QMenu { background-color:#2b2b2b; color:white; }"
        "QDockWidget { color:white; font-size:18px; }"
    );
}

MainWindow::~MainWindow()
{
}