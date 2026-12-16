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

//
#include "ConfFilesData.h"



TMainWnd::TMainWnd(QWidget *parent)
    : QWidget{parent}
    ,includingVR(false)
{

    initData();

    SetupUI();

    resize(1400, 1000);

}



void TMainWnd::initData()
{

    setAcceptDrops(true);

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


    QHBoxLayout *hLO0 = new QHBoxLayout;
      mainLO->addLayout(hLO0);

     UEProjectFolderLE = new QLineEdit();

     //UEProjectFolderLE->setReadOnly(true);
     connect(  UEProjectFolderLE  , &QLineEdit::textChanged , this, &TMainWnd::uePrjFolderPathChged);

     hLO0->addWidget(new QLabel(tr("UE Project : ") )  );
     hLO0->addWidget(UEProjectFolderLE  );

#if 0
    QTimer::singleShot(1000 , [&](){
    UEProjectFolderLE->setText(" ");
    uePrjName = uePrjNameFromFolder(UEProjectFolderLE->text());
     });
#endif

        QPushButton *chooseUEFolderBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DirHomeIcon)
         , tr("Choose UE Project") );
    connect( chooseUEFolderBtn , &QPushButton::clicked , [&](){
    QString p = QFileDialog::getExistingDirectory(this,tr("Chooese UE Project folder...."));
    if(p.isEmpty()) return;
        updUProjectPathname(p);
    }  );

    hLO0->addWidget(chooseUEFolderBtn);
    //

    QPushButton *genQtPrjBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DialogHelpButton)
                                                     , tr("Gen Qt Prj") );
    connect( genQtPrjBtn , &QPushButton::clicked , [&](){genQtPrj();    }  );

    hLO0->addWidget(genQtPrjBtn);



    QPushButton *openImgBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileIcon),tr("Choose Image"));
    connect( openImgBtn , &QPushButton::clicked , [&](){
     imgPathname = QFileDialog::getOpenFileName(this,tr("Choose a 1024x1024pix image....") , QDir::homePath() + "/Pictures" , tr("Images (*.png *.jpg *.jpeg)") );

         if(imgPathname.isEmpty()) return;
        onOpenImgae();
    }   );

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
    connect( macSaveIconBtn , &QPushButton::clicked , [&](){genMacIcon();} );

    vLO2->addWidget(macSaveIconBtn);


     QPushButton *macGenConfBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileLinkIcon),
     tr("Generate Config"));
    connect( macGenConfBtn , &QPushButton::clicked , [&](){genMacConf();}  );

    vLO2->addWidget(macGenConfBtn);


    //////////////////////
    ///////////////// Android
    QGroupBox* androidGp = new QGroupBox(tr("Android"));
    hLO1->addWidget(androidGp);
    QVBoxLayout* vLO3 = new QVBoxLayout;
    androidGp->setLayout(vLO3);

    QCheckBox* includingVRCkb = new QCheckBox(tr("Including VR"));
    includingVRCkb->setChecked(true);
    connect(includingVRCkb, &QCheckBox::toggled , [&](bool b){includingVR = b;});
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
    connect( iOSSaveIconBtn , &QPushButton::clicked , [&](){genIOSIcon();} );

    vLO4->addWidget(iOSSaveIconBtn);

         QPushButton *iOSGenConfBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileLinkIcon),
     tr("Generate Config"));
    connect( iOSGenConfBtn , &QPushButton::clicked , [&](){genIOSConf();}  );
    vLO4->addWidget(iOSGenConfBtn);

    QPushButton *copyIconsToUESrcFolderBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_BrowserReload),
                                                 tr("Copy Icons to UEsrc"));
    connect( copyIconsToUESrcFolderBtn , &QPushButton::clicked , [&](){ copyIOSIconsToUEsrcFolder();}  );
    vLO4->addWidget(copyIconsToUESrcFolderBtn);



    //////////////////////

    QGroupBox* allGp = new QGroupBox(tr("All"));
    hLO1->addWidget(allGp);
    QVBoxLayout* vLO5 = new QVBoxLayout;
    allGp->setLayout(vLO5);


    QPushButton *AllPlatformSaveIconBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileDialogListView),
    tr("Generate Icons for All Platforms"));
    connect( AllPlatformSaveIconBtn , &QPushButton::clicked ,  [&](){genIconForAllPlatforms();} );
    vLO5->addWidget(AllPlatformSaveIconBtn);

     QPushButton *AllPlatformGenConfBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_FileLinkIcon),
    tr("Generate Config for All Platforms"));
    connect( AllPlatformGenConfBtn , &QPushButton::clicked ,  [&](){genConfForAllPlatforms();}   );
    vLO5->addWidget(AllPlatformGenConfBtn);

    QPushButton *genSplashBmpBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_DialogResetButton),
                                                         tr("Generate Splash Bmp"));
    connect( genSplashBmpBtn , &QPushButton::clicked ,  [&](){genPrjSplashBmp();}   );
    vLO5->addWidget(genSplashBmpBtn);



    //
    QHBoxLayout* hLOTE = new QHBoxLayout;
    QTextEdit* logTE = new QTextEdit;
    logTE->setReadOnly(true);
     connect(this, SIGNAL(appendLogToTE(QString)) ,  logTE, SLOT(append(QString)));
    hLOTE->addWidget(logTE);
    QPushButton* cleanTELogBtn = new QPushButton(qApp->style()->standardPixmap(QStyle::SP_TrashIcon), tr("Clean Log"));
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

    QImage img(imgPathname);
    previewImgLb->setPixmap(QPixmap::fromImage(img.scaledToHeight(256 , Qt::SmoothTransformation) ));

     appendLog(tr("Opend image from : %1").arg(imgPathname));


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
    img =   img.scaled(256,256 , Qt::KeepAspectRatio, Qt::SmoothTransformation);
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
        QString folder =  UEProjectFolderLE->text();
    if(folder.isEmpty())  folder = qApp->applicationDirPath();
    if(uePrjName.isEmpty()) uePrjName = qApp->applicationName();

     QFileInfo fi (tr("%1/Config/Windows/WindowsEngine.ini").arg(folder) );
      if(!tootMkFolderPath(fi .absolutePath())) return;

      QStringList confFileLs;
      confFileLs << "WindowsEngine.ini"
      << "WindowsGame.ini"
      << "WindowsInput.ini"
      << "WindowsScalability.ini"
      ;

       QStringList confFileContentLs;
       confFileContentLs << ini_WindowsEngine << ini_WindowsGame << ini_WindowsInput << ini_WindowsScalability  ;

      for (int i = 0 ; i < confFileLs.size() ; i ++) {
          QString fn = tr("%1/%2").arg(fi.absolutePath()).arg(confFileLs.at(i));
         // qDebug() << fn;

          QFile f(fn);
          if(f.open(QIODevice::WriteOnly)){
              f.write(confFileContentLs.at(i).toUtf8());
              appendLog(tr("Generated   : %1  successful....").arg(fn));
          }else{
              appendLog(  tr(" !! Open %1  Error : %2").arg(fn).arg(f.errorString()) );
          }
      }
}

