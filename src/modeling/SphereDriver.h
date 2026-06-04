#pragma once

#include <Standard_DefineHandle.hxx>
#include <TFunction_Driver.hxx>
#include <TFunction_Logbook.hxx>

DEFINE_STANDARD_HANDLE(SphereDriver, TFunction_Driver)

// Parameterized sphere modeling driver.
// Reads center (X,Y,Z) and radius from TDataStd_Real
// attributes on child labels 1-4, generates a solid sphere.
class SphereDriver : public TFunction_Driver
{
public:
    static const Standard_GUID& GetID();

    SphereDriver();

    Standard_Integer Execute(Handle(TFunction_Logbook)& log) const override;

    DEFINE_STANDARD_RTTIEXT(SphereDriver, TFunction_Driver)
};
