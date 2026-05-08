/****************************************************************************
**
** Copyright (C) 2007~2023 Colin Willcocks.
** Copyright (C) 2005~2007 Uco Mesdag.
** All rights reserved.
** This file is part of "GR-55 FloorBoard".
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

#include <QLayout>
#include <QMessageBox>
#include <QFile>
#include <QDataStream>
#include <QByteArray>
#include "bankTreeList.h"
#include "Preferences.h"
#include "MidiTable.h"
#include "SysxIO.h"
#include "globalVariables.h"
#include <QTimer>

// Platform-dependent sleep routines.
#ifdef Q_OS_WIN
#include <windows.h>
#define SLEEP( milliseconds ) Sleep( (DWORD) milliseconds )
#else // Unix variants
#include <unistd.h>
#define SLEEP( milliseconds ) usleep( (unsigned long) (milliseconds * 1000.0) )
#endif

bankTreeList::bankTreeList(QWidget *parent)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);

    QFont font( "Arial", 12*ratio, QFont::Bold);
    font.setStretch(90);
    QSize iSize(20*ratio,20*ratio);
    this->treeList = newTreeList();
    this->treeList->setObjectName("banklist");
    emit this->treeList->iconSizeChanged(iSize);
    this->treeList->setFont(font);

    QObject::connect(treeList, SIGNAL(itemExpanded(QTreeWidgetItem*)), this, SLOT(setOpenItems(QTreeWidgetItem*)));

    QObject::connect(treeList, SIGNAL(itemClicked(QTreeWidgetItem*, int)), this, SLOT(setItemClicked(QTreeWidgetItem*, int)));

    QObject::connect(treeList, SIGNAL(itemDoubleClicked(QTreeWidgetItem*, int)), this, SLOT(setItemDoubleClicked(QTreeWidgetItem*, int)));

    QObject::connect(this, SIGNAL(updateSignal()), this->parent(), SIGNAL(updateSignal()));

    this->treeListBass = newTreeList_Bass();
    this->treeListBass->setObjectName("banklist");
    this->treeListBass->setFont(font);

    QObject::connect(treeListBass, SIGNAL(itemExpanded(QTreeWidgetItem*)), this, SLOT(setOpenItems(QTreeWidgetItem*)));

    QObject::connect(treeListBass, SIGNAL(itemClicked(QTreeWidgetItem*, int)), this, SLOT(setItemClicked(QTreeWidgetItem*, int)));

    QObject::connect(treeListBass, SIGNAL(itemDoubleClicked(QTreeWidgetItem*, int)), this, SLOT(setItemDoubleClicked(QTreeWidgetItem*, int)));

    QObject::connect(this, SIGNAL(updateSignal()), this->parent(), SIGNAL(updateSignal()));

    QVBoxLayout *treeListLayout = new QVBoxLayout;
    treeListLayout->addWidget(treeList);
    treeListLayout->addWidget(treeListBass);
    treeListLayout->setContentsMargins(0,0,0,0);
    treeListLayout->setSpacing(0);
    setLayout(treeListLayout);

    SysxIO *sysxIO = SysxIO::Instance();
    QObject::connect(this, SIGNAL(setStatusSymbol(int)), sysxIO, SIGNAL(setStatusSymbol(int)));

    QObject::connect(this, SIGNAL(setStatusProgress(int)), sysxIO, SIGNAL(setStatusProgress(int)));

    QObject::connect(this, SIGNAL(setStatusMessage(QString)), sysxIO, SIGNAL(setStatusMessage(QString)));

    QObject::connect(sysxIO, SIGNAL(connectedSignal()), this, SLOT(connectedSignal()));

    QObject::connect(sysxIO, SIGNAL(updateNameSignal(QString, int, int)), this, SLOT(updateNameSignal(QString, int, int)));

    QObject::connect(sysxIO, SIGNAL(updateCurrent()), this, SLOT(updateCurrent()));

    QObject::connect(sysxIO, SIGNAL(updateTreePatch()), this, SLOT(updateTreePatch()));

    this->systemRequested=false;
}

void bankTreeList::updateSize(QRect newrect)
{
    this->setGeometry(newrect);
}

void bankTreeList::setClosedItems(QTreeWidgetItem *item)
{
    Q_UNUSED(item);
}

void bankTreeList::closeChildren(QTreeWidgetItem *item)
{
    Q_UNUSED(item);
}

void bankTreeList::setOpenItems(QTreeWidgetItem *item)
{
    Q_UNUSED(item);
}

QTreeWidget* bankTreeList::newTreeList()
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);

    QFont Tfont( "Arial", 13*ratio, QFont::Bold);
    Tfont.setUnderline(true);
    QFont Lfont( "Arial", 11*ratio, QFont::Normal);

    QTreeWidget *newTreeList = new QTreeWidget();
    newTreeList->setColumnCount(1);
    newTreeList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    newTreeList->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    newTreeList->header()->setFont(Lfont);

    QStringList headers;
    headers << QObject::tr("Select item to read from GR-55");
    newTreeList->setHeaderLabels(headers);

    user = new QTreeWidgetItem(newTreeList);
    user->setText(0, "USER");
    user->setFont(0, Tfont);
    user->setWhatsThis(0, tr("User Patches.<br>expand the USER Bank to view a section of Patches."));

    b=1;
    p=1;
    for (int c=1; c<=297; c++)
    {
        patch = new QTreeWidgetItem(user);
        if(p==3){Lfont.setUnderline(true);}else{Lfont.setUnderline(false);};
        patch->setFont(0, Lfont);
        QString bnum = QString::number(b, 10);
        if(bnum.size()<2){bnum.prepend("0");};
        QString pnum = QString::number(p, 10);
        p++;
        if(p>3){p=1; b++;};
        patch->setText(0, ("U " + bnum + ":" + pnum + " init patch"));
        patch->setWhatsThis(0, tr("User Patches.<br>a single mouse click will only change patch<br>a double mouse click will load the select patch from the GR-55."));
    };

    int x = 0;
    QList< QString > list;
    MidiTable *midiTable = MidiTable::Instance();
    Midi items;
    items = midiTable->getMidiMap("Tables", "00", "00", "1D", "00"); // read LEAD preset names list.
    for(int itemcount=0;itemcount<120;itemcount++ )
    {
        QString item = items.level.at(itemcount).desc;
        list.append(item);
    };
    lead = new QTreeWidgetItem(newTreeList);
    lead->setFont(0, Tfont);
    lead->setText(0, "LEAD");
    lead->setWhatsThis(0, tr("Preset Banks.<br>expand the Bank to view a section of Banks."));


    b=1;
    p=1;
    for (int c=1; c<=120; c++)
    {
        patch = new QTreeWidgetItem(lead);
        if(p==3){Lfont.setUnderline(true);}else{Lfont.setUnderline(false);};
        patch->setFont(0, Lfont);
        QString bnum = QString::number(b, 10);
        if(bnum.size()<2){bnum.prepend("0");};
        QString pnum = QString::number(p, 10);
        p++;
        if(p>3){p=1; b++;};
        patch->setText(0, ("L " + bnum + ":" + pnum + " " + QString(list.at(x))));
        patch->setWhatsThis(0, tr("Lead Preset Patches.<br>a single mouse click will only change patch<br>a double mouse click will load the select patch from the GR-55."));
        x++;
    };

    list.clear();
    items = midiTable->getMidiMap("Tables", "00", "00", "1D", "01"); // read RHYTHM preset names list.
    for(int itemcount=0;itemcount<120;itemcount++ )
    {
        QString item = items.level.at(itemcount).desc;
        list.append(item);
    };
    x=0;
    rhythm = new QTreeWidgetItem(newTreeList);
    rhythm->setFont(0, Tfont);
    rhythm->setText(0, "RHYTHM");
    rhythm->setWhatsThis(0, tr("Preset Banks.<br>expand the Bank to view a section of Banks."));

    b=1;
    p=1;
    for (int c=1; c<=120; c++)
    {
        patch = new QTreeWidgetItem(rhythm);
        if(p==3){Lfont.setUnderline(true);}else{Lfont.setUnderline(false);};
        patch->setFont(0, Lfont);
        QString bnum = QString::number(b, 10);
        if(bnum.size()<2){bnum.prepend("0");};
        QString pnum = QString::number(p, 10);
        p++;
        if(p>3){p=1; b++;};
        patch->setText(0, ("R " + bnum + ":" + pnum + " " + QString(list.at(x))));
        patch->setWhatsThis(0, tr("Rhythm Preset Patches.<br>a single mouse click will only change patch<br>a double mouse click will load the select patch from the GR-55."));
        x++;
    };

    list.clear();
    items = midiTable->getMidiMap("Tables", "00", "00", "1D", "02"); // read OTHER preset names list.
    for(int itemcount=0;itemcount<120;itemcount++ )
    {
        QString item = items.level.at(itemcount).desc;
        list.append(item);
    };
    x=0;
    other = new QTreeWidgetItem(newTreeList);
    other->setFont(0, Tfont);
    other->setText(0, "OTHER");
    other->setWhatsThis(0, tr("Preset Banks.<br>expand the Bank to view a section of Banks."));

    b=1;
    p=1;
    for (int c=1; c<=120; c++)
    {
        patch = new QTreeWidgetItem(other);
        if(p==3){Lfont.setUnderline(true);}else{Lfont.setUnderline(false);};
        patch->setFont(0, Lfont);
        QString bnum = QString::number(b, 10);
        if(bnum.size()<2){bnum.prepend("0");};
        QString pnum = QString::number(p, 10);
        p++;
        if(p>3){p=1; b++;};
        patch->setText(0, ("O " + bnum + ":" + pnum + " " + QString(list.at(x))));
        patch->setWhatsThis(0, tr("Other Preset Patches.<br>a single mouse click will only change patch<br>a double mouse click will load the select patch from the GR-55."));
        x++;
    };

    newTreeList->expandAll();
    return newTreeList;
}

QTreeWidget* bankTreeList::newTreeList_Bass()
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);

    QFont Tfont( "Arial", 13*ratio, QFont::Bold);
    QFont Lfont( "Arial", 11*ratio, QFont::Normal);

    QTreeWidget *newTreeList_Bass = new QTreeWidget();
    newTreeList_Bass->setColumnCount(1);
    newTreeList_Bass->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    newTreeList_Bass->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QStringList headers;
    headers << QObject::tr("Select item to load from GR-55");
    newTreeList_Bass->setHeaderLabels(headers);

    user_bass = new QTreeWidgetItem(newTreeList_Bass);
    user_bass->setFont(0, Tfont);
    user_bass->setText(0, "USER");
    user_bass->setWhatsThis(0, tr("User Banks.<br>expand the Bank to view a section of Banks."));

    int b=1;
    int p=1;
    for (int c=1; c<=297; c++)
    {
        patch = new QTreeWidgetItem(user_bass);
        if(p==3){Lfont.setUnderline(true);}else{Lfont.setUnderline(false);};
        patch->setFont(0, Lfont);
        QString bnum = QString::number(b, 10);
        if(bnum.size()<2){bnum.prepend("0");};
        QString pnum = QString::number(p, 10);
        p++;
        if(p>3){p=1; b++;};
        patch->setText(0, ("U " + bnum + ":" + pnum + " init patch"));
        patch->setWhatsThis(0, tr("User Patches.<br>a single mouse click will only change patch<br>a double mouse click will load the select patch from the GR-55."));
    };

    int x = 0;
    QList< QString > list;
    MidiTable *midiTable = MidiTable::Instance();
    Midi items;
    items = midiTable->getMidiMap("Tables", "00", "00", "1D", "00"); // read LEAD preset names list.
    for(int itemcount=0;itemcount<36;itemcount++ )
    {
        QString item = items.level.at(itemcount).customdesc;
        list.append(item);
    };
    lead_bass = new QTreeWidgetItem(newTreeList_Bass);
    lead_bass->setFont(0, Tfont);
    lead_bass->setText(0, "LEAD");
    lead_bass->setWhatsThis(0, tr("Preset Banks.<br>expand the Bank to view a section of Banks."));

    b=1;
    p=1;
    for (int c=1; c<=36; c++)
    {
        patch = new QTreeWidgetItem(lead_bass);
        if(p==3){Lfont.setUnderline(true);}else{Lfont.setUnderline(false);};
        patch->setFont(0, Lfont);
        QString bnum = QString::number(b, 10);
        if(bnum.size()<2){bnum.prepend("0");};
        QString pnum = QString::number(p, 10);
        p++;
        if(p>3){p=1; b++;};
        patch->setText(0, ("L " + bnum + ":" + pnum + " " + QString(list.at(x))));
        patch->setWhatsThis(0, tr("Lead Preset Patches.<br>a single mouse click will only change patch<br>a double mouse click will load the select patch from the GR-55."));
        x++;
    };

    list.clear();
    items = midiTable->getMidiMap("Tables", "00", "00", "1D", "01"); // read RHYTHM preset names list.
    for(int itemcount=0;itemcount<36;itemcount++ )
    {
        QString item = items.level.at(itemcount).customdesc;
        list.append(item);
    };
    x=0;
    rhythm_bass = new QTreeWidgetItem(newTreeList_Bass);
    rhythm_bass->setFont(0, Tfont);
    rhythm_bass->setText(0, "RHYTHM");
    rhythm_bass->setWhatsThis(0, tr("Preset Banks.<br>expand the Bank to view a section of Banks."));

    b=1;
    p=1;
    for (int c=1; c<=36; c++)
    {
        patch = new QTreeWidgetItem(rhythm_bass);
        if(p==3){Lfont.setUnderline(true);}else{Lfont.setUnderline(false);};
        patch->setFont(0, Lfont);
        QString bnum = QString::number(b, 10);
        if(bnum.size()<2){bnum.prepend("0");};
        QString pnum = QString::number(p, 10);
        p++;
        if(p>3){p=1; b++;};
        patch->setText(0, ("R " + bnum + ":" + pnum + " " + QString(list.at(x))));
        patch->setWhatsThis(0, tr("Rhythm Preset Patches.<br>a single mouse click will only change patch<br>a double mouse click will load the select patch from the GR-55."));
        x++;
    };


    list.clear();
    items = midiTable->getMidiMap("Tables", "00", "00", "1D", "02"); // read OTHER preset names list.
    for(int itemcount=0;itemcount<36;itemcount++ )
    {
        QString item = items.level.at(itemcount).customdesc;
        list.append(item);
    };
    x=0;
    other_bass = new QTreeWidgetItem(newTreeList_Bass);
    other_bass->setFont(0, Tfont);
    other_bass->setText(0, "OTHER");
    other_bass->setWhatsThis(0, tr("Preset Banks.<br>expand the Bank to view a section of Banks."));

    b=1;
    p=1;
    for (int c=1; c<=36; c++)
    {
        patch = new QTreeWidgetItem(other_bass);
        if(p==3){Lfont.setUnderline(true);}else{Lfont.setUnderline(false);};
        patch->setFont(0, Lfont);
        QString bnum = QString::number(b, 10);
        if(bnum.size()<2){bnum.prepend("0");};
        QString pnum = QString::number(p, 10);
        p++;
        if(p>3){p=1; b++;};
        patch->setText(0, ("O " + bnum + ":" + pnum + " " + QString(list.at(x))));
        patch->setWhatsThis(0, tr("Other Preset Patches.<br>a single mouse click will only change patch<br>a double mouse click will load the select patch from the GR-55."));
        x++;
    };
    Lfont.setUnderline(false);
    newTreeList_Bass->expandAll();
    return newTreeList_Bass;
}

/*********************** setItemClicked() ***********************************
 * Expands and colapses on a single click and sets patch sellection.
 ****************************************************************************/