void TMainWnd::genMacIcon()
{

    if(!isImgPathnameOK()){
        return;
       }

        QString folder =  UEProjectFolderLE->text();
        if(folder.isEmpty())  folder = qApp->applicationDirPath();
        if(uePrjName.isEmpty()) uePrjName = qApp->applicationName();

        QImage img(imgPathname  );

        if(img.isNull()){
            appendLog(  tr( "!! Image invalid.... : %1" ).arg(   imgPathname ) );
            return;
        }

        quint16 maxIconSz = 1024;
        QString tmpIconName = tr("MacIcon%1.png");

        img =   img.scaled(maxIconSz,maxIconSz , Qt::KeepAspectRatio , Qt::SmoothTransformation);
        QImage tmpImg = img.convertedTo(QImage::Format_RGBA8888);

        QString tmpStr = QString(tmpIconName).arg(maxIconSz);
        QFileInfo fi (tr("%1/Build/Mac/Resources/Assets.xcassets/AppIcon.appiconset/%2").arg(folder).arg(tmpStr) );
        if(!tootMkFolderPath(fi .absolutePath())) {
            return;
        }

        for( ; maxIconSz >= 16 ; maxIconSz /= 2 ){
            tmpStr = QString(tmpIconName).arg(maxIconSz);
            QFileInfo fi2 (tr("%1/%2").arg(fi.absolutePath()).arg(tmpStr));

            appendLog(  tr( "....Save to : %1" ).arg(    fi2.absoluteFilePath() ) );
            tmpImg.scaled(maxIconSz, maxIconSz , Qt::KeepAspectRatio , Qt::SmoothTransformation) .save(fi2.absoluteFilePath() , "png");
        }



        static const QString iconJson = R"(
{
  "images" : [
    {
      "size" : "16x16",
      "idiom" : "mac",
      "filename" : "MacIcon16.png",
      "scale" : "1x"
    },
    {
      "size" : "16x16",
      "idiom" : "mac",
      "filename" : "MacIcon32.png",
      "scale" : "2x"
    },
    {
      "size" : "32x32",
      "idiom" : "mac",
      "filename" : "MacIcon32.png",
      "scale" : "1x"
    },
    {
      "size" : "32x32",
      "idiom" : "mac",
      "filename" : "MacIcon64.png",
      "scale" : "2x"
    },
    {
      "size" : "128x128",
      "idiom" : "mac",
      "filename" : "MacIcon128.png",
      "scale" : "1x"
    },
    {
      "size" : "128x128",
      "idiom" : "mac",
      "filename" : "MacIcon256.png",
      "scale" : "2x"
    },
    {
      "size" : "256x256",
      "idiom" : "mac",
      "filename" : "MacIcon256.png",
      "scale" : "1x"
    },
    {
      "size" : "256x256",
      "idiom" : "mac",
      "filename" : "MacIcon512.png",
      "scale" : "2x"
    },
    {
      "size" : "512x512",
      "idiom" : "mac",
      "filename" : "MacIcon512.png",
      "scale" : "1x"
    },
    {
      "size" : "512x512",
      "idiom" : "mac",
      "filename" : "MacIcon1024.png",
      "scale" : "2x"
    }
  ],
  "info" : {
    "version" : 1,
    "author" : "xcode"
  }
}
        )";

        static const QString assetJson = R"(
    {
      "info" : {
        "version" : 1,
        "author" : "xcode"
      }
    }
        )";

             QFileInfo fi3 (tr("%1/Contents.json").arg(fi.absolutePath()) );

            QFile f3(fi3.absoluteFilePath());
            if(f3.open(QIODevice::WriteOnly)){
              f3.write(iconJson.toUtf8());
            }
            appendLog(  tr( "....Save to : %1" ).arg(    fi3.absoluteFilePath() ) );

            QDir dir(fi3.absolutePath());
            dir.cdUp();
             QFileInfo fi4 (tr("%1/Contents.json").arg(dir.absolutePath()) );
            // qDebug() << fi4.absoluteFilePath();
             QFile f4(fi4.absoluteFilePath());
            if(f4.open(QIODevice::WriteOnly)){
              f4.write(assetJson.toUtf8());
            }
            appendLog(  tr( "....Save to : %1" ).arg(    fi4.absoluteFilePath() ) );






}

