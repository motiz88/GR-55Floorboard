/****************************************************************************
**
** Copyright (C) 2007~2021 Colin Willcocks.
** All rights reserved.
** This file is part of "SY-1000 FloorBoard".
**
** This program is free software; you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation; either version 2 of the License, or
** (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License along
** with this program; if not, write to the Free Software Foundation, Inc.,
** 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA. 
**
****************************************************************************/

#include <QFileInfo>
#include <QFile>
#include <QDir>
#include <QRegularExpression>
#include "SysxIO.h"
#include "sysxWriter.h"
#include "Preferences.h"
#include "initPatchListMenu.h"

initPatchListMenu::initPatchListMenu(QRect geometry, QWidget *parent)
    : QWidget(parent)
{
    this->available = false;
    setInitPatchComboBox(geometry);
    this->initPatchComboBox->setCurrentIndex(0);
    this->initPatchComboBox->setCurrentText("[Quick load patches]");
    this->previousIndex = "[Quick load patches]";
}

QDir initPatchListMenu::getInitPatchDir()
{
    Preferences *preferences = Preferences::Instance();
    QRegularExpression types = QRegularExpression("$(/)");
    QDir preferencesDir = QDir(preferences->getPreferences("General", "Files", "dir").remove(types));
    QString initPatchesDirName = "saved_patches";
    QString symlinkExstention;

#ifdef Q_OS_UNIX
    symlinkExstention = "";
#endif

#ifdef Q_OS_WIN
    symlinkExstention = ".lnk";
#endif

    QDir initPatchesDir; /* The "init_patches" directory. */
    if ( QFileInfo( preferencesDir, initPatchesDirName + symlinkExstention ).exists() &&
         QFileInfo( preferencesDir, initPatchesDirName + symlinkExstention ).canonicalPath() ==
         QFileInfo( preferencesDir, initPatchesDirName + symlinkExstention ).symLinkTarget() )
    {	/* If the "Init Pathces" directory is a symlink and lives in the user sellected patch directory. */
        initPatchesDir.setPath(QFileInfo( preferencesDir, initPatchesDirName + symlinkExstention ).symLinkTarget());
    }
    else if ( QFileInfo( preferencesDir, initPatchesDirName ).exists() )
    {	/* If the "Init Pathces" directory lives in the user sellected patch directory. */
        initPatchesDir.setPath(QFileInfo( preferencesDir, initPatchesDirName ).absoluteFilePath() );
    }
    else if ( QFileInfo::exists(initPatchesDirName))
    {	/* If the "Init Pathces" directory lives in the application directory. */
        initPatchesDir.setPath(QFileInfo( initPatchesDirName ).absoluteFilePath());
        if( QFileInfo( preferencesDir, initPatchesDirName ).absolutePath() != initPatchesDir.absolutePath() &&
                preferencesDir.exists() )
        {	/* Add a symlink to the user selected patch directory (if it is set and exists). */
            QString symlinkPath = QFileInfo( preferencesDir, initPatchesDirName + symlinkExstention ).absoluteFilePath();
            QFile::link(initPatchesDir.absolutePath(), symlinkPath);
        };
    };
    return initPatchesDir;
}

void initPatchListMenu::setInitPatchComboBox(QRect geometry)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);
    
    this->initPatchComboBox = new QComboBox(this);
    this->available = true;
    this->initPatchComboBox->setObjectName("smallcombo");
    QFont Sfont( "Arial", 8*ratio, QFont::Normal);
    this->initPatchComboBox->setFont(Sfont);
    initPatchComboBox->view()->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    updateCombo();

    initPatchComboBox->setGeometry(geometry);
    initPatchComboBox->setEditable(false);
    initPatchComboBox->setFrame(false);

    QObject::connect(initPatchComboBox, SIGNAL(activated(int)),
                     this, SLOT(loadInitPatch(int)));

    QObject::connect(this, SIGNAL(updateSignal()),
                     this->parent()->parent(), SIGNAL(updateSignal()));

    SysxIO *sysxIO = SysxIO::Instance();
    QObject::connect(sysxIO, SIGNAL(updateSignal()), this, SLOT(updateCombo()));

    QString mode = "[Bass Mode]";
    int mode_check = sysxIO->getSourceValue("Structure", "00", "00", "00");     //check for guitar mode
    if(mode_check < 1)
    {
        mode = "[Guitar Mode]";
    };

    initPatchComboBox->setCurrentIndex(initPatchComboBox->findText(mode, Qt::MatchStartsWith));
}


void initPatchListMenu::updateCombo()
{
    this->initPatchComboBox->clear();
    this->initPatches.clear();
    initPatchComboBox->addItem(tr("[ Quick load patches ]"));
    QDir initPatchesDir = getInitPatchDir();
    QStringList filters;
    filters << "*.mid" << "*.syx" << "*.g5l";
    QDir::Filters df = QDir::AllDirs | QDir::NoDotAndDotDot;
    QDirIterator::IteratorFlag dff = QDirIterator::Subdirectories;
    QString root = initPatchesDir.filePath("");
    //std::string sr = root.toStdString();
    //std::cerr << sr << std::endl;
    QDirIterator it(root, df, dff);
    int x=0;

    while(it.hasNext() && x<20)
    {
        QString lt = it.next();
        QString prefix = "[" + lt.mid(lt.lastIndexOf("/")+1, 20).trimmed() + "] ";
        QStringList initPatchesList = QDir(lt).entryList(filters);
        int itemcount;
        for(itemcount=0; itemcount<initPatchesList.size(); itemcount++)
        {	/* Filling the combobox with the patches. */
            QString path = QDir(lt).absolutePath().append("/").append(initPatchesList.at(itemcount));
            this->initPatches.append(path);
            QString item = initPatchesList.at(itemcount);	// Start formatting the item name.
            QRegularExpression types = QRegularExpression(".{1}(mid|syx|g5l)");
            item.remove(types);
            item.prepend(prefix);
            initPatchComboBox->addItem(item);				// Finished formatting the item name.
        };
        x++;
    };
    initPatchComboBox->setMaxVisibleItems(initPatches.count()+1);
    initPatchComboBox->setCurrentIndex(initPatchComboBox->findText(previousIndex, Qt::MatchExactly));
}

void initPatchListMenu::loadInitPatch(int index)
{
    previousIndex = initPatchComboBox->itemText(index);
    if(index > 0)
    {
        QString fileName = this->initPatches.at(index-1);
        if (!fileName.isEmpty())
        {
            sysxWriter file;
            file.setFile(fileName);
            if(file.readFile())
            {
                // DO SOMETHING AFTER READING THE FILE (UPDATE THE GUI)
                SysxIO *sysxIO = SysxIO::Instance();
                sysxIO->setFileSource("Structure", file.getFileSource());
                sysxIO->setFileName(tr("saved patch"));
                sysxIO->setSyncStatus(false);
                sysxIO->setDevice(false);
                sysxIO->history("clear");
                sysxIO->patchHistory.clear();

                QByteArray out;

                for (QList< QList<QString> >::iterator dev = sysxIO->fileSource.hex.begin(); dev != sysxIO->fileSource.hex.end(); ++dev)
                {
                    QList<QString> data(*dev);
                    for (QList<QString>::iterator code = data.begin(); code != data.end(); ++code)
                    {
                        QString str(*code);
                        bool ok;
                        out.append(char(str.toInt(&ok, 16)));
                    };
                };
                sysxIO->patchHistory.append(out.toHex().toUpper());
                if(sysxIO->isConnected()) { sysxIO->writeToBuffer(); };
                emit updateSignal();
                updateCombo();
            };
        };
    };
}