void bankTreeList::setItemClicked(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(column);
    int bank = 0;
    int patch = 0;
    SysxIO *sysxIO = SysxIO::Instance();
    if(item->childCount() == 0 && sysxIO->deviceReady() && sysxIO->isConnected())
    // Make sure it's a patch (Patches are the last in line so no children).
    {
        emit setStatusSymbol(2);
        emit setStatusMessage(tr("Patch request"));

        //sysxIO->setDeviceReady(false);
        sysxIO->setRequestName(item->text(0));	// Set the name of the patch we are going to load, so we can check if we have loaded the correct patch at the end.
        int index = item->parent()->indexOfChild(item);
        bank = (index/3)+1;
        patch = (index-((index/3)*3))+1;							// and the patch number.
        QString preset = item->parent()->text(0);
        if (preset.contains("LEAD")) { bank = bank + 99; };
        int mode_check = sysxIO->getSourceValue("System", "02", "00", "1A");     //check for guitar mode
        if(mode_check > 0)
        {
            if (preset.contains("RHYTHM")) { bank = bank + 111; };
            if (preset.contains("OTHER")) { bank = bank + 123; };
        }
        else
        {
            if (preset.contains("RHYTHM")) { bank = bank + 139; };
            if (preset.contains("OTHER")) { bank = bank + 179; };
        };

        sysxIO->patchRequestLoop = 0;
        if(bank<100)
        {
            sysxIO->requestPatchChange(bank, patch);
            QTimer::singleShot(500, this, SLOT(requestPatch()));
        }
        else
        {
            sysxIO->requestPatchChange(bank, patch);
            QTimer::singleShot(1000, this, SLOT(requestPatch()));
        };

        emit patchSelectSignal(bank, patch);
    };
}

