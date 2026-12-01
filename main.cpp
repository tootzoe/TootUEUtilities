/**************************************************************************
**   Copyright @ 2014 TOOTzoe.com
**   Special keywords: zoe 27/7/2020 2020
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




#include <QApplication>
#include <QDebug>

#include "TMainWnd.h"


int main(int argc, char** argv)
{

    QApplication app(argc, argv);

    qDebug() << " Built data: = " << TOOTBUILDDATE;


    TMainWnd wnd;
    wnd.show();


    return  app.exec();

}








