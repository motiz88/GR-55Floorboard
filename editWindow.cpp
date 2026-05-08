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

#include "editWindow.h"
#include "MidiTable.h"
#include "SysxIO.h"
#include "globalVariables.h"
#include "bulkEditDialog.h"
#include "Preferences.h"

editWindow::editWindow(QWidget *parent)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);
    double fratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);

    this->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    if(preferences->getPreferences("Window", "Single", "bool")=="true")
    {
        QString setting = preferences->getPreferences("Scheme", "Colour", "select");
        bool ok;
        int choice = setting.toInt(&ok, 16);
        QString mesh;
        if(choice == 4) { mesh = "images/editwindow_white.png"; }
        else if(choice == 3) { mesh = "images/editwindow_green.png"; }
        else if(choice == 2) { mesh = "images/editwindow_aqua.png"; }
        else if(choice == 1) { mesh = "images/editwindow_black.png"; }
        else { mesh = ":images/editwindow_blue.png"; };
        this->image = QPixmap(mesh);
        this->setFixedSize(image.width()*ratio, image.height()*ratio);
        this->setWindowFlags(Qt::WindowStaysOnTopHint);
    }
    else
    {
        QString setting = preferences->getPreferences("Scheme", "Colour", "select");
        bool ok;
        int choice = setting.toInt(&ok, 16);
        QString mesh;
        if(choice == 4) { mesh = "images/meshWindow_white.png"; }
        else if(choice == 3) { mesh = "images/meshWindow_green.png"; }
        else if(choice == 2) { mesh = "images/meshWindow_aqua.png"; }
        else if(choice == 1) { mesh = "images/meshWindow_black.png"; }
        else { mesh = ":images/meshWindow_blue.png"; };
        this->image = QPixmap(mesh);
    };

    QFont Cfont("Arial", 12*fratio, QFont::Bold);
    this->title = new QLabel;
    this->title->setObjectName("title");
    this->title->setFont(Cfont);

    QFont boxfont( "Arial", 10*fratio, QFont::Normal);
    this->comboBoxLabel = new QLabel(tr("Select"));
    this->comboBoxLabel->setObjectName("selectlabel");
    this->comboBoxLabel->setFont(boxfont);
    this->comboBoxLabel->setVisible(false);

    this->pageComboBox = new QTabBar;
    this->pageComboBox->setObjectName("pagecombobox");;
    this->pageComboBox->setShape(QTabBar::RoundedNorth);
    this->pageComboBox->setVisible(false);
    this->pageComboBox->setFont(Cfont);
    this->pageComboBox->setUsesScrollButtons(false);

    this->bulkEdit_Button = new customControlLabel;
    this->bulkEdit_Button->setButton(true);
    this->bulkEdit_Button->setImage(":/images/pushbutton_dark.png");
    this->bulkEdit_Button->setText(tr("Bulk Write"));
    this->bulkEdit_Button->setAlignment(Qt::AlignCenter);
    this->bulkEdit_Button->setWhatsThis(tr("Multiple Patch Edit Button<br>will write only the currently displayed effect edit-page to a selected range of User Patches."));

    this->synth_Button = new customControlLabel;
    this->synth_Button->setButton(true);
    this->synth_Button->setImage(":/images/pushbutton_dark.png");
    this->synth_Button->setText("Copy Synth-2");
    this->synth_Button->setAlignment(Qt::AlignCenter);
    this->synth_Button->setWhatsThis(tr("Copy PCM Synth Button<br>will copy and paste the other PCM Synth settings."
                                        "<br>can be used to quickly duplicate PCM Synth settings from the other synth page."));

    this->temp1_Button = new customControlLabel;
    this->temp1_Button->setButton(true);
    this->temp1_Button->setImage(":/images/pushbutton_dark.png");
    this->temp1_Button->setText(tr("ClipBd 1 Paste"));
    this->temp1_Button->setAlignment(Qt::AlignCenter);
    this->temp1_Button->setWhatsThis(tr("Effect Partial Paste Button<br>will paste only the currently displayed effect part from the selected Patch clipboard."
                                        "<br>can be used to quickly compare settings between patches."));

    this->temp2_Button = new customControlLabel;
    this->temp2_Button->setButton(true);
    this->temp2_Button->setImage(":/images/pushbutton_dark.png");
    this->temp2_Button->setText(tr("ClipBd 2 Paste"));
    this->temp2_Button->setAlignment(Qt::AlignCenter);
    this->temp2_Button->setWhatsThis(tr("Effect Partial Paste Button<br>will paste only the currently displayed effect part from the selected Patch clipboard."
                                        "<br>can be used to quicky compare settings between patches."));


    this->temp3_Button = new customControlLabel;
    this->temp3_Button->setButton(true);
    this->temp3_Button->setImage(":/images/pushbutton_dark.png");
    this->temp3_Button->setText(tr("ClipBd 3 Paste"));
    this->temp3_Button->setAlignment(Qt::AlignCenter);
    this->temp3_Button->setWhatsThis(tr("Effect Partial Paste Button<br>will paste only the currently displayed effect part from the selected Patch clipboard."
                                        "<br>can be used to quicky compare settings between patches."));


    this->temp4_Button = new customControlLabel;
    this->temp4_Button->setButton(true);
    this->temp4_Button->setImage(":/images/pushbutton_dark.png");
    this->temp4_Button->setText(tr("ClipBd 4 Paste"));
    this->temp4_Button->setAlignment(Qt::AlignCenter);
    this->temp4_Button->setWhatsThis(tr("Effect Partial Paste Button<br>will paste only the currently displayed effect part from the selected Patch clipboard."
                                        "<br>can be used to quicky compare settings between patches."));


    this->temp5_Button = new customControlLabel;
    this->temp5_Button->setButton(true);
    this->temp5_Button->setImage(":/images/pushbutton_dark.png");
    this->temp5_Button->setText(tr("ClipBd 5 Paste"));
    this->temp5_Button->setAlignment(Qt::AlignCenter);
    this->temp5_Button->setWhatsThis(tr("Effect Partial Paste Button<br>will paste only the currently displayed effect part from the selected Patch clipboard."
                                        "<br>can be used to quicky compare settings between patches."));

    this->assign1_Button = new customControlLabel;
    this->assign1_Button->setButton(true);
    this->assign1_Button->setImage(":/images/pushbutton_dark.png");
    this->assign1_Button->setText(tr("Assign 1 Paste"));
    this->assign1_Button->setAlignment(Qt::AlignCenter);
    this->assign1_Button->setWhatsThis(tr("Assign Paste Button<br>will paste an Assign setting from another Assign from the same patch."
                                          "<br>can be used to copy or shift an Assign setting."));

    this->assign2_Button = new customControlLabel;
    this->assign2_Button->setButton(true);
    this->assign2_Button->setImage(":/images/pushbutton_dark.png");
    this->assign2_Button->setText(tr("Assign 2 Paste"));
    this->assign2_Button->setAlignment(Qt::AlignCenter);
    this->assign2_Button->setWhatsThis(tr("Assign Paste Button<br>will paste an Assign setting from another Assign from the same patch."
                                          "<br>can be used to copy or shift an Assign setting."));

    this->assign3_Button = new customControlLabel;
    this->assign3_Button->setButton(true);
    this->assign3_Button->setImage(":/images/pushbutton_dark.png");
    this->assign3_Button->setText(tr("Assign 3 Paste"));
    this->assign3_Button->setAlignment(Qt::AlignCenter);
    this->assign3_Button->setWhatsThis(tr("Assign Paste Button<br>will paste an Assign setting from another Assign from the same patch."
                                          "<br>can be used to copy or shift an Assign setting."));

    this->assign4_Button = new customControlLabel;
    this->assign4_Button->setButton(true);
    this->assign4_Button->setImage(":/images/pushbutton_dark.png");
    this->assign4_Button->setText(tr("Assign 4 Paste"));
    this->assign4_Button->setAlignment(Qt::AlignCenter);
    this->assign4_Button->setWhatsThis(tr("Assign Paste Button<br>will paste an Assign setting from another Assign from the same patch."
                                          "<br>can be used to copy or shift an Assign setting."));

    this->assign5_Button = new customControlLabel;
    this->assign5_Button->setButton(true);
    this->assign5_Button->setImage(":/images/pushbutton_dark.png");
    this->assign5_Button->setText(tr("Assign 5 Paste"));
    this->assign5_Button->setAlignment(Qt::AlignCenter);
    this->assign5_Button->setWhatsThis(tr("Assign Paste Button<br>will paste an Assign setting from another Assign from the same patch."
                                          "<br>can be used to copy or shift an Assign setting."));

    this->assign6_Button = new customControlLabel;
    this->assign6_Button->setButton(true);
    this->assign6_Button->setImage(":/images/pushbutton_dark.png");
    this->assign6_Button->setText(tr("Assign 6 Paste"));
    this->assign6_Button->setAlignment(Qt::AlignCenter);
    this->assign6_Button->setWhatsThis(tr("Assign Paste Button<br>will paste an Assign setting from another Assign from the same patch."
                                          "<br>can be used to copy or shift an Assign setting."));

    this->assign7_Button = new customControlLabel;
    this->assign7_Button->setButton(true);
    this->assign7_Button->setImage(":/images/pushbutton_dark.png");
    this->assign7_Button->setText(tr("Assign 7 Paste"));
    this->assign7_Button->setAlignment(Qt::AlignCenter);
    this->assign7_Button->setWhatsThis(tr("Assign Paste Button<br>will paste an Assign setting from another Assign from the same patch."
                                          "<br>can be used to copy or shift an Assign setting."));

    this->assign8_Button = new customControlLabel;
    this->assign8_Button->setButton(true);
    this->assign8_Button->setImage(":/images/pushbutton_dark.png");
    this->assign8_Button->setText(tr("Assign 8 Paste"));
    this->assign8_Button->setAlignment(Qt::AlignCenter);
    this->assign8_Button->setWhatsThis(tr("Assign Paste Button<br>will paste an Assign setting from another Assign from the same patch."
                                          "<br>can be used to copy or shift an Assign setting."));


    this->closeButton = new customControlLabel;
    this->closeButton->setButton(true);
    this->closeButton->setImage(":/images/closebutton.png");
    this->closeButton->setWhatsThis(tr("Will close the current edit page window."));

    QHBoxLayout *pastebuttonLayout = new QHBoxLayout;
    pastebuttonLayout->addWidget(this->bulkEdit_Button);
    pastebuttonLayout->addWidget(this->synth_Button);
    pastebuttonLayout->addWidget(this->temp1_Button);
    pastebuttonLayout->addWidget(this->temp2_Button);
    pastebuttonLayout->addWidget(this->temp3_Button);
    pastebuttonLayout->addWidget(this->temp4_Button);
    pastebuttonLayout->addWidget(this->temp5_Button);

    QHBoxLayout *top4buttonLayout = new QHBoxLayout;
    top4buttonLayout->addSpacing(170*fratio);
    top4buttonLayout->addWidget(this->assign1_Button);
    top4buttonLayout->addWidget(this->assign2_Button);
    top4buttonLayout->addWidget(this->assign3_Button);
    top4buttonLayout->addWidget(this->assign4_Button);

    QHBoxLayout *bottom4buttonLayout = new QHBoxLayout;
    bottom4buttonLayout->addSpacing(170*fratio);
    bottom4buttonLayout->addWidget(this->assign5_Button);
    bottom4buttonLayout->addWidget(this->assign6_Button);
    bottom4buttonLayout->addWidget(this->assign7_Button);
    bottom4buttonLayout->addWidget(this->assign8_Button);

    QVBoxLayout *buttonLayout = new QVBoxLayout;
    buttonLayout->addLayout(pastebuttonLayout);
    buttonLayout->addSpacing(10*fratio);
    buttonLayout->addLayout(top4buttonLayout);
    buttonLayout->addLayout(bottom4buttonLayout);

    QHBoxLayout *headerLayout = new QHBoxLayout;
    headerLayout->addWidget(this->title);
    headerLayout->addStretch();
    headerLayout->addWidget(this->comboBoxLabel);
    headerLayout->addWidget(this->pageComboBox);
    headerLayout->addStretch();
    headerLayout->addLayout(buttonLayout);
    headerLayout->addStretch();
    headerLayout->addWidget(this->closeButton);

    this->pagesWidget = new QStackedWidget;

    QHBoxLayout *pagesLayout = new QHBoxLayout;
    pagesLayout->addWidget(this->pagesWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addLayout(headerLayout);
    mainLayout->addLayout(pagesLayout);
    setLayout(mainLayout);

    this->tempPage = new editPage;

    QObject::connect(this->pageComboBox, SIGNAL(tabBarClicked(int)), this->pagesWidget, SLOT(setCurrentIndex(int)));

    QObject::connect(this->bulkEdit_Button, SIGNAL(mouseReleased()), this, SLOT(bulkEdit()));
    QObject::connect(this->synth_Button, SIGNAL(mouseReleased()), this, SLOT(synth_copy()));
    QObject::connect(this->temp1_Button, SIGNAL(mouseReleased()), this, SLOT(temp1()));
    QObject::connect(this->temp2_Button, SIGNAL(mouseReleased()), this, SLOT(temp2()));
    QObject::connect(this->temp3_Button, SIGNAL(mouseReleased()), this, SLOT(temp3()));
    QObject::connect(this->temp4_Button, SIGNAL(mouseReleased()), this, SLOT(temp4()));
    QObject::connect(this->temp5_Button, SIGNAL(mouseReleased()), this, SLOT(temp5()));

    QObject::connect(this->assign1_Button, SIGNAL(mouseReleased()), this, SLOT(assign1_paste()));
    QObject::connect(this->assign2_Button, SIGNAL(mouseReleased()), this, SLOT(assign2_paste()));
    QObject::connect(this->assign3_Button, SIGNAL(mouseReleased()), this, SLOT(assign3_paste()));
    QObject::connect(this->assign4_Button, SIGNAL(mouseReleased()), this, SLOT(assign4_paste()));
    QObject::connect(this->assign5_Button, SIGNAL(mouseReleased()), this, SLOT(assign5_paste()));
    QObject::connect(this->assign6_Button, SIGNAL(mouseReleased()), this, SLOT(assign6_paste()));
    QObject::connect(this->assign7_Button, SIGNAL(mouseReleased()), this, SLOT(assign7_paste()));
    QObject::connect(this->assign8_Button, SIGNAL(mouseReleased()), this, SLOT(assign8_paste()));

    QObject::connect(this->closeButton, SIGNAL(mouseReleased()), this, SLOT(hide()));

    QObject::connect(this, SIGNAL( closeWindow() ), this, SLOT(hide()));

    QObject::connect(this, SIGNAL( dialogUpdateSignal() ), this, SLOT( pageUpdateSignal() ));

    QObject::connect(this->pageComboBox, SIGNAL(currentChanged(int)), this, SLOT(valueChanged(int)));

    this->pageIndex = 0;
}