/*********************** setItemDoubleClicked() *****************************
 * Handles when a patch is double clicked in the tree list. Patch will be
 * loaded into the temp buffer and will tell to request the data afterwards.
 ****************************************************************************/
void bankTreeList::setItemDoubleClicked(QTreeWidgetItem *item, int column)
{
    Q_UNUSED(item);
    Q_UNUSED(column);
}
/*********************** requestPatch() *******************************
 * Does the actual requesting of the patch data and hands the
 * reception over to updatePatch function.
 **********************************************************************/
void bankTreeList::requestPatch()
{
    SysxIO *sysxIO = SysxIO::Instance();

    QObject::disconnect(sysxIO, SIGNAL(isChanged()),
                        this, SLOT(requestPatch()));

    if(sysxIO->isConnected())
    {
        QObject::connect(sysxIO, SIGNAL(sysxReply(QString)),	// Connect the result of the request
                         this, SLOT(updatePatch(QString)));					// to updatePatch function.

        emit setStatusSymbol(3);
        emit setStatusMessage(tr("Receiving Patch"));
        sysxIO->requestPatch(0, 0);
    };
}

void bankTreeList::requestPatch(int bank, int patch)
{
    reqBank = bank;
    reqPatch = patch;
    SysxIO *sysxIO = SysxIO::Instance();
    if(sysxIO->isConnected())
    {
        QObject::connect(sysxIO, SIGNAL(sysxReply(QString)),	// Connect the result of the request
                         this, SLOT(updatePatch(QString)));					// to updatePatch function.

        emit setStatusSymbol(3);
        emit setStatusMessage(tr("Receiving Patch"));

        sysxIO->requestPatch(bank, patch);
    };
}

