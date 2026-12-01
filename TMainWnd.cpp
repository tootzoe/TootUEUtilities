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



#include "TMainWnd.h"
#include "TShowAllQtIcons.h"
#include "TWin64Readme.h"

#include <QtWidgets>


TMainWnd::TMainWnd(QWidget *parent)
    : QWidget{parent}
{

    initData();

    SetupUI();

    resize(1400, 1000);

}



void TMainWnd::initData()
{

}

void TMainWnd::SetupUI()
{
    QVBoxLayout *mainLO = new QVBoxLayout();


         QPushButton *showAllIconBtn = new QPushButton(tr("Show All Icon"));
    connect( showAllIconBtn , &QPushButton::clicked , [&](){
        TShowAllQtIcons* IconWnd = new TShowAllQtIcons;
        IconWnd->show();
    }   );

    mainLO->addWidget(showAllIconBtn);


    QGridLayout* gridLO1 = new QGridLayout;
      mainLO->addLayout(gridLO1);

     UEProjectFolderLE = new QLineEdit;
     UEProjectFolderLE->setReadOnly(true);

     gridLO1->addWidget(new QLabel(tr("UE Project : ") ) ,0,0 ,1,1 );
     gridLO1->addWidget(UEProjectFolderLE ,0,1 ,1,1 );




        QPushButton *chooseUEFolderBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DirHomeIcon)
         , tr("Choose UE Project") );
    connect( chooseUEFolderBtn , &QPushButton::clicked , [&](){
    QString p = QFileDialog::getExistingDirectory(this,tr("Chooese UE Project folder...."));
        UEProjectFolderLE->setText(p);
    }  );

    gridLO1->addWidget(chooseUEFolderBtn ,0,2 ,1,1 );



    QPushButton *openImgBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileIcon),tr("Choose Image"));
    connect( openImgBtn , &QPushButton::clicked , this, &TMainWnd::onOpenImgae   );

    mainLO->addWidget(openImgBtn);


    QHBoxLayout *hLO1 = new QHBoxLayout;
     mainLO->addLayout(hLO1);
    ///////////////// win64
    QGroupBox* win64Gp = new QGroupBox(tr("Window"));
    hLO1->addWidget(win64Gp);
    QVBoxLayout* vLO1 = new QVBoxLayout;
    win64Gp->setLayout(vLO1);
         QPushButton *win64ReadmeBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_MessageBoxInformation),
     tr(" Readme "));
    connect( win64ReadmeBtn , &QPushButton::clicked , [&](){
    TWin64Readme* win64ReadmeWnd = new TWin64Readme;
    win64ReadmeWnd->show();
    }  );
    vLO1->addWidget(win64ReadmeBtn);

     QPushButton *win64SaveIconBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DialogApplyButton),
     tr("Save Icon"));
    connect( win64SaveIconBtn , &QPushButton::clicked , [&](){}  );

    vLO1->addWidget(win64SaveIconBtn);
    //////////////////////
    ///////////////// Mac
    QGroupBox* macGp = new QGroupBox(tr("Mac"));
    hLO1->addWidget(macGp);
    QVBoxLayout* vLO2 = new QVBoxLayout;
    macGp->setLayout(vLO2);
    QPushButton *macSaveIconBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DialogApplyButton),
                                                    tr("Save Icon"));
    connect( macSaveIconBtn , &QPushButton::clicked , [&](){} );

    vLO2->addWidget(macSaveIconBtn);
    //////////////////////
    ///////////////// Android
    QGroupBox* androidGp = new QGroupBox(tr("Android"));
    hLO1->addWidget(androidGp);
    QVBoxLayout* vLO3 = new QVBoxLayout;
    androidGp->setLayout(vLO3);
    QPushButton *androidSaveIconBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DialogApplyButton),
                                                    tr("Save Icon"));
    connect( androidSaveIconBtn , &QPushButton::clicked , [&](){} );

    vLO3->addWidget(androidSaveIconBtn);
    //////////////////////
    ///////////////// iOS
    QGroupBox* iOSGp = new QGroupBox(tr("iOS"));
    hLO1->addWidget(iOSGp);
    QVBoxLayout* vLO4 = new QVBoxLayout;
    iOSGp->setLayout(vLO4);
    QPushButton *iOSSaveIconBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DialogApplyButton),
                                                      tr("Save Icon"));
    connect( iOSSaveIconBtn , &QPushButton::clicked , [&](){} );

    vLO4->addWidget(iOSSaveIconBtn);
    //////////////////////

    QPushButton *AllPlatformSaveIconBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileDialogListView),
    tr("Save Icons for All Platforms"));
    connect( AllPlatformSaveIconBtn , &QPushButton::clicked , this, &TMainWnd::onSaveImgae   );

    hLO1->addWidget(AllPlatformSaveIconBtn);


    previewImgLb = new QLabel;
    mainLO->addWidget(previewImgLb, 100 , Qt::AlignCenter);

    setLayout(mainLO);

}


void TMainWnd::onOpenImgae()
{
    imgPathname = QFileDialog::getOpenFileName(this,tr("Choose a 1024x1024pix image....") , QDir::homePath() + "/Pictures" , tr("Images (*.png *.jpg *.jpeg)") );

    qDebug() << imgPathname;


    previewImgLb->setPixmap(QPixmap::fromImage(QImage(imgPathname)));



}

void TMainWnd::onSaveImgae()
{

    QFileInfo finfo(imgPathname);
    if(!finfo.exists()) return;

    QString savingFolder = QFileDialog::getExistingDirectory( this,tr("Choose a folder for saveing icon....") , finfo.absoluteFilePath()  );

    qDebug() << savingFolder;


    QStringList iconNameLs;
    iconNameLs << "Icon1024.png"
                  << "IPadIcon83.5@2x.png"
                  << "IPadIcon76@2x.png"
                  << "IPhoneIcon60@2x.png"
                  ;
    QList<quint16> imgSzLs;
            imgSzLs << 1024
                    << 167
                    << 152
                    << 120
            ;


    QImage img(imgPathname  );

    if(!img.isNull()){
        qDebug() << " yes, img.......";

        QImage tmpImg = img.convertedTo(QImage::Format_RGB888);

        for(int i = 0 ; i < iconNameLs.size() ; i ++){
            qDebug() << "save to : " << savingFolder + iconNameLs.at(i) ;
            tmpImg.scaled(imgSzLs.at(i),imgSzLs.at(i)) .save(savingFolder + iconNameLs.at(i) , "png");
        }


      //

    }

}
