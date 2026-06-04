#pragma once

#include <QDialog>
#include <QDoubleSpinBox>
#include <QLabel>

// Sphere parameter input dialog.
// Contains center coordinate (X, Y, Z) and radius inputs
// with Confirm and Cancel buttons.
class SpherePanel : public QDialog
{
    Q_OBJECT

public:
    explicit SpherePanel(QWidget* parent = nullptr);

    double centerX() const;
    double centerY() const;
    double centerZ() const;
    double radius() const;

private:
    QDoubleSpinBox* mX;
    QDoubleSpinBox* mY;
    QDoubleSpinBox* mZ;
    QDoubleSpinBox* mRadius;
};