void TMainWnd::genMacConf()
{
 QString folder =  UEProjectFolderLE->text();
    if(folder.isEmpty())  folder = qApp->applicationDirPath();
    if(uePrjName.isEmpty()) uePrjName = qApp->applicationName();

     QFileInfo fi (tr("%1/Config/Mac/MacEngine.ini").arg(folder) );
      if(!tootMkFolderPath(fi .absolutePath())) return;

      QStringList confFileLs;
      confFileLs << "MacEngine.ini"
      << "MacGame.ini"
      << "MacInput.ini"
      << "MacScalability.ini"
      ;

       QStringList confFileContentLs;
       confFileContentLs << ini_MacEngine << ini_MacGame << ini_MacInput << ini_MacScalability  ;

      for (int i = 0 ; i < confFileLs.size() ; i ++) {
          QString fn = tr("%1/%2").arg(fi.absolutePath()).arg(confFileLs.at(i));
         // qDebug() << fn;

          QFile f(fn);
          if(f.open(QIODevice::WriteOnly)){
              f.write(confFileContentLs.at(i).toUtf8());
              appendLog(tr("Generated   : %1  successful....").arg(fn));
          }else{
              appendLog(  tr(" !! Open %1  Error : %2").arg(fn).arg(f.errorString()) );
          }
      }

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
         img =   img.scaled(imgSzLs.at(0),imgSzLs.at(0) , Qt::KeepAspectRatio , Qt::SmoothTransformation);
        QImage tmpImg = img.convertedTo(QImage::Format_RGBA8888);

        for(int i = 0 ; i < iconNameLs.size() ; i ++){
           QFileInfo fi (tr("%1/Build/Android/res/%2/icon.png").arg(folder).arg(iconNameLs.at(i)));
          if(!tootMkFolderPath(fi .absolutePath())) {
             return;
          }

          if(iconNameLs.at(i) == QString("drawable")){
                  drawableFolder = fi .absolutePath();
          }

            appendLog(  tr( "....Save to : %1" ).arg(    fi.absoluteFilePath() ) );
            tmpImg.scaled(imgSzLs.at(i),imgSzLs.at(i) , Qt::KeepAspectRatio , Qt::SmoothTransformation) .save(fi.absoluteFilePath() , "png");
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
 QString folder =  UEProjectFolderLE->text();
    if(folder.isEmpty())  folder = qApp->applicationDirPath();
    if(uePrjName.isEmpty()) uePrjName = qApp->applicationName();

     QFileInfo fi (tr("%1/Config/Android/AndroidEngine.ini").arg(folder) );
      if(!tootMkFolderPath(fi .absolutePath())) return;

      QStringList confFileLs;
      confFileLs << "AndroidEngine.ini"
      << "AndroidGame.ini"
      << "AndroidInput.ini"
      << "AndroidScalability.ini"
      ;

       QStringList confFileContentLs;
       confFileContentLs << ini_AndroidEngine << ini_AndroidGame << ini_AndroidInput << ini_AndroidScalability  ;

      for (int i = 0 ; i < confFileLs.size() ; i ++) {
          QString fn = tr("%1/%2").arg(fi.absolutePath()).arg(confFileLs.at(i));
         // qDebug() << fn;

          QFile f(fn);
          if(f.open(QIODevice::WriteOnly)){
              f.write(confFileContentLs.at(i).toUtf8());
              appendLog(tr("Generated   : %1  successful....").arg(fn));
          }else{
              appendLog(  tr(" !! Open %1  Error : %2").arg(fn).arg(f.errorString()) );
          }
      }
}

void TMainWnd::genIOSIcon()
{

 if(!isImgPathnameOK()){
     return;
    }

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
     QString folder =  UEProjectFolderLE->text();
     if(folder.isEmpty())  folder = qApp->applicationDirPath();
     if(uePrjName.isEmpty()) uePrjName = qApp->applicationName();

     QImage img(imgPathname  );

     if(img.isNull()){
         appendLog(  tr( "!! Image invalid.... : %1" ).arg(   imgPathname ) );
         return;
     }
     img =   img.scaled(imgSzLs.at(0),imgSzLs.at(0) , Qt::KeepAspectRatio , Qt::SmoothTransformation);
     QImage tmpImg = img.convertedTo(QImage::Format_RGBA8888);

     QFileInfo fi (tr("%1/Build/IOS/Resources/Assets.xcassets/AppIcon.appiconset/%2").arg(folder).arg(iconNameLs.at(0)));
     if(!tootMkFolderPath(fi .absolutePath())) {
         return;
     }

     for(int i = 0 ; i < iconNameLs.size() ; i ++){
         QFileInfo fi2 (tr("%1/%2").arg(fi.absolutePath()).arg(iconNameLs.at(i)));

         appendLog(  tr( "....Save to : %1" ).arg(    fi2.absoluteFilePath() ) );
         tmpImg.scaled(imgSzLs.at(i),imgSzLs.at(i) , Qt::KeepAspectRatio , Qt::SmoothTransformation) .save(fi2.absoluteFilePath() , "png");
     }


    static const QString iconJson = R"(
{
  "images" : [
    {
      "size" : "60x60",
      "idiom" : "iphone",
      "filename" : "IPhoneIcon60@2x.png",
      "scale" : "2x"
    },
    {
      "size" : "76x76",
      "idiom" : "ipad",
      "filename" : "IPadIcon76@2x.png",
      "scale" : "2x"
    },
    {
      "size" : "83.5x83.5",
      "idiom" : "ipad",
      "filename" : "IPadIcon83.5@2x.png",
      "scale" : "2x"
    },
    {
      "size" : "1024x1024",
      "idiom" : "ios-marketing",
      "filename" : "Icon1024.png",
      "scale" : "1x"
    }
  ],
  "info" : {
    "version" : 1,
    "author" : "xcode"
  }
}
    )";

    static const QString assetJson = R"(
{
  "info" : {
    "version" : 1,
    "author" : "xcode"
  }
}
    )";

         QFileInfo fi3 (tr("%1/Contents.json").arg(fi.absolutePath()) );

        QFile f3(fi3.absoluteFilePath());
        if(f3.open(QIODevice::WriteOnly)){
          f3.write(iconJson.toUtf8());
        }
        appendLog(  tr( "....Save to : %1" ).arg(    fi3.absoluteFilePath() ) );

        QDir dir(fi3.absolutePath());
        dir.cdUp();
         QFileInfo fi4 (tr("%1/Contents.json").arg(dir.absolutePath()) );
        // qDebug() << fi4.absoluteFilePath();
         QFile f4(fi4.absoluteFilePath());
        if(f4.open(QIODevice::WriteOnly)){
          f4.write(assetJson.toUtf8());
        }
        appendLog(  tr( "....Save to : %1" ).arg(    fi4.absoluteFilePath() ) );


}