void editWindow::paintEvent(QPaintEvent *)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);

    QRectF target(0.0, 0.0, image.width()*ratio, image.height()*ratio);
    QRectF source(0.0, 0.0, image.width(), image.height());
    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter.drawPixmap(target, image, source);
}

editWindow::~editWindow()
{

}

void editWindow::setLSB(QString hex1, QString hex2)
{
    this->hex1 = hex1;
    this->hex2 = hex2;
}

void editWindow::setWindow(QString title)
{
    this->title->setText(title);
    this->pagesWidget->setCurrentIndex(0);
}

QString editWindow::getTitle()
{
    return this->title->text();
}

void editWindow::addPage(QString hex1, QString hex2, QString hex3, QString hex4, QString area)
{
    this->hex1 = hex1;
    this->hex2 = hex2;
    this->hex3 = hex3;
    this->area = area;
    this->tempPage->setGridLayout();
    this->editPages.append(this->tempPage);
    this->pagesWidget->addWidget(editPages.last());
    this->pages = this->pagesWidget->count();

    QObject::connect(this, SIGNAL( dialogUpdateSignal() ),
                     editPages.last(), SIGNAL( dialogUpdateSignal() ));

    QObject::connect(editPages.last(), SIGNAL( updateSignal() ),
                     this, SIGNAL( updateSignal() ));

    if (this->temp_hex1.isEmpty() || this->temp_hex1.contains("void"))
    {
        this->bulkEdit_Button->hide();
        this->temp1_Button->hide();
        this->temp2_Button->hide();
        this->temp3_Button->hide();
        this->temp4_Button->hide();
        this->temp5_Button->hide();
    };

    //If not within assigns area then hide assigns paste buttons.
    if ((!this->temp_hex1.contains("01") && !this->temp_hex1.contains("02")) || this->position.at(0) < 327 || this->position.at(0) > 620)
    {
        this->assign1_Button->hide();
        this->assign2_Button->hide();
        this->assign3_Button->hide();
        this->assign4_Button->hide();
        this->assign5_Button->hide();
        this->assign6_Button->hide();
        this->assign7_Button->hide();
        this->assign8_Button->hide();
    };
    if(!this->position.isEmpty())
    {
        if(this->position.at(0) == 328) {this->assign1_Button->hide(); };
        if(this->position.at(0) == 366) {this->assign2_Button->hide(); };
        if(this->position.at(0) == 404) {this->assign3_Button->hide(); };
        if(this->position.at(0) == 442) {this->assign4_Button->hide(); };
        if(this->position.at(0) == 480) {this->assign5_Button->hide(); };
        if(this->position.at(0) == 518) {this->assign6_Button->hide(); };
        if(this->position.at(0) == 556) {this->assign7_Button->hide(); };
        if(this->position.at(0) == 620) {this->assign8_Button->hide(); };


        if(this->position.at(0) != 2236 && this->position.at(0) != 2332)
        {
            this->synth_Button->hide();
        };
    }
    else
    {
        this->synth_Button->hide();
    };

    if(hex1 != "void" && hex2 != "void" && hex3 != "void")
    {
        MidiTable *midiTable = MidiTable::Instance();
        Midi items = midiTable->getMidiMap(this->area, hex1, hex2, hex3);

        int itemsCount;
        if(hex4 == "void")
        {
            itemsCount = this->pagesWidget->count() - 1;
        }
        else
        {
            bool ok;
            itemsCount = hex4.toInt(&ok, 16);
        };

        QString item;
        QString desc = items.level.at(itemsCount).desc;
        QString customdesc = items.level.at(itemsCount).customdesc;
        if(!customdesc.isEmpty())
        {
            item = customdesc;
        }
        else
        {
            item = desc;
        };

        this->pageComboBox->addTab(item);
        this->tempPage = new editPage;

        if(this->pages > 1)
        {
            this->pageComboBox->setVisible(true);
        };
    };
}

