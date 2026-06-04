#pragma once

#include <QWidget>

#include <AIS_InteractiveContext.hxx>
#include <Standard_Handle.hxx>
#include <TopoDS_Shape.hxx>
#include <V3d_View.hxx>
#include <V3d_Viewer.hxx>

// Qt widget that embeds an OCCT 3D viewer.
class OcctWidget : public QWidget
{
    Q_OBJECT

public:
    explicit OcctWidget(QWidget* parent = nullptr);
    ~OcctWidget() override;

    Handle(AIS_InteractiveContext) context() const { return myContext; }

    void displayShape(const TopoDS_Shape& shape);
    void fitAll();

protected:
    void resizeEvent(QResizeEvent* event) override;
    QPaintEngine* paintEngine() const override { return nullptr; }

private:
    Handle(V3d_Viewer)             myViewer;
    Handle(V3d_View)               myView;
    Handle(AIS_InteractiveContext) myContext;
};
