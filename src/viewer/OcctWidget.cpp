#include "OcctWidget.h"

#include <AIS_Shape.hxx>
#include <Aspect_DisplayConnection.hxx>
#include <Graphic3d_GraphicDriver.hxx>
#include <OpenGl_GraphicDriver.hxx>
#include <Standard_Handle.hxx>
#include <WNT_Window.hxx>

OcctWidget::OcctWidget(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_NativeWindow);
    setAttribute(Qt::WA_PaintOnScreen);
    setAttribute(Qt::WA_NoSystemBackground);
    setAutoFillBackground(false);

    // Create the 3D viewer
    Handle(Graphic3d_GraphicDriver) driver = new OpenGl_GraphicDriver(
        new Aspect_DisplayConnection());
    myViewer = new V3d_Viewer(driver);
    myViewer->SetDefaultLights();
    myViewer->SetLightOn();

    myContext = new AIS_InteractiveContext(myViewer);

    // Create view and bind to this widget's native window
    myView = myViewer->CreateView();
    Handle(WNT_Window) hWnd = new WNT_Window(reinterpret_cast<Aspect_Handle>(winId()));
    myView->SetWindow(hWnd);

    myView->SetBackgroundColor(Quantity_NOC_GRAY15);
    myView->MustBeResized();
    myView->TriedronDisplay(Aspect_TOTP_LEFT_LOWER, Quantity_NOC_WHITE, 0.08, V3d_ZBUFFER);
}

OcctWidget::~OcctWidget()
{
    myContext.Nullify();
    myView.Nullify();
    myViewer.Nullify();
}

void OcctWidget::displayShape(const TopoDS_Shape& shape)
{
    Handle(AIS_Shape) aisShape = new AIS_Shape(shape);
    myContext->Display(aisShape, Standard_True);
}

void OcctWidget::fitAll()
{
    myView->FitAll();
    myView->Redraw();
}

void OcctWidget::resizeEvent(QResizeEvent* event)
{
    QWidget::resizeEvent(event);
    if (!myView.IsNull()) {
        myView->MustBeResized();
    }
}