void editWindow::valueChanged(int index)
{
    if(hex1 != "void" && hex2 != "void")
    {
        this->pageIndex = index;
    };
}

void editWindow::pageUpdateSignal()
{
    if(this->pages > 1 && hex1 != "void" && hex2 != "void")
    {
        int index = this->pageIndex;
        this->pageComboBox->setCurrentIndex(index);
    };
}

editPage* editWindow::page()
{
    return this->tempPage;
}

void editWindow::patchPos(int pos, int len, QString t_hex1, QString t_hex3)
{
        this->position.append(pos);
        this->length.append(len);
        this->temp_hex1.append(t_hex1);
        this->temp_hex3.append(t_hex3);

        if(this->temp_hex1.contains("20")) // PCM Synth 1 address
        {
            this->synth_Button->setText("Copy Synth-2");
            this->pcm1 = true;
            this->pcm2 = false;
        };

        if(this->temp_hex1.contains("21"))  // PCM Synth 2 address
        {
            this->synth_Button->setText("Copy Synth-1");
            this->pcm1 = false;
            this->pcm2 = true;
        };
}

void editWindow::closeEvent(QCloseEvent* ce)
{
    ce->accept();
}

void editWindow::hideWindow()
{
    QApplication::beep();
    this->hide();
}

void editWindow::bulkEdit()
{
    SysxIO *sysxIO = SysxIO::Instance();
    if (sysxIO->isConnected())
    {	
        bulkEditDialog *editDialog = new bulkEditDialog(this->position, this->length, this->temp_hex1, this->temp_hex3);
        editDialog->show();
    }
    else
    {
        QString snork = tr("Ensure connection is active and retry");
        QMessageBox *msgBox = new QMessageBox();
        msgBox->setWindowTitle(deviceType + tr(" not connected !!"));
        msgBox->setIcon(QMessageBox::Information);
        msgBox->setText(snork);
        msgBox->show();
        QTimer::singleShot(3000, msgBox, SLOT(deleteLater()));
    };
}

