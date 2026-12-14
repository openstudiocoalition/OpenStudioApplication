/***********************************************************************************************************************
*  OpenStudio(R), Copyright (c) OpenStudio Coalition and other contributors.
*  See also https://openstudiocoalition.org/about/software_license/
***********************************************************************************************************************/

#include "LoopLibraryDialog.hpp"
#include <QLabel>
#include <QFrame>
#include <QPainter>
#include <QStyleOption>
#include <QVBoxLayout>
#include <QPushButton>
#include <QScrollArea>

namespace openstudio {

LoopLibraryDialog::LoopLibraryDialog(QWidget* parent) : QDialog(parent) {
  setObjectName("GrayWidget");

  setMinimumSize(280, 400);
  setSizeGripEnabled(true);

  setWindowTitle(tr("Add HVAC System"));
  setWindowFlags(Qt::WindowFlags(Qt::Dialog | Qt::WindowTitleHint | Qt::WindowCloseButtonHint));

  auto* mainVLayout = new QVBoxLayout();
  mainVLayout->setContentsMargins(0, 0, 0, 0);
  mainVLayout->setSpacing(0);
  setLayout(mainVLayout);

  auto* loopsLabel = new QLabel(tr("HVAC Systems"));
  loopsLabel->setStyleSheet("QLabel { margin-left: 5px; }");
  mainVLayout->addSpacing(5);
  mainVLayout->addWidget(loopsLabel);
  mainVLayout->addSpacing(5);

  auto* divider = new QFrame();
  divider->setFrameShape(QFrame::HLine);
  divider->setFrameShadow(QFrame::Sunken);
  mainVLayout->addWidget(divider);

  auto* scrollAreaWidget = new QWidget();
  scrollAreaWidget->setContentsMargins(0, 0, 0, 0);
  scrollAreaWidget->setObjectName("GrayWidget");

  auto* scrollAreaLayout = new QVBoxLayout();
  scrollAreaLayout->setContentsMargins(0, 0, 0, 0);
  scrollAreaLayout->setSpacing(0);
  scrollAreaLayout->setAlignment(Qt::AlignTop);

  scrollAreaWidget->setLayout(scrollAreaLayout);

  m_scrollArea = new QScrollArea();
  m_scrollArea->setFrameStyle(QFrame::NoFrame);
  m_scrollArea->setWidget(scrollAreaWidget);
  m_scrollArea->setWidgetResizable(true);
  m_scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);

  mainVLayout->addWidget(m_scrollArea, 100);

  mainVLayout->addStretch();

  //newItem( ADDTOMODEL_SYSTEM_TYPE_1,
  //         QString("Packaged Terminal \nAir Conditioner"),
  //         QPixmap(":/images/system_type_1.png") );

  //newItem( ADDTOMODEL_SYSTEM_TYPE_2,
  //         QString("Packaged Terminal Heat Pump"),
  //         QPixmap(":/images/system_type_2.png") );

  newItem(ADDTOMODEL_SYSTEM_TYPE_3, tr("Packaged Rooftop Unit"), QPixmap(":/images/system_type_3.png"));

  newItem(ADDTOMODEL_SYSTEM_TYPE_4, tr("Packaged Rooftop Heat Pump"), QPixmap(":/images/system_type_4.png"));

  newItem(ADDTOMODEL_SYSTEM_TYPE_5, tr("Packaged DX Rooftop VAV with Reheat"), QPixmap(":/images/system_type_5.png"));

  newItem(ADDTOMODEL_SYSTEM_TYPE_6, tr("Packaged Rooftop VAV with Parallel Fan Power Boxes and reheat"), QPixmap(":/images/system_type_6.png"));

  newItem(ADDTOMODEL_SYSTEM_TYPE_7, tr("Packaged Rooftop VAV with Reheat"), QPixmap(":/images/system_type_7.png"));

  newItem(ADDTOMODEL_SYSTEM_TYPE_8, tr("VAV with Parallel Fan-Powered Boxes and Reheat"), QPixmap(":/images/system_type_8.png"));

  newItem(ADDTOMODEL_SYSTEM_TYPE_9, tr("Warm Air Furnace Gas Fired"), QPixmap(":/images/system_type_9.png"));

  newItem(ADDTOMODEL_SYSTEM_TYPE_10, tr("Warm Air Furnace Electric"), QPixmap(":/images/system_type_10.png"));

  newItem(ADDTOMODEL_AIRLOOPHVAC, tr("Empty Air Loop"), QPixmap(":/images/air_loop_icon.png"));

  newItem(ADDTOMODEL_DUAL_AIRLOOPHVAC, tr("Dual Duct Air Loop"), QPixmap(":/images/air_loop_icon.png"));

  newItem(ADDTOMODEL_DOAS, tr("Dedicated Outdoor Air System"), QPixmap(":/images/air_loop_icon.png"));

  newItem(ADDTOMODEL_PLANTLOOP, tr("Empty Plant Loop"), QPixmap(":/images/plant_loop_icon.png"));

  newItem(ADDTOMODEL_SHWLOOP, tr("Service Hot Water Plant Loop"), QPixmap(":/images/shw_loop_icon.png"));
}

void LoopLibraryDialog::paintEvent(QPaintEvent* event) {
  QStyleOption opt;
  opt.initFrom(this);
  QPainter p(this);
  style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
}

void LoopLibraryDialog::onAddToModelClicked(AddToModelEnum addToModelEnum) {
  m_addToModelEnum = addToModelEnum;

  accept();
}

boost::optional<AddToModelEnum> LoopLibraryDialog::addToModelEnum() const {
  return m_addToModelEnum;
}

void LoopLibraryDialog::newItem(const AddToModelEnum& addToModelEnum, const QString& detailedText, const QPixmap& pixmap) {
  auto* itemView = new LoopItemView(addToModelEnum, detailedText, pixmap);

  connect(itemView, &LoopItemView::addToModelClicked, this, &LoopLibraryDialog::onAddToModelClicked);

  m_scrollArea->widget()->layout()->addWidget(itemView);

  auto* divider = new QFrame();
  divider->setFrameShape(QFrame::HLine);
  divider->setFrameShadow(QFrame::Sunken);

  m_scrollArea->widget()->layout()->addWidget(divider);
}

LoopItemView::LoopItemView(const AddToModelEnum& addToModelEnum, const QString& detailedText, const QPixmap& pixmap, QWidget* parent)
  : QWidget(parent), m_addToModelEnum(addToModelEnum), m_detailedText(detailedText), m_pixmap(pixmap) {
  auto* mainVLayout = new QVBoxLayout();

  setLayout(mainVLayout);

  auto* label = new QLabel(detailedText);
  label->setWordWrap(true);
  label->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
  mainVLayout->addWidget(label);

  auto* imageLabel = new QLabel();
  imageLabel->setFixedSize(m_pixmap.size());
  imageLabel->setPixmap(m_pixmap);
  mainVLayout->addWidget(imageLabel, 0, Qt::AlignCenter);

  auto* button = new QPushButton();
  button->setText(tr("Add to Model"));
  button->setObjectName("StandardGrayButton");
  mainVLayout->addWidget(button, 0, Qt::AlignRight);

  connect(button, &QPushButton::clicked, this, &LoopItemView::emitAddToModelClicked);
}

void LoopItemView::emitAddToModelClicked() {
  emit addToModelClicked(m_addToModelEnum);
}

//void LoopItemView::paintEvent ( QPaintEvent * event )
//{
//  QStyleOption opt;
//  opt.init(this);
//  QPainter p(this);
//  style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
//}

}  // namespace openstudio