void TMainWnd::copyIOSIconsToUEsrcFolder()
{
    QFileInfo fi(tr("%1/UnrealEngine/Engine/Build/IOS/Resources/Assets.xcassets/AppIcon.appiconset/Icon1024.png").arg(QDir::homePath()));
    if(!fi.exists()){
        appendLog(  tr( "!!!!  %1 dosen't exist, abort...." ).arg(    fi.absoluteFilePath() ) );
        return;
    }

    QString folder =  UEProjectFolderLE->text();
    if(folder.isEmpty())  folder = qApp->applicationDirPath();
    if(uePrjName.isEmpty()) uePrjName = qApp->applicationName();

      QFileInfo fi2 (tr("%1/Build/IOS/Resources/Assets.xcassets/AppIcon.appiconset/Icon1024.png").arg(folder) );
      if(!fi2.exists()){
          appendLog(  tr( "!!!!  %1 dosen't exist, abort...." ).arg(    fi2.absoluteFilePath() ) );
          return;
      }


       appendLog( "-----------========== Copy Icons to UE Installl Root Folder for iOS Platform ===========--------------" );


      QStringList iconNameLs;
      iconNameLs << "Icon1024.png"
                 << "IPadIcon83.5@2x.png"
                 << "IPadIcon76@2x.png"
                 << "IPhoneIcon60@2x.png"
                    ;

    for(const QString& str : iconNameLs)
    {
        QString cmdStr = tr("cp -f %1/%2  %3/").arg(fi2.absolutePath()).arg(str) .arg(fi.absolutePath()) ;

        appendLog(  tr( "Run cmd : %1 ...." ).arg(    cmdStr) );
        system(cmdStr.toLocal8Bit().constData());
    }


}