void editWindow::synth_copy()
{
    SysxIO *sysxIO = SysxIO::Instance();
    QList<QList<QString>> patchData = sysxIO->getFileSource().hex; // Get the loaded patch data.
    QString sysxMsg;
    for(int i=0;i<patchData.size();++i)
    {
        QList<QString> data = patchData.at(i);
        for(int x=0;x<data.size();++x)
        {
            QString hex = data.at(x);
            if (hex.length() < 2) hex.prepend("0");
            sysxMsg.append(hex);
        };
    };

    if(pcm1)
    {
        if(pcm_store.isEmpty())
        {
            this->synth_Button->setText("Revert Synth-1");
            pcm_store.append(sysxMsg.mid(2236, 70));   // copy synth 1
            pcm_store.append(sysxMsg.mid(2428, 104));  // copy synth 1
            start_int.append(2332);  // copy synth 2
            length_int.append(70);
            start_int.append(2558);
            length_int.append(104);
            assign_paste();
        }
        else
        {
            this->synth_Button->setText("Copy Synth-2");
            sysxMsg.replace(2236, 70, pcm_store[0]);
            sysxMsg.replace(2428, 104, pcm_store[1]);
            pcm_store.clear();
            sysxIO->setFileSource("Structure", sysxMsg);  // update the current patch data.
            start_int.append(2236);  // copy synth 1
            length_int.append(70);
            start_int.append(2428);
            length_int.append(104);
            assign_paste();
        };
    };

    if(pcm2)
    {
        if(pcm_store.isEmpty())
        {
            this->synth_Button->setText("Revert Synth-2");
            pcm_store.append(sysxMsg.mid(2332, 70));    // copy synth 2
            pcm_store.append(sysxMsg.mid(2558, 104));   // copy synth 2
            start_int.append(2236);  // copy synth 1
            length_int.append(70);
            start_int.append(2428);
            length_int.append(104);
            assign_paste();
        }
        else
        {
            this->synth_Button->setText("Copy Synth-1");
            sysxMsg.replace(2332, 70, pcm_store.at(0));
            sysxMsg.replace(2558, 104, pcm_store.at(1));
            pcm_store.clear();
            sysxIO->setFileSource("Structure", sysxMsg); // update the current patch data.
            start_int.append(2332);  // copy synth 2
            length_int.append(70);
            start_int.append(2558);
            length_int.append(104);
            assign_paste();
        };
    };
}

