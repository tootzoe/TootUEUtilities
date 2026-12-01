/**************************************************************************
**   Copyright @ 2026 TOOTzoe.com
**   Special keywords: zoezoe 30/11/2026 2026
**   Environment variables:
**
**
**
**   E-mail : toot@tootzeo.com
**   Tel    : +855-93618123
**   Website: http://www.tootzoe.com
**
**************************************************************************/



#ifdef Q_CC_MSVC
#pragma execution_character_set("UTF-8")
#endif


//------------------------------------------------------------------------



#ifndef TMAINWND_H
#define TMAINWND_H

#include <QWidget>

QT_FORWARD_DECLARE_CLASS(QLabel)
QT_FORWARD_DECLARE_CLASS(QLineEdit)

class TMainWnd : public QWidget
{
    Q_OBJECT
public:
    explicit TMainWnd(QWidget *parent = nullptr);

signals:






public:

public slots:

    void onOpenImgae();
    void onSaveImgae();


private:
    void initData();
    void SetupUI();





    QString imgPathname;

    QLineEdit *UEProjectFolderLE;
    QLabel *previewImgLb;

};

#endif // TMAINWND_H
