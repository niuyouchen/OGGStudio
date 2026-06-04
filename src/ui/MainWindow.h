#pragma once

#include <SARibbonMainWindow.h>

#include <TDocStd_Document.hxx>
#include <TDF_Label.hxx>

class OcctWidget;
class QAction;

class MainWindow : public SARibbonMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onSphereAction();

private:
    void createRibbon();
    void createSphere(double cx, double cy, double cz, double radius);

    OcctWidget*               myViewer    = nullptr;
    Handle(TDocStd_Document)  myDocument;
    TDF_Label                 myRootLabel;  // root label in document
};
