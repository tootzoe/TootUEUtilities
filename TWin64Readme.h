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



#ifndef TWIN64README_H
#define TWIN64README_H

#include <QWidget>

QT_FORWARD_DECLARE_CLASS(QLabel)
QT_FORWARD_DECLARE_CLASS(QTextEdit)

class TWin64Readme : public QWidget
{
    Q_OBJECT
public:
    explicit TWin64Readme(QWidget *parent = nullptr);

    const QString& fetchRcFileContent();

signals:
    void logMsg(const QString&);

public slots:
    void updateRcFileContent(const QString& uePrjPath , const QString& prjName);

private:
    void initData();
    void SetupUI();


    QLabel* rcInfoLb;
    QTextEdit* win64RcTE;

    QString uePrjName;
    QString rcFileContentFromEPIC;

};

#endif // TWIN64README_H
