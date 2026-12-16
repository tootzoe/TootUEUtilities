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
QT_FORWARD_DECLARE_CLASS(TWin64Readme)

class TMainWnd : public QWidget
{
    Q_OBJECT
public:
    explicit TMainWnd(QWidget *parent = nullptr);

signals:


    void uePrjFolderPathChged(const QString&);

    void appendLogToTE(const QString&);

public:

public slots:

    void onOpenImgae();


    void appendLog(const QString& txt);


    // QWidget interface
protected:
    virtual void dragEnterEvent(QDragEnterEvent *event) override;
        virtual void dropEvent(QDropEvent *event) override;
private slots:
    // win64
    void genWin64Icon();
    void genWin64Conf();
    // mac
     void genMacIcon();
    void genMacConf();
    //android
       void genAndroidIcon();
    void genAndroidConf();
    // ios
    void genIOSIcon();
    void genIOSConf();
    //all
    void genIconForAllPlatforms();
    void genConfForAllPlatforms();
    //
    void genPrjSplashBmp();
    //
    void genQtPrj();

private:
    void initData();
    void SetupUI();

    void copyIOSIconsToUEsrcFolder();
    void updUProjectPathname(const QString &path);

    bool isImgPathnameOK();
    bool tootMkFolderPath(const QString &path);


    QString uePrjNameFromFolder(const QString& folderPath);


    QString imgPathname;
    QString uePrjName;

    QLineEdit *UEProjectFolderLE;
    QLabel *previewImgLb;


    //
    TWin64Readme* win64ReadmeWnd;

    //
    bool includingVR;





};

#endif // TMAINWND_H
