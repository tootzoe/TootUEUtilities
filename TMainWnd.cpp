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

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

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
     connect(  UEProjectFolderLE  , &QLineEdit::textChanged , this, &TMainWnd::uePrjFolderPathChged);

     gridLO1->addWidget(new QLabel(tr("UE Project : ") ) ,0,0 ,1,1 );
     gridLO1->addWidget(UEProjectFolderLE ,0,1 ,1,1 );




        QPushButton *chooseUEFolderBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DirHomeIcon)
         , tr("Choose UE Project") );
    connect( chooseUEFolderBtn , &QPushButton::clicked , [&](){
    QString p = QFileDialog::getExistingDirectory(this,tr("Chooese UE Project folder...."));
    if(p.isEmpty()) return;
        uePrjName = uePrjNameFromFolder(p);

        //qDebug() << uePrjName;
         appendLog("-------------======================--------------------");
        appendLog(tr("UE Project folder : %1").arg(p));
        appendLog(tr("UE Project name   : %1").arg(uePrjName));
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

         win64ReadmeWnd = new TWin64Readme;
     connect(win64ReadmeWnd, SIGNAL(logMsg(QString)), this, SLOT(appendLog(QString)));
     connect(this, &TMainWnd::uePrjFolderPathChged, [&](const QString& path){
        win64ReadmeWnd->updateRcFileContent(path, uePrjName);
     });


         QPushButton *win64ReadmeBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_MessageBoxInformation),
     tr(" Readme "));
    connect( win64ReadmeBtn , &QPushButton::clicked , [&](){
        win64ReadmeWnd->show();
    }  );

    vLO1->addWidget(win64ReadmeBtn);

     QPushButton *win64SaveIconBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DialogApplyButton),
     tr("Generate Icon"));
    connect( win64SaveIconBtn , &QPushButton::clicked , [&](){ genWin64Icon();}  );
    vLO1->addWidget(win64SaveIconBtn);

     QPushButton *win64GenConfBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileLinkIcon),
     tr("Generate Config"));
    connect( win64GenConfBtn , &QPushButton::clicked , [&](){genWin64Conf();}  );


    vLO1->addWidget(win64GenConfBtn);
    //////////////////////
    ///////////////// Mac
    QGroupBox* macGp = new QGroupBox(tr("Mac"));
    hLO1->addWidget(macGp);
    QVBoxLayout* vLO2 = new QVBoxLayout;
    macGp->setLayout(vLO2);
    QPushButton *macSaveIconBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DialogApplyButton),
                                                    tr("Generate Icon"));
    connect( macSaveIconBtn , &QPushButton::clicked , [&](){} );

    vLO2->addWidget(macSaveIconBtn);


     QPushButton *macGenConfBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileLinkIcon),
     tr("Generate Config"));
    connect( macGenConfBtn , &QPushButton::clicked , [&](){}  );

    vLO2->addWidget(macGenConfBtn);


    //////////////////////
    ///////////////// Android
    QGroupBox* androidGp = new QGroupBox(tr("Android"));
    hLO1->addWidget(androidGp);
    QVBoxLayout* vLO3 = new QVBoxLayout;
    androidGp->setLayout(vLO3);

    QCheckBox* includingVRCkb = new QCheckBox(tr("Including VR"));
    includingVRCkb->setChecked(true);
    vLO3->addWidget(includingVRCkb);

    QPushButton *androidSaveIconBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DialogApplyButton),
                                                    tr("Generate Icon"));
    connect( androidSaveIconBtn , &QPushButton::clicked , [&](){genAndroidIcon();} );
    vLO3->addWidget(androidSaveIconBtn);


     QPushButton *androidGenConfBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileLinkIcon),
     tr("Generate Config"));
    connect( androidGenConfBtn , &QPushButton::clicked , [&](){genAndroidConf();}  );
    vLO3->addWidget(androidGenConfBtn);

    //////////////////////
    ///////////////// iOS
    QGroupBox* iOSGp = new QGroupBox(tr("iOS"));
    hLO1->addWidget(iOSGp);
    QVBoxLayout* vLO4 = new QVBoxLayout;
    iOSGp->setLayout(vLO4);
    QPushButton *iOSSaveIconBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DialogApplyButton),
                                                      tr("Generate Icon"));
    connect( iOSSaveIconBtn , &QPushButton::clicked , [&](){} );

    vLO4->addWidget(iOSSaveIconBtn);

         QPushButton *iOSGenConfBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileLinkIcon),
     tr("Generate Config"));
    connect( iOSGenConfBtn , &QPushButton::clicked , [&](){}  );
    vLO4->addWidget(iOSGenConfBtn);
    //////////////////////

    QGroupBox* allGp = new QGroupBox(tr("All"));
    hLO1->addWidget(allGp);
    QVBoxLayout* vLO5 = new QVBoxLayout;
    allGp->setLayout(vLO5);


    QPushButton *AllPlatformSaveIconBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileDialogListView),
    tr("Generate Icons for All Platforms"));
    connect( AllPlatformSaveIconBtn , &QPushButton::clicked ,  [&](){} );
    vLO5->addWidget(AllPlatformSaveIconBtn);

     QPushButton *AllPlatformGenConfBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileLinkIcon),
    tr("Generate Config for All Platforms"));
    connect( AllPlatformGenConfBtn , &QPushButton::clicked ,  [&](){}   );
    vLO5->addWidget(AllPlatformGenConfBtn);

    //
    QHBoxLayout* hLOTE = new QHBoxLayout;
    QTextEdit* logTE = new QTextEdit;
    logTE->setReadOnly(true);
     connect(this, SIGNAL(appendLogToTE(QString)) ,  logTE, SLOT(append(QString)));
    hLOTE->addWidget(logTE);
    QPushButton* cleanTELogBtn = new QPushButton(tr("Clean Log"));
    connect(cleanTELogBtn, &QPushButton::clicked ,logTE, &QTextEdit::clear);
    hLOTE->addWidget(cleanTELogBtn);
    mainLO->addLayout(hLOTE);


    //
    previewImgLb = new QLabel;
    mainLO->addWidget(previewImgLb, 100 , Qt::AlignCenter);

    setLayout(mainLO);

}