void TMainWnd::updUProjectPathname(const QString &p )
{
qDebug() << p;
            uePrjName = uePrjNameFromFolder(p);

        //
         appendLog("-------------======================--------------------");
        appendLog(tr("UE Project folder : %1").arg(p));
        appendLog(tr("UE Project name   : %1").arg(uePrjName));
        UEProjectFolderLE->setText(p);
}

void TMainWnd::genIOSConf()
{
 QString folder =  UEProjectFolderLE->text();
    if(folder.isEmpty())  folder = qApp->applicationDirPath();
    if(uePrjName.isEmpty()) uePrjName = qApp->applicationName();

     QFileInfo fi (tr("%1/Config/IOS/IOSEngine.ini").arg(folder) );
      if(!tootMkFolderPath(fi .absolutePath())) return;

      QStringList confFileLs;
      confFileLs << "IOSEngine.ini"
      << "IOSGame.ini"
      << "IOSInput.ini"
      << "IOSScalability.ini"
      ;

       QStringList confFileContentLs;
       confFileContentLs << ini_IOSEngine << ini_IOSGame << ini_IOSInput << ini_IOSScalability  ;

      for (int i = 0 ; i < confFileLs.size() ; i ++) {
          QString fn = tr("%1/%2").arg(fi.absolutePath()).arg(confFileLs.at(i));
         // qDebug() << fn;

          QFile f(fn);
          if(f.open(QIODevice::WriteOnly)){
              f.write(confFileContentLs.at(i).toUtf8());
              appendLog(tr("Generated   : %1  successful....").arg(fn));
          }else{
              appendLog(  tr(" !! Open %1  Error : %2").arg(fn).arg(f.errorString()) );
          }
      }

}