/*********************** updatePatch() *******************************
 * Updates the source of the currently handled patch and set the
 * attributes accordingly.
 *********************************************************************/
void bankTreeList::updatePatch(QString replyMsg)
{
    SysxIO *sysxIO = SysxIO::Instance();

    sysxIO->setDeviceReady(true); // Free the device after finishing interaction.

    QObject::disconnect(sysxIO, SIGNAL(sysxReply(QString)),
                        this, SLOT(updatePatch(QString)));


    Preferences *preferences = Preferences::Instance();
    if(preferences->getPreferences("Midi", "Source", "device") != "0")
    {
        newPatch.append(replyMsg);
        if(sysxIO->patchRequestLoop<14)
        {
            QObject::connect(sysxIO, SIGNAL(sysxReply(QString)),
                             this, SLOT(updatePatch(QString)));
            if(sysxIO->patchRequestLoop==0){newPatch.clear();};
            requestPatch(reqBank, reqPatch);
        }else
        {
            newPatch.replace(292*2, 2, "00");
            newPatch.insert(293*2, newPatch.mid(280*2, 4));
            newPatch.remove(280*2, 4);
            //emit setStatusMessage(tr("Ready"));
            if(newPatch.size()/2==1333)
            {
                sysxIO->setFileSource("Structure", newPatch);
                sysxIO->setFileName(tr("Patch from ") + deviceType);	// Set the file name to GR-55 patch for the display.
                sysxIO->setDevice(true);				// Patch received from the device so this is set to true.
                sysxIO->setSyncStatus(true);			// We can't be more in sync than right now! :)
                sysxIO->setLoadedBank(sysxIO->getBank());
                sysxIO->setLoadedPatch(sysxIO->getPatch());
                emit updateSignal();
                newPatch.clear();
                sysxIO->patchRequestLoop = 0;
            };
        };
    }
    else
    {
        //replyMsg = replyMsg.remove(" ").toUpper();       /* TRANSLATE SYSX MESSAGE FORMAT to 128 byte data blocks */
        if (replyMsg.size()/2 == patchReplySize){
            QString header = "F0411000005312";
            QString footer ="00F7";
            QString addressMsb = replyMsg.mid(14,4);    //  copy patch address MSB (word).
            QString part1 = replyMsg.mid(22, 256);      //  copy 128 bytes of address 00 data .
            part1.prepend("0000").prepend(addressMsb).prepend(header).append(footer);
            QString part2 = replyMsg.mid(278, 256);     // copy 114 bytes of address 01 data.
            part2.prepend("0100").prepend(addressMsb).prepend(header).append(footer);
            QString part3 = replyMsg.mid(534, 156);     //  copy 78 bytes of address 02 data .
            part3.prepend("0200").prepend(addressMsb).prepend(header).append(footer);
            QString part4 = replyMsg.mid(716, 256);    //  copy 128 bytes of address 03 data .
            part4.prepend("0300").prepend(addressMsb).prepend(header).append(footer);
            QString part5 = replyMsg.mid(972, 256);    // copy 114 bytes of address 04 data.
            part5.prepend("0400").prepend(addressMsb).prepend(header).append(footer);
            QString part6 = replyMsg.mid(1228, 36);    // copy 18 bytes of address 05 data.
            part6.prepend("0500").prepend(addressMsb).prepend(header).append(footer);
            QString part7 = replyMsg.mid(1290, 60);    // copy 30 bytes of address 06 data.
            part7.prepend("0600").prepend(addressMsb).prepend(header).append(footer);
            QString part8 = replyMsg.mid(1376, 250);   //  copy 125 bytes of address 07 data .
            part8.prepend("0700").prepend(addressMsb).prepend(header).append(footer);
            QString part9 = replyMsg.mid(1652, 256);   //  copy 128 bytes of address 10 data .
            part9.prepend("1000").prepend(addressMsb).prepend(header).append(footer);
            QString part10 = replyMsg.mid(1908,172);   //  copy 86 bytes of address 11 data .
            part10.prepend("1100").prepend(addressMsb).prepend(header).append(footer);
            QString part11 = replyMsg.mid(2106, 70);    //  copy 35 bytes of address 20 data .
            part11.prepend("2000").prepend(addressMsb).prepend(header).append(footer);
            QString part12 = replyMsg.mid(2202, 70);    //  copy 35 bytes of address 21 data .
            part12.prepend("2100").prepend(addressMsb).prepend(header).append(footer);
            QString part13 = replyMsg.mid(2298, 104);   //  copy 52 bytes of address 30 data .
            part13.prepend("3000").prepend(addressMsb).prepend(header).append(footer);
            QString part14 = replyMsg.mid(2428, 104);   //  copy 52 bytes of address 31 data .
            part14.prepend("3100").prepend(addressMsb).prepend(header).append(footer);

            replyMsg.clear();
            replyMsg.append(part1).append(part2).append(part3).append(part4).append(part5).append(part6).append(part7)
                .append(part8).append(part9).append(part10).append(part11).append(part12).append(part13).append(part14);

            QString reBuild;       /* Add correct checksum to patch strings */
            QString sysxEOF;
            QString hex;
            for(int i=0;i<replyMsg.length();++i)
            {
                hex.append(replyMsg.mid(i*2, 2));
                sysxEOF = (replyMsg.mid((i*2)+4, 2));
                if (sysxEOF == "F7")
                {
                    int dataSize = 0; bool ok;
                    for(int h=checksumOffset;h<hex.size()-1;++h)
                    { dataSize += hex.mid(h*2, 2).toInt(&ok, 16); };
                    QString base = "80";                       // checksum calculate.
                    int sum = dataSize % base.toInt(&ok, 16);
                    if(sum!=0) { sum = base.toInt(&ok, 16) - sum; };
                    QString checksum = QString::number(sum, 16).toUpper();
                    if(checksum.length()<2) {checksum.prepend("0");};
                    hex.append(checksum);
                    hex.append("F7");
                    reBuild.append(hex);
                    hex.clear();
                    sysxEOF.clear();
                    i=i+2;
                };
            };
            replyMsg = reBuild.toUpper();

            emit setStatusMessage(tr("Ready"));
            QString area = "Structure";
            sysxIO->setFileSource(area, replyMsg);		// Replace the source with the data received.
            sysxIO->setFileName(tr("Patch from ") + deviceType);	// Set the file name to GR-55 patch for the display.
            sysxIO->setDevice(true);				// Patch received from the device so this is set to true.
            sysxIO->setSyncStatus(true);			// We can't be more in sync than right now! :)

            sysxIO->setLoadedBank(sysxIO->getBank());
            sysxIO->setLoadedPatch(sysxIO->getPatch());


            if(this->systemRequested==false)
            {
                systemRequest();    //QTimer::singleShot(1000, this, SLOT(systemRequest()));};
            }
            else
            {
                emit updateSignal();
            };

        };
        Preferences *preferences = Preferences::Instance(); // Load the preferences.
        if(!replyMsg.isEmpty() && replyMsg.size()/2 != fullPatchSize)
        {
            //emit notConnectedSignal();				// No message returned so connection must be lost.
            /* NO-REPLY WARNING */
            QMessageBox *msgBox = new QMessageBox();
            msgBox->setWindowTitle(QObject::tr("Warning - Patch data received is incorrect!")+(QString::number(replyMsg.size()/2, 10)));
            msgBox->setIcon(QMessageBox::Warning);
            msgBox->setTextFormat(Qt::RichText);
            QString msgText;
            msgText.append("<font size='+1'><b>");
            msgText.append(QObject::tr("Patch data transfer wrong size or data error"));
            msgText.append("<b></font><br>");
            msgText.append(QObject::tr("Please make sure the ") + deviceType + QObject::tr(" is connected correctly and re-try."));
            msgBox->setText(msgText);
            msgBox->show();
            QTimer::singleShot(3000, msgBox, SLOT(deleteLater()));
            /* END WARNING */
        };
        if(replyMsg.isEmpty() && preferences->getPreferences("Midi", "DBug", "bool")!="true")
        {
            //emit notConnectedSignal();				// No message returned so connection must be lost.
            /* NO-REPLY WARNING */
            QMessageBox *msgBox = new QMessageBox();
            msgBox->setWindowTitle(QObject::tr("Warning - Patch data not received!"));
            msgBox->setIcon(QMessageBox::Warning);
            msgBox->setTextFormat(Qt::RichText);
            QString msgText;
            msgText.append("<font size='+1'><b>");
            msgText.append(QObject::tr("Patch data transfer failed, are the correct midi ports selected?"));
            msgText.append("<b></font><br>");
            msgText.append(QObject::tr("Please make sure the ") + deviceType + QObject::tr(" is connected correctly and re-try."));
            msgBox->setText(msgText);
            msgBox->show();
            QTimer::singleShot(3000, msgBox, SLOT(deleteLater()));
            /* END WARNING */
        };
    };
    emit setStatusProgress(0);
}