void editWindow::temp1()
{
    SysxIO *sysxIO = SysxIO::Instance();
    if (!sysxIO->temp1_sysxMsg.isEmpty() && !temp_hex1[0].isEmpty() && !temp_hex1[0].contains("void") )
    {
        for(int z=0; z<this->position.count(); z++) //count how many sections need to be copied.
        {
            QString temp = sysxIO->temp1_sysxMsg.mid(this->position[z], this->length[z]);
            QList<QString> partial;
            for(int p=0; p<temp.size(); p++)
            {
                partial.append(temp.mid(p, 2));
                p=p+1;
            };
            sysxIO->setFileSource("Structure", this->temp_hex1[z], "00", this->temp_hex3[z], partial);
        };
        sysxIO->relayUpdateSignal();
    }
    else
    {
        QApplication::beep();
        sysxIO->emitStatusdBugMessage(tr("patch must be copied to clipboard first"));
    };
}

void editWindow::temp2()
{
    SysxIO *sysxIO = SysxIO::Instance();
    if (!sysxIO->temp2_sysxMsg.isEmpty() && !temp_hex1[0].isEmpty() && !temp_hex1[0].contains("void") )
    {
        for(int z=0; z<this->position.count(); z++) //count how many sections need to be copied.
        {
            QString temp = sysxIO->temp2_sysxMsg.mid(this->position[z], this->length[z]);
            QList<QString> partial;
            for(int p=0; p<temp.size(); p++){partial.append(temp.mid(p,2)); p=p+1;};
            sysxIO->setFileSource("Structure", this->temp_hex1[z], "00", this->temp_hex3[z], partial);
        };
        sysxIO->relayUpdateSignal();
    }
    else
    {
        QApplication::beep();
        sysxIO->emitStatusdBugMessage(tr("patch must be copied to clipboard first"));
    };
}

