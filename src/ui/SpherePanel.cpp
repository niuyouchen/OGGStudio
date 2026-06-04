#include "SpherePanel.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QPushButton>
#include <QVBoxLayout>

SpherePanel::SpherePanel(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Sphere"));
    setMinimumWidth(320);

    auto* mainLayout = new QVBoxLayout(this);

    // --- Parameter inputs ---
    auto* formLayout = new QFormLayout();

    mX = new QDoubleSpinBox();
    mX->setRange(-1000.0, 1000.0);
    mX->setDecimals(3);
    mX->setValue(0.0);
    mX->setSingleStep(1.0);
    mX->setSuffix(" mm");
    formLayout->addRow(tr("Center X:"), mX);

    mY = new QDoubleSpinBox();
    mY->setRange(-1000.0, 1000.0);
    mY->setDecimals(3);
    mY->setValue(0.0);
    mY->setSingleStep(1.0);
    mY->setSuffix(" mm");
    formLayout->addRow(tr("Center Y:"), mY);

    mZ = new QDoubleSpinBox();
    mZ->setRange(-1000.0, 1000.0);
    mZ->setDecimals(3);
    mZ->setValue(0.0);
    mZ->setSingleStep(1.0);
    mZ->setSuffix(" mm");
    formLayout->addRow(tr("Center Z:"), mZ);

    mRadius = new QDoubleSpinBox();
    mRadius->setRange(0.01, 500.0);
    mRadius->setDecimals(3);
    mRadius->setValue(50.0);
    mRadius->setSingleStep(5.0);
    mRadius->setSuffix(" mm");
    formLayout->addRow(tr("Radius:"), mRadius);

    mainLayout->addLayout(formLayout);
    mainLayout->addSpacing(12);

    // --- Buttons ---
    auto* buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttonBox->button(QDialogButtonBox::Ok)->setText(tr("Confirm"));
    buttonBox->button(QDialogButtonBox::Cancel)->setText(tr("Cancel"));
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    mainLayout->addWidget(buttonBox);
}

double SpherePanel::centerX() const { return mX->value(); }
double SpherePanel::centerY() const { return mY->value(); }
double SpherePanel::centerZ() const { return mZ->value(); }
double SpherePanel::radius()  const { return mRadius->value(); }