/********************************** connectedSignal() ****************************
* This slot reloads all patch names of expanded items, if any, on (re)connection to a
* device.
*********************************************************************************/
void bankTreeList::connectedSignal()
{
    this->systemRequested=false;
    SysxIO *sysxIO = SysxIO::Instance();
    if(sysxIO->deviceReady() && sysxIO->isConnected())
    {
        sysxIO->setDeviceReady(false);
        this->listIndex = 0;
        this->itemIndex = 0;

        QObject::disconnect(sysxIO, SIGNAL(patchName(QString)),
                            this, SLOT(updatePatchNames(QString)));
        QObject::connect(sysxIO, SIGNAL(patchName(QString)),
                         this, SLOT(updatePatchNames(QString)));

        this->currentPatchTreeItems.clear();
        this->currentPatchTreeItems = this->openPatchTreeItems;
        this->updatePatchNames("");
        /*}
    else if (sysxIO->deviceReady() && sysxIO->isConnected())
    {
        this->systemRequested=false;
        requestPatch();*/
    };

}

/********************************** updateTree() ********************************
* This handles whether we add the newly expanded item to the current job or
* start a new one.
*********************************************************************************/
void bankTreeList::updateTree(QTreeWidgetItem *item)
{
    SysxIO *sysxIO = SysxIO::Instance();
    if(sysxIO->deviceReady() && sysxIO->isConnected())
    {
        sysxIO->setDeviceReady(false);

        this->listIndex = 0;
        this->itemIndex = 0;

        QObject::disconnect(sysxIO, SIGNAL(patchName(QString)),
                            this, SLOT(updatePatchNames(QString)));
        QObject::connect(sysxIO, SIGNAL(patchName(QString)),
                         this, SLOT(updatePatchNames(QString)));

        this->updatePatchNames("");
    }
    else
    {
        this->currentPatchTreeItems.append(item);
    };
}