void editWindow::temp3()
{
    SysxIO *sysxIO = SysxIO::Instance();
    if (!sysxIO->temp3_sysxMsg.isEmpty() && !temp_hex1[0].isEmpty() && !temp_hex1[0].contains("void") )
    {
        for(int z=0; z<this->position.count(); z++) //count how many sections need to be copied.
        {
            QString temp = sysxIO->temp3_sysxMsg.mid(this->position[z], this->length[z]);
            QList<QString> partial;
            for(int p=0; p<temp.size(); p++){partial.append(temp.mid(p,2)); p=p+1;};
            sysxIO->setFileSource("Structure", this->temp_hex1[z], "00", this->temp_hex3[z], partial);
        };
        sysxIO->relayUpdateSignal();
    }
    else
    {
        QApplication::beep();
        sysxIO->emitStatusdBugMessage(tr("patch must be copied to clipboard first"));
    };
}

void editWindow::temp4()
{
    SysxIO *sysxIO = SysxIO::Instance();
    if (!sysxIO->temp4_sysxMsg.isEmpty() && !temp_hex1[0].isEmpty() && !temp_hex1[0].contains("void") )
    {
        for(int z=0; z<this->position.count(); z++) //count how many sections need to be copied.
        {
            QString temp = sysxIO->temp4_sysxMsg.mid(this->position[z], this->length[z]);
            QList<QString> partial;
            for(int p=0; p<temp.size(); p++){partial.append(temp.mid(p,2)); p=p+1;};
            sysxIO->setFileSource("Structure", this->temp_hex1[z], "00", this->temp_hex3[z], partial);
        };
        sysxIO->relayUpdateSignal();
    }
    else
    {
        QApplication::beep();
        sysxIO->emitStatusdBugMessage(tr("patch must be copied to clipboard first"));
    };
}

