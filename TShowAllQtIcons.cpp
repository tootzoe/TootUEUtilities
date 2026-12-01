/**************************************************************************
**   Copyright @ 2026 TOOTzoe.com
**   Special keywords: thor 12/01/2026 2026
**   Environment variables:
**
**
**
**   E-mail : toot@tootzeo.com
**   Tel    : 13802205042
**   Website: http://www.tootzoe.com
**
**************************************************************************/



#ifdef Q_CC_MSVC
#pragma execution_character_set("UTF-8")
#endif


//------------------------------------------------------------------------



#include "TShowAllQtIcons.h"

#include <QtWidgets>


TShowAllQtIcons::TShowAllQtIcons(QWidget *parent)
    : QWidget{parent}
{

    SetupUI();
    resize(1000,800);

}

void TShowAllQtIcons::SetupUI()
{


 QGridLayout *gridLO = new QGridLayout( );

    QMetaEnum metaEnum = QMetaEnum::fromType<QStyle::StandardPixmap>();
    const int columns = 4;
    int count = 0;

    for (int i = 0; i < metaEnum.keyCount(); ++i) {
        int value = metaEnum.value(i);
        const char *name = metaEnum.key(i);

        // Skip internal/custom base markers
        if (QString(name) == "SP_CustomBase") continue;

        auto pixmapEnum = static_cast<QStyle::StandardPixmap>(value);
        QIcon icon = qApp->style()  ->standardIcon(pixmapEnum);

        QPushButton *btn = new QPushButton(icon, name);
        btn->setStyleSheet("text-align: left; padding: 6px;");
        gridLO->addWidget(btn, count / columns, count % columns);
        count++;
    }



    QScrollArea *scrollArea = new QScrollArea;
    //scrollArea->setWidget(container);
    scrollArea->setLayout(gridLO);
    scrollArea->setWidgetResizable(true);
    scrollArea->setWindowTitle("Qt Standard Icons");

   // gridLO->addWidget(scrollArea);

   QVBoxLayout *mainLO = new QVBoxLayout;
   mainLO->addWidget(scrollArea);

    setLayout(mainLO);

}