/***************************** updatePatchNames() ********************************
* This updates the patch names in the treeList of all expanded items. this is
* done when a bank is expanded or when we (re)connect to a device.
*********************************************************************************/
void bankTreeList::updatePatchNames(QString name)
{
    SysxIO *sysxIO = SysxIO::Instance();
    if(listIndex==0)
    {
        qApp->setOverrideCursor(Qt::WaitCursor);
        b=1;
        p=1;
        sysxIO->namesList.clear();
    };
    if(!name.isEmpty() && sysxIO->isConnected()) //  If not empty we can assume that we did receive a patch name.
    {
        sysxIO->namesList.append(name);
        QString bnum = QString::number(b, 10);
        if(bnum.size()<2){bnum.prepend("0");};
        QString pnum = QString::number(p, 10);
        p++;
        if(p>3)
        {
            p=1;
            b++;
        };
        this->user_bass->child(listIndex)->setText(0, "U " + bnum + ":" + pnum + " " + name);
        this->user->child(listIndex)->setText(0, "U " + bnum + ":" + pnum + " " + name);   // Set the patch name of the item in the tree list.
        this->listIndex++;
        if(name=="no reply" || name=="bad data")
        {
            listIndex=297;                      // if offline, skip requesting all names.
            qApp->restoreOverrideCursor();
        };
    };

    if(listIndex < 297) //7 As long as we have items in the list we continue, duh! :)
    {
        int bank = (listIndex/3)+1;
        int patch = (listIndex-((listIndex/3)*3))+1;
        if(sysxIO->isConnected() )//&& !preset.contains("LEAD") && !preset.contains("RHYTHM") && !preset.contains("OTHER"))
        {
            emit setStatusSymbol(3);
            emit setStatusMessage(tr("Reading names"));
            sysxIO->requestPatchName(bank, patch); // The patch name request.
        }
        else
        {
            qApp->restoreOverrideCursor();
            qApp->processEvents();

            sysxIO->setDeviceReady(true);
            this->listIndex = 0;
            emit setStatusSymbol(1);
            emit setStatusMessage(tr("Ready"));
            emit setStatusProgress(0);

            QObject::disconnect(sysxIO, SIGNAL(patchName(QString)),
                                this, SLOT(updatePatchNames(QString)));
        };
    }
    else
    {
        SysxIO *sysxIO = SysxIO::Instance();
        sysxIO->setDeviceReady(true);
        emit setStatusSymbol(1);
        emit setStatusMessage(tr("Ready"));

        QObject::disconnect(sysxIO, SIGNAL(patchName(QString)),
                            this, SLOT(updatePatchNames(QString)));
        sysxIO->patchRequestLoop = 0;
        requestPatch();
    };
    if(listIndex >= 294) qApp->restoreOverrideCursor();
}

