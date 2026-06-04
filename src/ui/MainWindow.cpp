#include "MainWindow.h"
#include "SpherePanel.h"
#include "modeling/SphereDriver.h"
#include "viewer/OcctWidget.h"

#include <QAction>
#include <TDocStd_Application.hxx>
#include <TDataStd_Real.hxx>
#include <TFunction_Driver.hxx>
#include <TFunction_DriverTable.hxx>
#include <TFunction_Function.hxx>
#include <TFunction_Logbook.hxx>
#include <TNaming_NamedShape.hxx>

#include <SARibbonBar.h>
#include <SARibbonCategory.h>
#include <SARibbonPanel.h>

#include <BRepPrimAPI_MakeSphere.hxx>
#include <gp_Pnt.hxx>

MainWindow::MainWindow(QWidget* parent)
    : SARibbonMainWindow(parent)
{
    setWindowTitle(tr("OGGStudio"));

    // ---- Initialize OCAF document ----
    Handle(TDocStd_Application) app = new TDocStd_Application();
    app->NewDocument("MDTV-Standard", myDocument);
    myRootLabel = myDocument->Main();

    // ---- Register SphereDriver ----
    TFunction_DriverTable::Get()->AddDriver(
        SphereDriver::GetID(), new SphereDriver());

    // ---- Viewer (central widget) ----
    myViewer = new OcctWidget(this);
    setCentralWidget(myViewer);

    // ---- Ribbon bar ----
    createRibbon();
}

// ─── Ribbon construction ────────────────────────────────────────
void MainWindow::createRibbon()
{
    SARibbonBar* ribbon = ribbonBar();
    ribbon->applicationButton()->setText(tr("File"));

    // Modeling category
    SARibbonCategory* catModel = ribbon->addCategoryPage(tr("Modeling"));
    catModel->setObjectName("categoryModel");

    // Primitive panel
    SARibbonPanel* panelPrim = catModel->addPanel(tr("Primitive"));
    panelPrim->setObjectName("panelPrim");

    QAction* actSphere = new QAction(QIcon(), tr("Sphere"), this);
    actSphere->setObjectName("actSphere");
    actSphere->setToolTip(tr("Create a sphere by center point and radius"));
    connect(actSphere, &QAction::triggered, this, &MainWindow::onSphereAction);
    panelPrim->addLargeAction(actSphere);
}

// ─── Slot: Sphere command triggered ─────────────────────────────
void MainWindow::onSphereAction()
{
    SpherePanel dlg(this);
    if (dlg.exec() != QDialog::Accepted)
        return;

    createSphere(dlg.centerX(), dlg.centerY(), dlg.centerZ(), dlg.radius());
}

// ─── Sphere creation with OCAF ──────────────────────────────────
void MainWindow::createSphere(double cx, double cy, double cz, double radius)
{
    // 1. Create a TDF label for this sphere feature
    TDF_Label sphereLabel = myRootLabel.NewChild();

    // 2. Store parameters as TDataStd_Real on child labels 1-4
    TDataStd_Real::Set(sphereLabel.FindChild(1, true), cx);
    TDataStd_Real::Set(sphereLabel.FindChild(2, true), cy);
    TDataStd_Real::Set(sphereLabel.FindChild(3, true), cz);
    TDataStd_Real::Set(sphereLabel.FindChild(4, true), radius);

    // 3. Bind TFunction_Function to this label with SphereDriver GUID
    Handle(TFunction_Function) func =
        TFunction_Function::Set(sphereLabel, SphereDriver::GetID());

    // 4. Execute the driver (parameterized modeling)
    Handle(TFunction_Logbook) log = TFunction_Logbook::Set(sphereLabel);
    Handle(TFunction_Driver) driver;
    if (TFunction_DriverTable::Get()->FindDriver(SphereDriver::GetID(), driver)) {
        driver->Init(sphereLabel);
        driver->Execute(log);
    }

    // 5. Retrieve TNaming_NamedShape for display
    Handle(TNaming_NamedShape) ns;
    if (sphereLabel.FindAttribute(TNaming_NamedShape::GetID(), ns) && !ns->IsEmpty()) {
        myViewer->displayShape(ns->Get());
        myViewer->fitAll();
    }
}