bool TMainWnd::isImgPathnameOK()
{
    QFileInfo finfo(imgPathname);

    if(!finfo.exists()){
        QMessageBox::warning(this,tr("!! Warning....") , tr("Image for generating icon is NOT invalid....\n"
                                                            "Please choose a image first...."));

    }


    return finfo.exists();
}

bool TMainWnd::tootMkFolderPath(const QString &path)
{
   QDir tmpDir ;
    if( tmpDir.mkpath(path) ){
        appendLog(tr("Make dir from path : %1  successful....").arg(path));
        return true;
    }else{
        appendLog(tr("Make dir from path : %1  Error....").arg(path));
    }

    return false;
}

QString  TMainWnd::uePrjNameFromFolder(const QString &folderPath)
{
    QDir dir(folderPath);
    QStringList nameLs = dir.entryList( {"*.uproject"},  QDir::Files);

    //qDebug() << nameLs;
    if(nameLs.isEmpty())
      return QString("TootUEPrj");

    return nameLs.at(0).split(".").at(0);
}


void TMainWnd::onOpenImgae()
{
    imgPathname = QFileDialog::getOpenFileName(this,tr("Choose a 1024x1024pix image....") , QDir::homePath() + "/Pictures" , tr("Images (*.png *.jpg *.jpeg)") );

    if(imgPathname.isEmpty()) return;

    previewImgLb->setPixmap(QPixmap::fromImage(QImage(imgPathname)));

     appendLog(tr("Opend image from : %1").arg(imgPathname));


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

#pragma pack(push, 1)
struct ICONDIR {
    uint16_t idReserved = 0; // Must be 0
    uint16_t idType = 1;     // 1 for Icon (.ico)
    uint16_t idCount = 1;    // Number of images in the file
};

struct ICONDIRENTRY {
    uint8_t  bWidth;          // Width (0 means 256)
    uint8_t  bHeight;         // Height (0 means 256)
    uint8_t  bColorCount = 0; // 0 if >= 8bpp
    uint8_t  bReserved = 0;   // Must be 0
    uint16_t wPlanes = 1;     // Color planes
    uint16_t wBitCount = 32;  // Bits per pixel
    uint32_t dwBytesInRes;    // Size of image data in bytes
    uint32_t dwImageOffset;   // Offset of image data from start of file
};
#pragma pack(pop)

static void WritePngToMemory(void* context, void* data, int size) {
    auto* buffer = static_cast<std::vector<uint8_t>*>(context);
    auto* bytes = static_cast<uint8_t*>(data);
    buffer->insert(buffer->end(), bytes, bytes + size);
}

void TMainWnd::genWin64Icon()
{
    //qDebug() << imgPathname;
    if(!isImgPathnameOK()){
     return;
    }

    QImage img(imgPathname);
    img =   img.scaled(256,256);
    img = img.convertedTo(QImage::Format_RGBA8888);


    std::vector<uint8_t> imgData;
    stbi_write_png_to_func(WritePngToMemory, &imgData, img.width(), img.height(), 4, img.constBits(), img.width() * 4);


    // Prepare ICO headers
    ICONDIR dir;
    ICONDIRENTRY entry;
    entry.bWidth = 0;
    entry.bHeight = 0;
    entry.dwBytesInRes = static_cast<uint32_t>(imgData.size());
    entry.dwImageOffset = sizeof(ICONDIR) + sizeof(ICONDIRENTRY);

    QByteArray iconBa ;
    iconBa.append((const char*)&dir, sizeof(dir));
    iconBa.append((const char*)&entry, sizeof(entry));
    iconBa.append((const char*)imgData.data(), imgData.size());


    QString folder =  UEProjectFolderLE->text();
    if(folder.isEmpty())  folder = qApp->applicationDirPath();
    if(uePrjName.isEmpty()) uePrjName = qApp->applicationName();


    QFileInfo fi (tr("%1/Build/Windows/%2.ico").arg(folder).arg(uePrjName));
    if(!tootMkFolderPath(fi .absolutePath())) return;


     QString fn = fi.absoluteFilePath();


    QFile f(fn);
    if(f.open(QIODevice::WriteOnly)){
        f.write(iconBa);
        appendLog(tr("Generated icon  : %1  successful....").arg(fn));
    }else{
             appendLog(  tr(" !! Open %1  Error : %2").arg(fn).arg(f.errorString()) );
         }


    QFileInfo fi2 (tr("%1/Source/%2/Resources/Windows/%2.rc").arg(folder).arg(uePrjName));

    if(fi2.exists()){
       if(QMessageBox::No ==  QMessageBox::warning(this, tr(" !! File Exist...."), tr("File %1 exist.... \nOverride it?")
       .arg(fi2.absoluteFilePath()), QMessageBox::Yes | QMessageBox::No ) ){
              appendLog(  tr(" Cancelled writting %1 ....").arg( fi2.absoluteFilePath()) );
             return;
       }
    }

    if(!tootMkFolderPath(fi2.absolutePath())) return;


    fn = fi2.absoluteFilePath();


    QFile f2(fn);
    if(f2.open(QIODevice::WriteOnly)){
         f2.write(win64ReadmeWnd->fetchRcFileContent().toUtf8());
        appendLog(tr("Generated   : %1  successful....").arg(fn));
    }else{
             appendLog(  tr(" !! Open %1  Error : %2").arg(fn).arg(f2.errorString()) );
         }


}

void TMainWnd::genWin64Conf()
{

 //        QString folder =  UEProjectFolderLE->text();
 //    if(folder.isEmpty())  folder = qApp->applicationDirPath();
 //    if(uePrjName.isEmpty()) uePrjName = qApp->applicationName();

 // QFileInfo fi (tr("%1/Source/%2/Resources/Windows/%2.rc").arg(folder).arg(uePrjName));
 //    QDir tmpDir ;
 //    if( tmpDir.mkpath(fi.absolutePath()) ){
 //        appendLog(tr("Make dir from path : %1  successful....").arg(fi.absolutePath()));
 //    }else{
 //        appendLog(tr("Make dir from path : %1  Error....").arg(fi.absolutePath()));
 //    }


 //     QString fn = fi.absoluteFilePath();


 //    QFile f(fn);
 //    if(f.open(QIODevice::WriteOnly)){

 //        appendLog(tr("Generated   : %1  successful....").arg(fn));
 //    }else{
 //             appendLog(  tr(" !! Open %1  Error : %2").arg(fn).arg(f.errorString()) );
 //         }

}

void TMainWnd::genAndroidIcon()
{

 if(!isImgPathnameOK()){
     return;
    }


    QStringList iconNameLs;
    iconNameLs
    << "drawable-xhdpi"
    << "drawable-hdpi"
    << "drawable"
                  << "drawable-mdpi"
                  << "drawable-ldpi"
                  ;
    QList<quint16> imgSzLs;
            imgSzLs
            << 96
            << 72
            << 48
                    << 48
                    << 36
            ;

    QString folder =  UEProjectFolderLE->text();
    if(folder.isEmpty())  folder = qApp->applicationDirPath();
    if(uePrjName.isEmpty()) uePrjName = qApp->applicationName();




    QString drawableFolder;
    QImage img(imgPathname  );

    if(!img.isNull()){
         img =   img.scaled(imgSzLs.at(0),imgSzLs.at(0));
        QImage tmpImg = img.convertedTo(QImage::Format_RGB888);

        for(int i = 0 ; i < iconNameLs.size() ; i ++){
           QFileInfo fi (tr("%1/Build/Android/res/%2/icon.png").arg(folder).arg(iconNameLs.at(i)));
          if(!tootMkFolderPath(fi .absolutePath())) {
             return;
          }

          if(iconNameLs.at(i) == QString("drawable")){
                  drawableFolder = fi .absolutePath();
          }

            appendLog(  tr( "....Save to : %1" ).arg(    fi.absoluteFilePath() ) );
            tmpImg.scaled(imgSzLs.at(i),imgSzLs.at(i)) .save(fi.absoluteFilePath() , "png");
        }

    }

    ////

    QStringList miscImgsLs;
    miscImgsLs
    << tr("downloadimageh")
    << tr("downloadimagev")
    << tr("splashscreen_landscape")
    << tr("splashscreen_portrait")
            ;

    foreach (const QString& str , miscImgsLs) {
         QImage img2(tr(":/Img/imgs/%1.png").arg(str));
         QString fn =  tr("%1/%2.png").arg(drawableFolder).arg(str) ;
         img2.save( fn, "png");
          appendLog(  tr( "....Save to : %1" ).arg(   fn) );

    }
}

void TMainWnd::genAndroidConf()
{

}

void TMainWnd::appendLog(const QString &txt)
{
    emit appendLogToTE( tr("%1 >>:  %2").arg(QTime::currentTime().toString()).arg(  txt) );
}