void bankTreeList::updateNameSignal(QString name, int bank, int patch)
{
    int index = ((bank-1)*3)+patch-1;
    int bnk = (index/3)+1;
    QString pnum = QString::number(index-((bnk-1)*3)+1, 10);
    QString bnum = QString::number(bnk, 10);
    if(bnum.size()<2){bnum.prepend("0");};

    this->user_bass->child(index)->setText(0, "U " + bnum + ":" + pnum + " " + name);
    this->user->child(index)->setText(0, "U " + bnum + ":" + pnum + " " + name);      // Set the patch name of the item in the tree list.
}

void bankTreeList::updateTreeMode()
{
    SysxIO *sysxIO = SysxIO::Instance();
    int mode_check = sysxIO->getSourceValue("System", "02", "00", "1A");     //check for guitar mode
    if(mode_check < 1)
    {
        this->treeList->show();
        this->treeListBass->hide();
    }
    else
    {
        this->treeList->hide();
        this->treeListBass->show();
    };
}

void bankTreeList::systemRequest()
{
    SysxIO *sysxIO = SysxIO::Instance();
    sysxIO->systemDataRequest();
    this->systemRequested=true;
    //QTimer::singleShot(3000, this, SLOT(updateTreePatch()));
}

void bankTreeList::updateTreePatch()
{
    SysxIO *sysxIO = SysxIO::Instance();
    int mode_check = sysxIO->getSourceValue("System", "02", "00", "1A");     //check for guitar mode
    int disp = 0;
    this->index = ((sysxIO->getBank()-1)*3) + sysxIO->getPatch()-1;
    if(sysxIO->getSourceValue("System", "01", "00", "00") != index)
    {
        index = sysxIO->getSourceValue("System", "01", "00", "00");
    };

    if(mode_check < 1)
    {
        this->treeList->hasAutoScroll();
        for(int x=0; x<297; x++){this->user->child(x)->setSelected(false);}; // clear patchtree selections
        for(int x=0; x<120; x++){this->lead->child(x)->setSelected(false);};
        for(int x=0; x<120; x++){this->rhythm->child(x)->setSelected(false);};
        for(int x=0; x<120; x++){this->other->child(x)->setSelected(false);};

        if(index<297)
        {
            disp = index;
            this->user->child(index)->setSelected(true);
            int scroll = index + 16;
            if(scroll>296) scroll = 296;
            if(index < last_index)
            {
                scroll = index - 18;
                if(scroll<1) scroll = 0;
            };
            this->treeList->scrollToItem(this->user->child(scroll));
        }
        else if(index<2168)
        {
            index = index-2048;
            disp = index + 297;
            this->lead->child(index)->setSelected(true);
            int scroll = index + 16;
            if(scroll>119) scroll = 119;
            if(index < last_index)
            {
                scroll = index - 18;
                if(scroll<1) scroll = 0;
            };
            this->treeList->scrollToItem(this->lead->child(scroll));
        }
        else if(index<2288)
        {
            index = index-2168;
            disp = index + 417;
            this->rhythm->child(index)->setSelected(true);
            uint scroll = index + 16;
            if(scroll>119) scroll = 119;
            if(index < last_index)
            {
                scroll = index - 18;
                if(scroll<1) scroll = 0;
            };
            this->treeList->scrollToItem(this->rhythm->child(scroll));
        }
        else if(index>2287)
        {
            index = index-2288;
            disp = index + 537;
            this->other->child(index)->setSelected(true);
            uint scroll = index + 16;
            if(scroll>119) scroll = 119;
            if(index < last_index)
            {
                scroll = index - 18;
                if(scroll<1) scroll = 0;
            };
            this->treeList->scrollToItem(this->other->child(scroll));
        };
    }
    else  // bass mode
    {
        this->treeListBass->hasAutoScroll();
        for(int x=0; x<297; x++){this->user_bass->child(x)->setSelected(false);};
        for(int x=0; x<36; x++){this->lead_bass->child(x)->setSelected(false);};
        for(int x=0; x<36; x++){this->rhythm_bass->child(x)->setSelected(false);};
        for(int x=0; x<36; x++){this->other_bass->child(x)->setSelected(false);};

        if(index<298)
        {
            disp = index;
            this->user_bass->child(index)->setSelected(true);
            int scroll = index + 16;
            if(scroll>296) scroll = 296;
            if(index < last_index)
            {
                scroll = index - 18;
                if(scroll<1) scroll = 0;
            };
            this->treeListBass->scrollToItem(this->user->child(scroll));
        }
        else if(index<2084)
        {
            index = index-2048;
            disp = index + 297;
            this->lead_bass->child(index)->setSelected(true);
            uint scroll = index + 16;
            if(scroll>39) scroll = 39;
            if(index < last_index)
            {
                scroll = index - 18;
                if(scroll<1) scroll = 0;
            };
            this->treeListBass->scrollToItem(this->lead_bass->child(scroll));
        }
        else if(index<2120)
        {
            index = index-2084;
            disp = index + 333;
            this->rhythm_bass->child(index)->setSelected(true);
            uint scroll = index + 16;
            if(scroll>39) scroll = 39;
            if(index < last_index)
            {
                scroll = index - 18;
                if(scroll<1) scroll = 0;
            };
            this->treeListBass->scrollToItem(this->rhythm_bass->child(scroll));
        }
        else if(index>2119)
        {
            index = index-2120;
            disp = index + 369;
            this->other_bass->child(index)->setSelected(true);
            uint scroll = index + 16;
            if(scroll>39) scroll = 39;
            if(index < last_index)
            {
                scroll = index - 18;
                if(scroll<1) scroll = 0;
            };
            this->treeListBass->scrollToItem(this->other_bass->child(scroll));
        };
    };

    last_index = index;
    sysxIO->setBank((disp/3)+1);
    sysxIO->setPatch((disp-((disp/3)*3))+1);
    emit patchSelectSignal((disp/3)+1, (disp-((disp/3)*3))+1);
    emit updateSignal();
}

void bankTreeList::updateCurrent()
{
    this->systemRequested=false;
    requestPatch();
}