void TMainWnd::genIconForAllPlatforms()
{
     if(!isImgPathnameOK()){
         return;
        }
    genWin64Icon();
    genMacIcon();
    genAndroidIcon();
    genIOSIcon();
}

void TMainWnd::genConfForAllPlatforms()
{
    genWin64Conf();
    genMacConf();
    genAndroidConf();
    genIOSConf();

}

void TMainWnd::genPrjSplashBmp()
{
    if(!isImgPathnameOK()){
         return;
        }

    QFileInfo bmpFi (QString("%1/Content/Splash/EdSplash.bmp").arg(UEProjectFolderLE->text()) );
    if(bmpFi.exists()) {
        appendLog(tr(" Splash bmp exist....Generation Aborted.... %1").arg(bmpFi.absoluteFilePath()));
        return;
    }

      QDir tmpDir ;
      QString path  = bmpFi.absolutePath();
    if( tmpDir.mkpath(path) ){
        appendLog(tr("Make dir from path : %1  successful....").arg(path));

    }else{
        appendLog(tr("Make dir from path : %1  Error....").arg(path));
    }

    QImage img  (720, 400, QImage::Format_ARGB32_Premultiplied);

    img.fill(Qt::black);

    QImage iconImg(imgPathname);
    iconImg.scaledToHeight(320, Qt::SmoothTransformation);

    QPainter p(&img);
    p.drawImage((720 - iconImg.width()) / 2, (400 - iconImg.height()) / 2 , iconImg);
    img.save(bmpFi.absoluteFilePath() , "bmp");

     appendLog(tr("Generate Splash Bmp image successful.... %1").arg(bmpFi.absoluteFilePath()));
}



void TMainWnd::dragEnterEvent(QDragEnterEvent *event)
{
   if( event->mimeData()->hasUrls() ){
    event->acceptProposedAction();
    }else{
     event->ignore();
    }

}

void TMainWnd::dropEvent(QDropEvent *event)
{
    if(event->mimeData()->hasUrls()){
        for (const QUrl& u : event->mimeData()->urls()) {
            if(u.isLocalFile()){
            const QString pathname = u.toLocalFile();
            if(pathname.toLower().endsWith(   QString(".uproject")) ){
            QFileInfo f(pathname);
            updUProjectPathname( f.absolutePath());
            }else if(pathname.toLower().endsWith(QString(".jpg")) ||
            pathname.toLower().endsWith(QString(".bmp")) ||
            pathname.toLower().endsWith(QString(".png"))
            ){
             imgPathname = pathname;
              //qDebug() << imgPathname;
              QTimer::singleShot(0,this, SLOT(onOpenImgae()));
              break;
              }
            }
        }

    }
}

void TMainWnd::appendLog(const QString &txt)
{
    emit appendLogToTE( tr("%1 >>:  %2").arg(QTime::currentTime().toString()).arg(  txt) );
}





