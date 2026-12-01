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



#include "TWin64Readme.h"
#include <QtWidgets>

TWin64Readme::TWin64Readme(QWidget *parent)
    : QWidget{parent}
{

    initData();
    SetupUI();

    setWindowTitle(tr("Window_64 Readme...."));
   resize(1200, 800);
}

const QString &TWin64Readme::fetchRcFileContent()
{
    return win64RcTE->toPlainText();
}

static QString rcFilepath(const QString &uePrjPath, const QString &prjName){

    return QString("%1/Source/%2/Resources/Windows/%2.rc").arg(uePrjPath).arg(prjName);
}

void TWin64Readme::updateRcFileContent(const QString &uePrjPath, const QString &prjName)
{

    uePrjName = prjName;
    QFileInfo finfo(rcFilepath(uePrjPath, prjName));

  //  qDebug() << finfo.absoluteFilePath();


    emit logMsg( tr("%1   %2  Exist....").arg(finfo.absoluteFilePath()).arg(finfo.exists() ? "" : "NOT") );
    if(finfo.exists()){
        QFile f(finfo.absoluteFilePath());
        if(f.open(QIODevice::ReadOnly)){
                win64RcTE->setText(f.readAll());

                rcInfoLb->setText(tr("rc content from %1").arg(finfo.absoluteFilePath() ) );
         }else{
             emit logMsg( tr(" !! Open %1  Error : %2").arg(finfo.absoluteFilePath()).arg(f.errorString()) );
         }

    }else{
        win64RcTE->setText(QString(rcFileContentFromEPIC).arg(prjName));
        rcInfoLb->setText(tr("rc content from EPIC template : (EngineRoot)\Engine\Source\Programs\BuildPatchTool\Resources\Windows\BuildPatchTool.rc") );
    }
}

void TWin64Readme::initData()
{
    rcFileContentFromEPIC = R"(
// Copyright Epic Games, Inc. All Rights Reserved.

#define APSTUDIO_READONLY_SYMBOLS

#include <windows.h>
#include "../Source/Programs/BuildPatchTool/Public/BuildPatchToolVersion.h"
#include "../Source/Runtime/Launch/Resources/Version.h"
#include "Runtime/Launch/Resources/Windows/resource.h"

#undef APSTUDIO_READONLY_SYMBOLS

#define PREPROCESSOR_TO_STRING(x) PREPROCESSOR_TO_STRING_INNER(x)
#define PREPROCESSOR_TO_STRING_INNER(x) #x

// BUILDPATCHTOOL_PRODUCT_VERSION_STRING is defined in BuildPatchToolVersion.h
// (included above) and shared with the C++ console banner so the .exe
// Properties "Product version" field and the runtime banner stay in sync.

#ifdef PROJECT_PRODUCT_NAME
#define BUILD_PROJECT_PRODUCT_NAME PREPROCESSOR_TO_STRING(PROJECT_PRODUCT_NAME)
#else
#define BUILD_PROJECT_PRODUCT_NAME PREPROCESSOR_TO_STRING(UE_APP_NAME)
#endif

// Override path for targets shipping under a different identity than UBT's .uproject autodetect.
#ifdef BPT_PRODUCT_IDENTIFIER_OVERRIDE
#define BUILD_PROJECT_PRODUCT_IDENTIFIER PREPROCESSOR_TO_STRING(BPT_PRODUCT_IDENTIFIER_OVERRIDE)
#elif defined(PROJECT_PRODUCT_IDENTIFIER)
#define BUILD_PROJECT_PRODUCT_IDENTIFIER PREPROCESSOR_TO_STRING(PROJECT_PRODUCT_IDENTIFIER)
#else
#define BUILD_PROJECT_PRODUCT_IDENTIFIER EPIC_PRODUCT_IDENTIFIER
#endif

// Override path for targets whose binary is renamed after build. UBT appends its
// ORIGINAL_FILE_NAME to the rc rsp after GlobalDefinitions, so a target can't override it directly.
#ifdef BPT_ORIGINAL_FILE_NAME_OVERRIDE
#define BUILD_ORIGINAL_FILE_NAME PREPROCESSOR_TO_STRING(BPT_ORIGINAL_FILE_NAME_OVERRIDE)
#else
#define BUILD_ORIGINAL_FILE_NAME PREPROCESSOR_TO_STRING(ORIGINAL_FILE_NAME)
#endif

/////////////////////////////////////////////////////////////////////////////
//
// Version
//

VS_VERSION_INFO VERSIONINFO
 FILEVERSION BUILDPATCHTOOL_MAJOR_VERSION, BUILDPATCHTOOL_MINOR_VERSION, BUILDPATCHTOOL_PATCH_VERSION, 0
 PRODUCTVERSION BUILDPATCHTOOL_MAJOR_VERSION, BUILDPATCHTOOL_MINOR_VERSION, BUILDPATCHTOOL_PATCH_VERSION, 0
 FILEFLAGSMASK 0x3fL
#ifdef _DEBUG
 FILEFLAGS 0x1L
#else
 FILEFLAGS 0x0L
#endif
 FILEOS 0x40004L
 FILETYPE 0x0L
 FILESUBTYPE 0x0L
BEGIN
    BLOCK "StringFileInfo"
    BEGIN
        BLOCK "040904b0"
        BEGIN
            VALUE "CompanyName", EPIC_COMPANY_NAME
            VALUE "LegalCopyright", EPIC_COPYRIGHT_STRING
            VALUE "ProductName", "Build Patch Tool"
            VALUE "ProductVersion", BUILDPATCHTOOL_PRODUCT_VERSION_STRING
            VALUE "FileDescription", BUILD_PROJECT_PRODUCT_NAME
            VALUE "InternalName", BUILD_PROJECT_PRODUCT_IDENTIFIER
            VALUE "OriginalFilename", BUILD_ORIGINAL_FILE_NAME
        END
    END
    BLOCK "VarFileInfo"
    BEGIN
        VALUE "Translation", 0x409, 1200
    END
END

/////////////////////////////////////////////////////////////////////////////
//
// Icon
//

// Icon with lowest ID value placed first to ensure application icon
// remains consistent on all systems.
IDICON_UE4Game          ICON                    "../../../../Build/Windows/%1.ico"


    )";

}

void TWin64Readme::SetupUI()
{
    QVBoxLayout* mainLO = new QVBoxLayout;

    QHBoxLayout *hLO1= new QHBoxLayout;


     rcInfoLb = new QLabel(tr("Select a UE project folder first...."));
     hLO1->addWidget(rcInfoLb);

     QPushButton* useEpicRcBtn = new QPushButton(tr("Use EPIC rc File"));
     connect(useEpicRcBtn, &QPushButton::clicked , [&](){
     if(uePrjName.isEmpty()) uePrjName  = qApp->applicationName();
     updateRcFileContent("",uePrjName);
     });
    hLO1->addWidget(useEpicRcBtn);


     mainLO->addLayout(hLO1);

     win64RcTE = new QTextEdit;

     mainLO->addWidget(win64RcTE);

    setLayout(mainLO);

}
