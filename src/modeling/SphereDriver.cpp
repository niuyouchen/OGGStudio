#include "SphereDriver.h"

#include <BRepPrimAPI_MakeSphere.hxx>
#include <Precision.hxx>
#include <Standard_GUID.hxx>
#include <TDataStd_Real.hxx>
#include <TNaming_Builder.hxx>
#include <gp_Pnt.hxx>

IMPLEMENT_STANDARD_HANDLE(SphereDriver, TFunction_Driver)
IMPLEMENT_STANDARD_RTTIEXT(SphereDriver, TFunction_Driver)

const Standard_GUID& SphereDriver::GetID()
{
    static const Standard_GUID id("A1B2C3D4-E5F6-4a01-B2C3-D4E5F6A7B8C9");
    return id;
}

SphereDriver::SphereDriver() {}

Standard_Integer SphereDriver::Execute(Handle(TFunction_Logbook)& log) const
{
    if (Label().IsNull())
        return 1;

    // Read parameters: center X, Y, Z and radius
    // from TDataStd_Real attributes on child labels 1-4.
    Handle(TDataStd_Real) cxAttr, cyAttr, czAttr, rAttr;
    if (!Label().FindChild(1).FindAttribute(TDataStd_Real::GetID(), cxAttr))
        return 2;
    if (!Label().FindChild(2).FindAttribute(TDataStd_Real::GetID(), cyAttr))
        return 2;
    if (!Label().FindChild(3).FindAttribute(TDataStd_Real::GetID(), czAttr))
        return 2;
    if (!Label().FindChild(4).FindAttribute(TDataStd_Real::GetID(), rAttr))
        return 2;

    const double cx     = cxAttr->Get();
    const double cy     = cyAttr->Get();
    const double cz     = czAttr->Get();
    const double radius = rAttr->Get();

    if (radius < Precision::Confusion())
        return 3;

    // Build sphere using OGG modeling API
    gp_Pnt center(cx, cy, cz);
    BRepPrimAPI_MakeSphere mkSphere(center, radius);
    mkSphere.Build();
    if (!mkSphere.IsDone())
        return 4;

    const TopoDS_Shape sphere = mkSphere.Shape();

    // Permanent naming via TNaming
    TNaming_Builder builder(Label());
    builder.Generated(sphere);

    // Validate execution in logbook
    TFunction_Driver::Validate(log);
    return 0;
}
