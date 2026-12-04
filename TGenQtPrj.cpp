/**************************************************************************
**   Copyright @ 2026 TOOTzoe.com
**   Special keywords: thor 12/04/2026 2026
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

#include "TMainWnd.h"

#include <QtWidgets>


#define FI_TO_SRC_LS(BASEDIR , FILS , STRLS )    for(auto tmpFi : FILS){   STRLS << BASEDIR.relativeFilePath(tmpFi .absoluteFilePath());  }

static void recursiveSubDir(const QDir &baseDir, const QString& dirPath, QStringList &cppSrcFilesLs , QStringList &cppHeaderFilesLs , QStringList &otherFilesLs);
static QString findPluginFolder(const QString& modulePathname);

static const QString qtProCommon = R"(

# TOOTzoe @ 2026-12-04

#TEMPLATE = app
CONFIG += console
CONFIG -= app_bundle
CONFIG -= qt

%1


#
# this is true during development with unreal-editor...

DEFINES += "WITH_EDITORONLY_DATA=1"

## this project only
DEFINES += PLATFORM_ANDROID
##

# we should follow UE project struct to include files, start from prj.Build.cs folder
#
#  The Thirdparty libs
#
include(defs.pri)
include(inc.pri)
#
## this project only
## INCLUDEPATH += $$UESRCROOT/Runtime/Renderer/Private
PLUGINSROOT = ../Plugins


%2


%3

)";


void TMainWnd::genQtPrj()
{
    if(uePrjName.isEmpty()) {
        appendLog(tr("Please select an UE project first...."));
        return;
    }

    QFileInfo fi(QString("%1/Source").arg(UEProjectFolderLE->text()));

    const QString sourceFolder = fi.absoluteFilePath();

    if( !fi.exists()){
        appendLog(tr("%1  Is not a c++ project....").arg(UEProjectFolderLE->text()));
        return;
    }

    QDir dir0(sourceFolder);
    QStringList csLs =  dir0.entryList({"*.Target.cs"}  , QDir::Files   ) ;

    QString uePrimaryModuleName ;
    for (auto str : csLs){
        if(str.endsWith(QLatin1String("Editor.Target.cs"))) continue;
        uePrimaryModuleName = str.replace(".Target.cs","");
        break;
    }

    qDebug() << uePrimaryModuleName;


    QStringList cppSrcFilesLs;
    QStringList cppHeaderFilesLs;
    QStringList otherFilesLs;

     recursiveSubDir(dir0, sourceFolder, cppSrcFilesLs , cppHeaderFilesLs , otherFilesLs);

     QStringList sourceModulesLS ;
     for(auto ss : otherFilesLs){
        if(ss.endsWith(".Build.cs")){
        sourceModulesLS << ss;
        }
     }

    //Config folder
    QString ConfigPath = QString("%1/../Config").arg(sourceFolder);
     recursiveSubDir(dir0, ConfigPath, cppSrcFilesLs , cppHeaderFilesLs , otherFilesLs);
    // Plugins folder
    QString pluginsPath = QString("%1/../Plugins").arg(sourceFolder);
    recursiveSubDir(dir0, pluginsPath, cppSrcFilesLs , cppHeaderFilesLs , otherFilesLs);
    // Platforms folder
    QString PlatformsPath = QString("%1/../Platforms").arg(sourceFolder);
     recursiveSubDir(dir0, PlatformsPath, cppSrcFilesLs , cppHeaderFilesLs , otherFilesLs);

    QStringList pluginModulesLS ;
     for(auto ss : otherFilesLs){
        if( ss.startsWith("../Plugins") && ss.endsWith(".Build.cs")){
          pluginModulesLS << ss;
        }
     }
     // QStringList pluginPathnameLS ;
     // for(auto ss : otherFilesLs){
     //     if( ss.endsWith(".uplugin")){
     //         pluginPathnameLS << ss;
     //     }
     // }

     // qDebug() << cppSrcFilesLs.join(QString("\\\n"));
      //qDebug() << cppHeaderFilesLs;
    // qDebug() << otherFilesLs.join(QString(" \\\r\n"));

    cppSrcFilesLs.prepend(QString("SOURCES +="));
    cppHeaderFilesLs.prepend(QString("HEADERS +="));
    otherFilesLs.prepend(QString("DISTFILES +="));


    qDebug() << "sourceModulesLS : " << sourceModulesLS;
    qDebug() << "pluginModulesLS : " << pluginModulesLS;

    QString UEModulesStr ;


    static const QStringList incFolders = {"" , "Public" , "Private" , "Classes"};
    static const QString defStr = QString("DEFINES += \"%1_API=__declspec(dllexport)\"\r\n");

    int mNum = 1;
    for(auto mn : sourceModulesLS){
        QFileInfo mnInfo(QString("%1/%2").arg(sourceFolder).arg(mn));

        qDebug() << mnInfo.baseName();
        UEModulesStr.append(QString("\r\n## Module %1\r\n").arg(mNum));
        UEModulesStr.append(QString(defStr ).arg(mnInfo.baseName().toUpper()) );
        UEModulesStr.append(QString("INCLUDEPATH += ../Intermediate/Build/Win64/UnrealEditor/Inc/%1/UHT\r\n" ).arg(mnInfo.baseName() ) );

        for(auto tmpInc : incFolders){
            QString incc =  dir0.relativeFilePath(QString("%1/%2").arg(mnInfo.absolutePath()).arg(tmpInc));
            if(incc.endsWith("/")) incc.chop(1);
            UEModulesStr.append(QString("INCLUDEPATH += %1\r\n" ).arg( incc   ) );
        }
        UEModulesStr.append(QString("## Module %1 end \r\n\r\n").arg(mNum++));

    }


    QString UEPluginModulesStr ;
    mNum = 1;
    for(auto mn : pluginModulesLS){
        QFileInfo mnInfo(QString("%1/%2").arg(sourceFolder).arg(mn));
        QString pluginFolder = findPluginFolder(mnInfo.absoluteFilePath());

        qDebug() << mnInfo.baseName();
        UEPluginModulesStr.append(QString("\r\n## Plugin Module %1\r\n").arg(mNum));
     UEPluginModulesStr.append(QString(defStr ).arg(mnInfo.baseName().toUpper()) );
        UEPluginModulesStr.append(QString("INCLUDEPATH += %1/Intermediate/Build/Win64/UnrealEditor/Inc/%2/UHT\r\n" )
        .arg(dir0.relativeFilePath( pluginFolder ))
        .arg(mnInfo.baseName() ) );

        for(auto tmpInc : incFolders){
            QString incc =  dir0.relativeFilePath(QString("%1/%2").arg(mnInfo.absolutePath()).arg(tmpInc));
            if(incc.endsWith("/")) incc.chop(1);
            UEPluginModulesStr.append(QString("INCLUDEPATH += %1\r\n" ).arg( incc   ) );
        }

        UEPluginModulesStr.append(QString("## Plugin Module %1 end \r\n\r\n").arg(mNum++));

    }


    QString allScanedPrjFiles  ;
    allScanedPrjFiles.append("\r\n\r\n");
    allScanedPrjFiles.append(cppHeaderFilesLs.join(QString(" \\\r\n")));
            allScanedPrjFiles.append("\r\n\r\n");
    allScanedPrjFiles.append(cppSrcFilesLs.join(QString(" \\\r\n")));
            allScanedPrjFiles.append("\r\n\r\n");
    allScanedPrjFiles.append(otherFilesLs.join(QString(" \\\r\n")));

    QString proFileCnt = QString(qtProCommon).arg(UEModulesStr).arg(UEPluginModulesStr).arg(allScanedPrjFiles);

   //  QByteArray ba;
   //  QBuffer buff(&ba);

   //  if(buff.open(QIODevice::WriteOnly)){
   //  // QDataStream ds(&buff);
   // const QByteArray nnline = QString("\r\n\r\n").toUtf8();
   // buff.write((cppHeaderFilesLs.join(QString(" \\\r\n")).toUtf8()));
   // buff.write(nnline );
   // buff.write((cppSrcFilesLs.join(QString(" \\\r\n")).toUtf8()));
   //  buff.write(nnline );
   // buff.write(otherFilesLs.join(QString(" \\\r\n")).toUtf8());
   // buff.write(nnline );

   //    buff.close();
   //  }

    QString proFilepath = QString("%1/%2.pro").arg(fi.absoluteFilePath()).arg(uePrjName);
   // QString proFilepath = QString("%1/%2.pro").arg("D:/workprj/uePrj/UETopDown/Source").arg(uePrjName);
    QFile f(proFilepath);
    if(f.open(QIODevice::WriteOnly))
        {
           f.write(proFileCnt.toUtf8());
        }

         appendLog(tr("Qt Pro file generated successful : %1").arg(proFilepath));
}

static void recursiveSubDir(const QDir& baseDir, const QString& dirPath, QStringList& cppSrcFilesLs , QStringList& cppHeaderFilesLs , QStringList& otherFilesLs)
{
    static const  QStringList ignoreDirLs = { "Binaries" , "DerivedDataCache" , "Intermediate" , "Content" , "Resources"};
    static const  QStringList cppFileExt = { "*.cpp"  };
    static const  QStringList headerFileExt = { "*.h" , "*.inc"  };
    static const  QStringList otherFileExt = {  "*.Build.cs" , "*.Target.cs" , "*.xml" , "*.ini" , "*.uplugin" };

    QDir tmpDir(dirPath);
    QFileInfoList currFiles = tmpDir.entryInfoList(cppFileExt  , QDir::Files);
     FI_TO_SRC_LS(baseDir , currFiles, cppSrcFilesLs);
       currFiles = tmpDir.entryInfoList(headerFileExt , QDir::Files );
     FI_TO_SRC_LS(baseDir ,currFiles, cppHeaderFilesLs);
      currFiles = tmpDir.entryInfoList(otherFileExt,   QDir::Files );
     FI_TO_SRC_LS(baseDir ,currFiles, otherFilesLs);


    QFileInfoList dirLS = tmpDir.entryInfoList(QDir::Dirs |  QDir::NoDotAndDotDot);
    for(auto ddir  : dirLS){
        if(ignoreDirLs.contains(ddir.baseName())) {
           // qDebug() << "skip folder : " << ddir.baseName() ;
            continue;
        };
         recursiveSubDir(baseDir,  ddir.absoluteFilePath(), cppSrcFilesLs , cppHeaderFilesLs , otherFilesLs);
    }
}


static QString findPluginFolder(const QString& modulePathname)
{
    QDir dir(modulePathname);
    while (dir.cdUp()) {
        QStringList files = dir.entryList(QStringList() << "*.uplugin" , QDir::Files);
        qDebug() << dir.absolutePath();
        if(!files.isEmpty()) break;
    }

    return dir.absolutePath();

}