void editWindow::temp5()
{
    SysxIO *sysxIO = SysxIO::Instance();
    if (!sysxIO->temp5_sysxMsg.isEmpty() && !temp_hex1[0].isEmpty() && !temp_hex1[0].contains("void") )
    {
        for(int z=0; z<this->position.count(); z++) //count how many sections need to be copied.
        {
            QString temp = sysxIO->temp5_sysxMsg.mid(this->position[z], this->length[z]);
            QList<QString> partial;
            for(int p=0; p<temp.size(); p++){partial.append(temp.mid(p,2)); p=p+1;};
            sysxIO->setFileSource("Structure", this->temp_hex1[z], "00", this->temp_hex3[z], partial);
        };
        sysxIO->relayUpdateSignal();
    }
    else
    {
        QApplication::beep();
        sysxIO->emitStatusdBugMessage(tr("patch must be copied to clipboard first"));
    };
}

void editWindow::assign1_paste()
{
    start_int.append(328);
    length_int.append(38);
    assign_paste();
}

void editWindow::assign2_paste()
{
    start_int.append(366);
    length_int.append(38);
    assign_paste();
}

void editWindow::assign3_paste()
{
    start_int.append(404);
    length_int.append(38);
    assign_paste();
}

void editWindow::assign4_paste()
{
    start_int.append(442);
    length_int.append(38);
    assign_paste();
}

void editWindow::assign5_paste()
{
    start_int.append(480);
    length_int.append(38);
    assign_paste();
}

void editWindow::assign6_paste()
{
    start_int.append(518);
    length_int.append(38);
    assign_paste();
}

void editWindow::assign7_paste()
{
    start_int.append(556);
    length_int.append(64);
    assign_paste();
}

void editWindow::assign8_paste()
{
    start_int.append(620);
    length_int.append(38);
    assign_paste();
}

void editWindow::assign_paste()
{
    SysxIO *sysxIO = SysxIO::Instance();
    QList<QList<QString>> patchData = sysxIO->getFileSource().hex; // Get the loaded patch data.
    QString addr1 = tempBulkWrite;  // temp address
    QString addr2 = "00";
    QString sysxMsg;
    for(int i=0;i<patchData.size();++i)
    {
        QList<QString> data = patchData.at(i);
        for(int x=0;x<data.size();++x)
        {
            QString hex;
            if(x == sysxAddressOffset)
            {
                hex = addr1;
            }
            else if(x == sysxAddressOffset + 1)
            {
                hex = addr2;
            }
            else
            {
                hex = data.at(x);
            };
            if(hex.length()<2) hex.prepend("0");
            sysxMsg.append(hex);
        };
    };

    for(int z=0; z<start_int.count(); z++)
    {
        temp = sysxMsg.mid(start_int[z], length_int[z]);
        if(length_int[0] == 64){temp.remove(4, 26);};   // if the assign comes from assign 7
        if(this->position.at(0) == 556){temp.insert(4, sysxMsg.mid(560, 26));}; // if the assign is pasted to assign 7
        sysxMsg = sysxMsg.replace(this->position[z], this->length[z], temp);
        QList<QString> msg;
        msg.append(temp);
        sysxIO->setFileSource("Structure", this->temp_hex1[z], "00", this->temp_hex3[z], msg);
    };
    start_int.clear();
    length_int.clear();
    sysxIO->setFileSource("Structure", sysxMsg );
    emit dialogUpdateSignal();
}
