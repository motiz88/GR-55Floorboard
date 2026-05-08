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

#include <QChar>
#include "floorBoardDisplay.h"
#include "Preferences.h"
#include "SysxIO.h"
#include "renameWidget.h"
#include "globalVariables.h"
#include <QTimer>
#include "patchWriteDialog.h"

// Platform-dependent sleep routines.
#ifdef Q_OS_WIN
#include <windows.h>
#define SLEEP( milliseconds ) Sleep( (DWORD) milliseconds )
#else // Unix variants & Mac
#include <unistd.h>
#define SLEEP( milliseconds ) usleep( (unsigned long) (milliseconds * 1000.0) )
#endif


floorBoardDisplay::floorBoardDisplay(QWidget *parent, QPoint pos)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);
    double fratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);
    QFont Lfont("Arial", 11*fratio, QFont::Bold);
    QFont Mfont("Arial", 10*fratio, QFont::Bold);

    this->pos = pos;
    this->timer = new QTimer(this);
    this->patchLoadError = false;
    this->blinkCount = 0;
    this->autosyncTimer = new QTimer(this);
    connect(autosyncTimer, SIGNAL(timeout()), this, SLOT(autosync()));

    int patchDisplayRowOffset = 9*ratio;
    int editButtonRowOffset = 75*ratio;
    int assignButtonRowOffset = 32*ratio;
    int tempRowOffset = 597*ratio;
    this->patchNumDisplay = new customDisplay(QRect(4*ratio, patchDisplayRowOffset, 58*ratio, 34*ratio), this);
    this->patchNumDisplay->setLabelPosition(true);
    this->patchNumDisplay->setMainObjectName("bankMain");
    this->patchNumDisplay->setSubObjectName("bankSub");
    this->patchNumDisplay->setWhatsThis(tr("Patch Number Display.<br>displays the currently selected patch<br>and patch write memory location."));
    this->patchDisplay = new customDisplay(QRect(73*ratio, patchDisplayRowOffset, 145*ratio, 34*ratio), this);
    this->patchDisplay->setMainObjectName("nameMain");
    this->patchDisplay->setSubObjectName("nameSub");
    this->valueDisplay = new customDisplay(QRect(230*ratio, patchDisplayRowOffset, 150*ratio, 34*ratio), this);
    this->valueDisplay->setMainObjectName("valueMain");
    this->valueDisplay->setSubObjectName("valueSub");

    this->temp1Display = new customLabelDisplay(QRect(28*ratio, tempRowOffset+(22*ratio), 166*ratio, 18*ratio), this);
    this->temp1Display->setLabelPosition(true);
    this->temp1Display->setMainObjectName("nameMain");
    this->temp1Display->setMainText(tr("Empty"), Qt::AlignCenter);
    this->temp1Display->setWhatsThis(tr("Name of the currently stored patch in the clipboard."));
    this->temp1Display->setFont(Lfont);
    this->temp2Display = new customLabelDisplay(QRect(222*ratio, tempRowOffset+(22*ratio), 166*ratio, 18*ratio), this);
    this->temp2Display->setLabelPosition(true);
    this->temp2Display->setMainObjectName("nameMain");
    this->temp2Display->setMainText(tr("Empty"), Qt::AlignCenter);
    this->temp2Display->setWhatsThis(tr("Name of the currently stored patch in the clipboard."));
    this->temp3Display = new customLabelDisplay(QRect(417*ratio, tempRowOffset+(22*ratio), 166*ratio, 18*ratio), this);
    this->temp3Display->setLabelPosition(true);
    this->temp3Display->setMainObjectName("nameMain");
    this->temp3Display->setMainText(tr("Empty"), Qt::AlignCenter);
    this->temp3Display->setWhatsThis(tr("Name of the currently stored patch in the clipboard."));
    this->temp4Display = new customLabelDisplay(QRect(611*ratio, tempRowOffset+(22*ratio), 166*ratio, 18*ratio), this);
    this->temp4Display->setLabelPosition(true);
    this->temp4Display->setMainObjectName("nameMain");
    this->temp4Display->setMainText(tr("Empty"), Qt::AlignCenter);
    this->temp4Display->setWhatsThis(tr("Name of the currently stored patch in the clipboard."));
    this->temp5Display = new customLabelDisplay(QRect(804*ratio, tempRowOffset+(22*ratio), 166*ratio, 18*ratio), this);
    this->temp5Display->setLabelPosition(true);
    this->temp5Display->setMainObjectName("nameMain");
    this->temp5Display->setMainText(tr("Empty"), Qt::AlignCenter);
    this->temp5Display->setWhatsThis(tr("Name of the currently stored patch in the clipboard."));

    QString version = preferences->getPreferences("General", "Application", "version");
    this->patchDisplay->setMainText(deviceType + tr(" FloorBoard"));
    this->patchDisplay->setSubText(tr("version"), version);

    initPatch = new initPatchListMenu(QRect(390*ratio, patchDisplayRowOffset+(19*ratio), 168*ratio, 16*ratio), this);
    initPatch->setFont(Mfont);
    initPatch->setWhatsThis(tr("Clicking on this will load a patch from a predefined selection.<br>patches place in the init_patches folder will appear in this list at the start of the next session."));
    renameWidget *nameEdit = new renameWidget(this);
    nameEdit->setGeometry(70*ratio, patchDisplayRowOffset, 150*ratio, 34*ratio);
    nameEdit->setWhatsThis(tr("Clicking on this will open<br>a text dialog window<br>allowing user text input."));
    
    this->autoButton = new customButton(tr("Auto Sync"), false, QPoint(440*ratio, editButtonRowOffset+(50*ratio)), this, ":/images/greenledbutton.png");
    this->autoButton->setWhatsThis(tr("Auto refresh<br>used to automatically update editor settings changes made on the GR-55"));
    this->connectButton = new customButton(tr("Connect"), false, QPoint(390*ratio, patchDisplayRowOffset), this, ":/images/greenledbutton.png");
    this->connectButton->setWhatsThis(tr("Connect Button<br>used to establish a continuous midi connection<br>when lit green, the connection is valid"));
    this->writeButton = new customButton(tr("Write"), false, QPoint(476*ratio, patchDisplayRowOffset), this, ":/images/ledbutton.png");
    this->writeButton->setWhatsThis(tr("Write Button<br>if the patch number displays [temp buffer]<br>the current patch is sent to the GR-55 temporary memory only<br>or else the patch will be written to the displayed patch memory location."));
    this->system_Button = new customPanelButton(tr("System"), false, QPoint(580*ratio, patchDisplayRowOffset+(18*ratio)), this, ":/images/switch.png");
    this->system_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->master_Button = new customPanelButton(tr("Master"), false, QPoint(640*ratio, patchDisplayRowOffset+(18*ratio)), this, ":/images/switch.png");
    this->master_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->ez_edit_Button = new customPanelButton(tr("EZ-EDIT"), false, QPoint(550*ratio, editButtonRowOffset+(52*ratio)), this, ":/images/switch.png");
    this->ez_edit_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->pedal_Button = new customPanelButton(tr("Pedal/GK"), false, QPoint(700*ratio, patchDisplayRowOffset+(18*ratio)), this, ":/images/switch.png");
    this->pedal_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));

    this->normal_PU_Button = new customPanelButton(tr("Normal PU"), false, QPoint(40*ratio, editButtonRowOffset), this,  ":/images/switch.png");
    this->normal_PU_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->structure_1_Button = new customPanelButton(tr("Structure 1"), false, QPoint(323*ratio, editButtonRowOffset+(52*ratio)), this,  ":/images/switch_invert.png");
    this->structure_1_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->structure_2_Button = new customPanelButton(tr("Structure 2"), false, QPoint(373*ratio, editButtonRowOffset+(52*ratio)), this,  ":/images/switch_invert.png");
    this->structure_2_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->modeling_Button = new customPanelButton(tr("Modeling"), false, QPoint(100*ratio, editButtonRowOffset), this,  ":/images/switch_invert.png");
    this->modeling_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->synth1_Button = new customPanelButton(tr("Synth A"), false, QPoint(160*ratio, editButtonRowOffset), this, ":/images/switch_invert.png");
    this->synth1_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->synth2_Button = new customPanelButton(tr("Synth B"), false, QPoint(220*ratio, editButtonRowOffset), this, ":/images/switch_invert.png");
    this->synth2_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->amp_Button = new customPanelButton(tr("Amp"), false, QPoint(280*ratio,editButtonRowOffset), this, ":/images/switch.png");
    this->amp_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->ns1_Button = new customPanelButton(tr("NS"), false, QPoint(340*ratio, editButtonRowOffset), this, ":/images/switch.png");
    this->ns1_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->mod_Button = new customPanelButton(tr("MOD"), false, QPoint(400*ratio, editButtonRowOffset), this, ":/images/switch.png");
    this->mod_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->mfx_Button = new customPanelButton(tr("MFX"), false, QPoint(460*ratio, editButtonRowOffset), this, ":/images/switch.png");
    this->mfx_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->reverb_Button = new customPanelButton(tr("Reverb"), false, QPoint(520*ratio, editButtonRowOffset), this, ":/images/switch.png");
    this->reverb_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->delay_Button = new customPanelButton(tr("Delay"), false, QPoint(580*ratio, editButtonRowOffset), this, ":/images/switch.png");
    this->delay_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->chorus_Button = new customPanelButton(tr("Chorus"), false, QPoint(640*ratio, editButtonRowOffset), this, ":/images/switch.png");
    this->chorus_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->eq_Button = new customPanelButton(tr("Equalizer"), false, QPoint(700*ratio, editButtonRowOffset), this, ":/images/switch.png");
    this->eq_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));

    this->assign1_Button = new customPanelButton(tr("Assign 1"), false, QPoint(778*ratio, assignButtonRowOffset), this, ":/images/switch.png");
    this->assign1_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->assign2_Button = new customPanelButton(tr("Assign 2"), false, QPoint(828*ratio, assignButtonRowOffset), this, ":/images/switch.png");
    this->assign2_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->assign3_Button = new customPanelButton(tr("Assign 3"), false, QPoint(878*ratio, assignButtonRowOffset), this, ":/images/switch.png");
    this->assign3_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->assign4_Button = new customPanelButton(tr("Assign 4"), false, QPoint(928*ratio, assignButtonRowOffset), this, ":/images/switch.png");
    this->assign4_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->assign5_Button = new customPanelButton(tr("Assign 5"), false, QPoint(778*ratio, assignButtonRowOffset+(33*ratio)), this, ":/images/switch.png");
    this->assign5_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->assign6_Button = new customPanelButton(tr("Assign 6"), false, QPoint(828*ratio, assignButtonRowOffset+(33*ratio)), this, ":/images/switch.png");
    this->assign6_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->assign7_Button = new customPanelButton(tr("Assign 7"), false, QPoint(878*ratio, assignButtonRowOffset+(33*ratio)), this, ":/images/switch.png");
    this->assign7_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));
    this->assign8_Button = new customPanelButton(tr("Assign 8"), false, QPoint(928*ratio, assignButtonRowOffset+(33*ratio)), this, ":/images/switch.png");
    this->assign8_Button->setWhatsThis(tr("Deep editing of the selected effect<br>pressing this button will open an edit page<br>allowing detailed setting of this effects parameters."));

    this->temp1_copy_Button = new customButton(tr("Patch Copy"), false, QPoint(26*ratio, tempRowOffset), this, ":/images/pushbutton.png");
    this->temp1_copy_Button->setWhatsThis(tr("Copy current patch to clipboard<br>pressing this button will save the current patch to a clipboard<br>the clipboard is saved to file and is re-loaded<br>on the next session startup."));
    this->temp1_paste_Button = new customButton(tr("Patch Paste"), false, QPoint(112*ratio, tempRowOffset), this, ":/images/pushbutton.png");
    this->temp1_paste_Button->setWhatsThis(tr("Paste current patch from clipboard<br>pressing this button will load the current patch to a clipboard<br>the clipboard is re-loaded<br>from the previous session copy."));
    this->temp2_copy_Button = new customButton(tr("Patch Copy"), false, QPoint(222*ratio, tempRowOffset), this, ":/images/pushbutton.png");
    this->temp2_copy_Button->setWhatsThis(tr("Copy current patch to clipboard<br>pressing this button will save the current patch to a clipboard<br>the clipboard is saved to file and is re-loaded<br>on the next session startup."));
    this->temp2_paste_Button = new customButton(tr("Patch Paste"), false, QPoint(306*ratio, tempRowOffset), this, ":/images/pushbutton.png");
    this->temp2_paste_Button->setWhatsThis(tr("Paste current patch from clipboard<br>pressing this button will load the current patch to a clipboard<br>the clipboard is re-loaded<br>from the previous session copy."));
    this->temp3_copy_Button = new customButton(tr("Patch Copy"), false, QPoint(417*ratio, tempRowOffset), this, ":/images/pushbutton.png");
    this->temp3_copy_Button->setWhatsThis(tr("Copy current patch to clipboard<br>pressing this button will save the current patch to a clipboard<br>the clipboard is saved to file and is re-loaded<br>on the next session startup."));
    this->temp3_paste_Button = new customButton(tr("Patch Paste"), false, QPoint(501*ratio, tempRowOffset), this, ":/images/pushbutton.png");
    this->temp3_paste_Button->setWhatsThis(tr("Paste current patch from clipboard<br>pressing this button will load the current patch to a clipboard<br>the clipboard is re-loaded<br>from the previous session copy."));
    this->temp4_copy_Button = new customButton(tr("Patch Copy"), false, QPoint(612*ratio, tempRowOffset), this, ":/images/pushbutton.png");
    this->temp4_copy_Button->setWhatsThis(tr("Copy current patch to clipboard<br>pressing this button will save the current patch to a clipboard<br>the clipboard is saved to file and is re-loaded<br>on the next session startup."));
    this->temp4_paste_Button = new customButton(tr("Patch Paste"), false, QPoint(696*ratio, tempRowOffset), this, ":/images/pushbutton.png");
    this->temp4_paste_Button->setWhatsThis(tr("Paste current patch from clipboard<br>pressing this button will load the current patch to a clipboard<br>the clipboard is re-loaded<br>from the previous session copy."));
    this->temp5_copy_Button = new customButton(tr("Patch Copy"), false, QPoint(805*ratio, tempRowOffset), this, ":/images/pushbutton.png");
    this->temp5_copy_Button->setWhatsThis(tr("Copy current patch to clipboard<br>pressing this button will save the current patch to a clipboard<br>the clipboard is saved to file and is re-loaded<br>on the next session startup."));
    this->temp5_paste_Button = new customButton(tr("Patch Paste"), false, QPoint(889*ratio, tempRowOffset), this, ":/images/pushbutton.png");
    this->temp5_paste_Button->setWhatsThis(tr("Paste current patch from clipboard<br>pressing this button will load the current patch to a clipboard<br>the clipboard is re-loaded<br>from the previous session copy."));

    this->undo_Button = new customButton(tr("Undo"), false, QPoint(45*ratio, patchDisplayRowOffset+(110*ratio)), this, ":/images/pushbutton2.png");
    this->undo_Button->setWhatsThis(tr("undo the last edit event"));
    this->undo_Display = new customLabelDisplay(QRect(45*ratio, patchDisplayRowOffset+(94*ratio), 60*ratio, 16*ratio), this);
    this->undo_Display->setMainObjectName("nameMain");
    this->redo_Button = new customButton(tr("Redo"), false, QPoint(110*ratio, patchDisplayRowOffset+(110*ratio)), this, ":/images/pushbutton2.png");
    this->redo_Button->setWhatsThis(tr("redo the last edit event"));
    this->redo_Display = new customLabelDisplay(QRect(110*ratio, patchDisplayRowOffset+(94*ratio), 60*ratio, 16*ratio), this);
    this->redo_Display->setMainObjectName("nameMain");
    this->revert_Button = new customButton(tr("Revert"), false, QPoint(175*ratio, patchDisplayRowOffset+(110*ratio)), this, ":/images/pushbutton2.png");
    this->revert_Button->setWhatsThis(tr("revert patch changes back to last loaded settings and flush undo history"));
    this->initialise_Button = new customButton(tr("Initialize"), false, QPoint(175*ratio, patchDisplayRowOffset+(90*ratio)), this, ":/images/pushbutton2.png");
    this->initialise_Button->setWhatsThis(tr("replace current patch with default initialized settings and flush undo history"));

    SysxIO *sysxIO = SysxIO::Instance();
    QObject::connect(this, SIGNAL(setStatusSymbol(int)), sysxIO, SIGNAL(setStatusSymbol(int)));
    QObject::connect(this, SIGNAL(setStatusProgress(int)), sysxIO, SIGNAL(setStatusProgress(int)));
    QObject::connect(this, SIGNAL(setStatusMessage(QString)), sysxIO, SIGNAL(setStatusMessage(QString)));

    QObject::connect(sysxIO, SIGNAL(notConnectedSignal()), this, SLOT(notConnected()));
    QObject::connect(this, SIGNAL(notConnectedSignal()), this, SLOT(notConnected()));
    QObject::connect(this, SIGNAL(notConnectedSignal()), sysxIO, SIGNAL(closeMidiPorts()));

    QObject::connect(this->parent(), SIGNAL(updateSignal()), this, SLOT(updateDisplay()));
    QObject::connect(this, SIGNAL(updateSignal()), this->parent(), SIGNAL(updateSignal()));

    QObject::connect(this->connectButton, SIGNAL(valueChanged(bool)), this, SLOT(connectSignal(bool)));
    QObject::connect(this->writeButton, SIGNAL(valueChanged(bool)), this, SLOT(writeSignal(bool)));
    QObject::connect(this->autoButton, SIGNAL(valueChanged(bool)), this, SLOT(autosyncSignal(bool)));

    QObject::connect(this->normal_PU_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(normal_PU_buttonSignal(bool)));
    QObject::connect(this->structure_1_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(structure_1_buttonSignal(bool)));
    QObject::connect(this->structure_2_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(structure_2_buttonSignal(bool)));
    QObject::connect(this->modeling_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(modeling_buttonSignal(bool)));
    QObject::connect(this->synth1_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(synth1_buttonSignal(bool)));
    QObject::connect(this->synth2_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(synth2_buttonSignal(bool)));
    QObject::connect(this->amp_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(amp_buttonSignal(bool)));
    QObject::connect(this->ns1_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(ns1_buttonSignal(bool)));
    QObject::connect(this->mod_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(mod_buttonSignal(bool)));
    QObject::connect(this->mfx_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(mfx_buttonSignal(bool)));
    QObject::connect(this->reverb_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(reverb_buttonSignal(bool)));
    QObject::connect(this->delay_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(delay_buttonSignal(bool)));
    QObject::connect(this->chorus_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(chorus_buttonSignal(bool)));
    QObject::connect(this->eq_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(eq_buttonSignal(bool)));
    QObject::connect(this->pedal_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(pedal_buttonSignal(bool)));
    QObject::connect(this->master_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(master_buttonSignal(bool)));
    QObject::connect(this->system_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(system_buttonSignal(bool)));
    QObject::connect(this->ez_edit_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(ez_edit_buttonSignal(bool)));
    QObject::connect(this->ez_edit_Button, SIGNAL(valueChanged(bool)), this, SLOT(autosync_off(bool)));
    QObject::connect(this->assign1_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(assign1_buttonSignal(bool)));
    QObject::connect(this->assign2_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(assign2_buttonSignal(bool)));
    QObject::connect(this->assign3_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(assign3_buttonSignal(bool)));
    QObject::connect(this->assign4_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(assign4_buttonSignal(bool)));
    QObject::connect(this->assign5_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(assign5_buttonSignal(bool)));
    QObject::connect(this->assign6_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(assign6_buttonSignal(bool)));
    QObject::connect(this->assign7_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(assign7_buttonSignal(bool)));
    QObject::connect(this->assign8_Button, SIGNAL(valueChanged(bool)), this->parent(), SIGNAL(assign8_buttonSignal(bool)));

    QObject::connect(this->parent(), SIGNAL(normal_PU_statusSignal(bool)), this->normal_PU_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(structure_1_statusSignal(bool)), this->structure_1_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(structure_2_statusSignal(bool)), this->structure_2_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(modeling_statusSignal(bool)), this->modeling_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(synth1_statusSignal(bool)), this->synth1_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(synth2_statusSignal(bool)), this->synth2_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(amp_statusSignal(bool)), this->amp_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(ns1_statusSignal(bool)), this->ns1_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(mod_statusSignal(bool)), this->mod_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(mfx_statusSignal(bool)), this->mfx_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(reverb_statusSignal(bool)), this->reverb_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(delay_statusSignal(bool)), this->delay_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(chorus_statusSignal(bool)), this->chorus_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(eq_statusSignal(bool)), this->eq_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(assign1_statusSignal(bool)), this->assign1_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(assign2_statusSignal(bool)), this->assign2_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(assign3_statusSignal(bool)), this->assign3_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(assign4_statusSignal(bool)), this->assign4_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(assign5_statusSignal(bool)), this->assign5_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(assign6_statusSignal(bool)), this->assign6_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(assign7_statusSignal(bool)), this->assign7_Button, SLOT(setValue(bool)));
    QObject::connect(this->parent(), SIGNAL(assign8_statusSignal(bool)), this->assign8_Button, SLOT(setValue(bool)));
    QObject::connect(this->temp1_copy_Button, SIGNAL(valueChanged(bool)),  this, SLOT(temp1_copy(bool)));
    QObject::connect(this->temp1_paste_Button, SIGNAL(valueChanged(bool)), this, SLOT(temp1_paste(bool)));
    QObject::connect(this->temp2_copy_Button, SIGNAL(valueChanged(bool)),  this, SLOT(temp2_copy(bool)));
    QObject::connect(this->temp2_paste_Button, SIGNAL(valueChanged(bool)), this, SLOT(temp2_paste(bool)));
    QObject::connect(this->temp3_copy_Button, SIGNAL(valueChanged(bool)),  this, SLOT(temp3_copy(bool)));
    QObject::connect(this->temp3_paste_Button, SIGNAL(valueChanged(bool)), this, SLOT(temp3_paste(bool)));
    QObject::connect(this->temp4_copy_Button, SIGNAL(valueChanged(bool)),  this, SLOT(temp4_copy(bool)));
    QObject::connect(this->temp4_paste_Button, SIGNAL(valueChanged(bool)), this, SLOT(temp4_paste(bool)));
    QObject::connect(this->temp5_copy_Button, SIGNAL(valueChanged(bool)),  this, SLOT(temp5_copy(bool)));
    QObject::connect(this->temp5_paste_Button, SIGNAL(valueChanged(bool)), this, SLOT(temp5_paste(bool)));

    QObject::connect(this->undo_Button, SIGNAL(valueChanged(bool)),  this, SLOT(undo(bool)));
    QObject::connect(this->redo_Button, SIGNAL(valueChanged(bool)),  this, SLOT(redo(bool)));
    QObject::connect(this->revert_Button, SIGNAL(valueChanged(bool)),  this, SLOT(revert(bool)));
    QObject::connect(this->initialise_Button, SIGNAL(valueChanged(bool)),  this, SLOT(initialise(bool)));
    QObject::connect(sysxIO, SIGNAL(undo_Display_Signal(QString)),  this->undo_Display, SLOT(setText(QString)));
    QObject::connect(sysxIO, SIGNAL(redo_Display_Signal(QString)),  this->redo_Display, SLOT(setText(QString)));

    set_temp();
    auto_retry=0;

    if(preferences->getPreferences("Midi", "Source", "device") != "0")  // if source is bluetooth
    {
        QTimer::singleShot(6000, this, SLOT(autoconnect()));  // delay connection start until BLE scan and discovery finished.
    }
    else
    {
        QString midiIn = preferences->getPreferences("Midi", "MidiIn", "device");
        QString midiOut = preferences->getPreferences("Midi", "MidiOut", "device");
        if(!midiIn.isEmpty() && !midiOut.isEmpty())
        {
            QTimer::singleShot(3000, this, SLOT(autoconnect()));  // delay connection start until signals and slots are connected.
        }
        else
        {
            QMessageBox *msgBox = new QMessageBox();
            msgBox->isWindow();
            msgBox->setWindowTitle(deviceType + tr(" FloorBoard"));
            msgBox->setIcon(QMessageBox::Warning);
            msgBox->setTextFormat(Qt::RichText);
            QString msgText;
            msgText.append("<font size='+1'><b>");
            msgText.append(tr("Midi device not selected in Preferences Menu."));
            msgText.append("<b></font><br>");
            msgText.append(tr("Select the GR-55 or a midi adapter from the Preferences USB/Midi menu and press the 'Connect' button"));
            msgBox->setText(msgText);
            msgBox->show();
            QTimer::singleShot(5000, msgBox, SLOT(deleteLater()));
        };
    };
}

QPoint floorBoardDisplay::getPos()
{
    return this->pos;
}

void floorBoardDisplay::setPos(QPoint newPos)
{
    this->move(newPos);
    this->pos = newPos;
}

void floorBoardDisplay::setValueDisplay(QString fxName, QString valueName, QString value)
{
    this->valueDisplay->setMainText(fxName);
    this->valueDisplay->setSubText(valueName, value);
}

void floorBoardDisplay::setPatchDisplay(QString patchName)
{
    SysxIO *sysxIO = SysxIO::Instance();
    if(sysxIO->getFileName() != ":default.syx") // Keep the initial version display if the default.syx is loaded at startup.
    {
        QString fileName = sysxIO->getFileName();
        this->patchDisplay->setMainText(patchName);
        this->patchDisplay->setSubText(fileName.section('/', -1, -1));
        this->patchName = patchName;
    };
    if(sysxIO->getFileName() == ":default.syx")
    {
        sysxIO->setFileName("");
        this->patchName = tr("Empty");
    }
    else
    {
        if(sysxIO->getFileName() == deviceType + tr(" patch"))
        {
            sysxIO->setFileName("");
            if(this->patchLoadError)
            {
                QMessageBox *msgBox = new QMessageBox();
                msgBox->setWindowTitle(deviceType + tr(" FloorBoard"));
                msgBox->setIcon(QMessageBox::Warning);
                msgBox->setTextFormat(Qt::RichText);
                QString msgText;
                msgText.append("<font size='+1'><b>");
                msgText.append(tr("Error while changing banks."));
                msgText.append("<b></font><br>");
                msgText.append(tr("An incorrect patch has been loaded. Please try to load the patch again."));
                msgBox->setText(msgText);
                msgBox->show();
                QTimer::singleShot(3000, msgBox, SLOT(deleteLater()));

                sysxIO->setBank(0);
                sysxIO->setPatch(0);
            };
        };
    };
}

void floorBoardDisplay::setPatchNumDisplay(int bank, int patch)
{
    if(bank > 0)
    {
        SysxIO *sysxIO = SysxIO::Instance();
        if(bank <= bankTotalUser)
        {
            this->patchNumDisplay->resetAllColor();
            this->patchNumDisplay->setSubText(tr("User"));
        }
        else if (bank > bankTotalUser)
        {
            int mode_check = sysxIO->getSourceValue("Structure", "00", "00", "00");     //check for guitar mode
            if(mode_check > 0)
            {
                if(bank>99 && bank<112){ this->patchNumDisplay->setSubText(tr("Lead")); };
                if(bank>111 && bank<124){ this->patchNumDisplay->setSubText(tr("Rhythm")); };
                if(bank>123){ this->patchNumDisplay->setSubText(tr("Other")); };
            }
            else
            {   if(bank>99 && bank<140){ this->patchNumDisplay->setSubText(tr("Lead")); };
                if(bank>139 && bank<180){ this->patchNumDisplay->setSubText(tr("Rhythm")); };
                if(bank>179){ this->patchNumDisplay->setSubText(tr("Other")); };
            };
        };

        QString str;
        if(bank < 100)
        {
            if(bank < 10)
            {
                str.append("0");
            };
            str.append(QString::number(bank, 10));
        }
        else
        {
            int mode_check = sysxIO->getSourceValue("System", "02", "00", "1A");     //check for system guitar mode
            if(mode_check > 0)
            {
                if(bank>99 && bank<112){ bank=bank-99; };
                if(bank>111 && bank<124){ bank=bank-111; };
                if(bank>123){ bank=bank-123; };
            }
            else
            {
                if(bank>99 && bank<140){ bank=bank-99; };
                if(bank>139 && bank<180){ bank=bank-139; };
                if(bank>179){ bank=bank-179; };
            };
            if(bank < 10)
            {
                str.append("0");
            };
            str.append(QString::number(bank, 10));
        };
        str.append(":");
        str.append(QString::number(patch, 10));
        this->patchNumDisplay->setMainText(str, Qt::AlignCenter);
    }
    else
    {
        this->patchNumDisplay->setSubText(tr("Temp"));
        QString str = tr("Buffer");
        this->patchNumDisplay->setMainText(str, Qt::AlignCenter);
    };
}

void floorBoardDisplay::updateDisplay()
{
    SysxIO *sysxIO = SysxIO::Instance();
    QString area = "Structure";
    QList<QString> nameArray = sysxIO->getFileSource(area, nameAddress, "00");
    QString name;
    for(int i=sysxNameOffset;i<(sysxNameOffset+nameLength);i++ )
    {

        QString hexStr = nameArray.at(i);
        bool ok;
        name.append( (char)(hexStr.toInt(&ok, 16)) );
    };

    QString patchName = name.trimmed();
    sysxIO->setCurrentPatchName(patchName);
    if(sysxIO->getRequestName().trimmed() != patchName.trimmed())
    {
        this->patchLoadError = true;
    }
    else
    {
        this->patchLoadError = false;
    };


    this->setPatchDisplay(patchName);
    if(sysxIO->isDevice())
    {
        int bank = sysxIO->getBank();
        int patch = sysxIO->getPatch();
        this->setPatchNumDisplay(bank, patch);
    }
    else
    {
        this->patchNumDisplay->clearAll();
    };
    this->valueDisplay->clearAll();

    if(sysxIO->isDevice() )  // comment out from here
    {
        if(sysxIO->getBank() > 99)
        {
            this->writeButton->setBlink(false);
            this->writeButton->setValue(true);
        }
        else
        {
            this->writeButton->setBlink(false);
            this->writeButton->setValue(true);
        };
        int bank = sysxIO->getBank();
        int patch = sysxIO->getPatch();
        this->setPatchNumDisplay(bank, patch);
    }
    else if(sysxIO->getBank() != 0)
    {
        if(sysxIO->isConnected())
        {
            this->writeButton->setBlink(false);
            this->writeButton->setValue(false);
        };
        int bank = sysxIO->getBank();
        int patch = sysxIO->getPatch();
        this->setPatchNumDisplay(bank, patch);
    }
    else
    {
        patchNumDisplay->clearAll();
        this->writeButton->setBlink(false);
        this->writeButton->setValue(false);
    };
}

void floorBoardDisplay::autoconnect()
{
    SysxIO *sysxIO = SysxIO::Instance();
    if(sysxIO->deviceReady())
    {
        emit setStatusSymbol(2);
        emit setStatusMessage(tr("Connecting"));
        this->connectButton->setText("Connecting");

        this->connectButton->setBlink(true);
        sysxIO->setDeviceReady(false); // Reserve the device for interaction.

        QObject::disconnect(sysxIO, SIGNAL(sysxReply(QString)));
        QObject::connect(sysxIO, SIGNAL(sysxReply(QString)),
                         this, SLOT(autoConnectionResult(QString)));
        //qDebug() << "floorBoardDisplay::autoConnect()";
        sysxIO->sendSysx(idRequestString); // GR-55 Identity Request.
    }
    else
    {
        notConnected();
        sysxIO->setNoError(true);		// Reset the error status (else we could never retry :) ).
    };
}

void floorBoardDisplay::autoConnectionResult(QString sysxMsg)
{
    SysxIO *sysxIO = SysxIO::Instance();
    QObject::disconnect(sysxIO, SIGNAL(sysxReply(QString)),
                        this, SLOT(autoConnectionResult(QString)));

    sysxIO->setDeviceReady(true); // Free the device after finishing interaction.
    if(sysxIO->noError())
    {
        if(sysxMsg.contains(idReplyPatern))
        {
            this->connectButton->setBlink(false);
            this->connectButton->setValue(true);
            sysxIO->setConnected(true);
            emit connectedSignal();
            this->connectButton->setText("On Line");

            if(sysxIO->getBank() != 0)
            {
                this->writeButton->setBlink(false);
                this->writeButton->setValue(false);
            };
        }
        else
        {
            this->connectButton->setBlink(false);
            this->connectButton->setValue(false);
            sysxIO->setConnected(false);
            this->connectButton->setText("Connect");
            if(auto_retry<4)
            {
                auto_retry++;
                QTimer::singleShot(2000, this, SLOT(autoconnect()));
            };
        };
    }
    else
    {
        notConnected();
        sysxIO->setNoError(true);		// Reset the error status (else we could never retry :) ).
        this->connectButton->setText("Connect");
        if(auto_retry<4)
        {
            auto_retry++;
            QTimer::singleShot(2000, this, SLOT(autoconnect()));
        };
    };
}

void floorBoardDisplay::undo(bool value)
{
    Q_UNUSED(value);
        SysxIO *sysxIO = SysxIO::Instance();
        sysxIO->history("undo");
}

void floorBoardDisplay::redo(bool value)
{
    Q_UNUSED(value);
        SysxIO *sysxIO = SysxIO::Instance();
        sysxIO->history("redo");
}

void floorBoardDisplay::revert(bool value)
{
    Q_UNUSED(value);
        SysxIO *sysxIO = SysxIO::Instance();
        sysxIO->history("revert");
}

void floorBoardDisplay::initialise(bool value)
{
    Q_UNUSED(value);
        SysxIO *sysxIO = SysxIO::Instance();
        sysxIO->history("initialise");
}

void floorBoardDisplay::set_temp()
{   
    SysxIO *sysxIO = SysxIO::Instance();
    QByteArray data;

    QFile file1("temp-1.syx");   // Read the sysx file .
    if (file1.open(QIODevice::ReadOnly))
    {
        data = file1.readAll();
    };

    QString sysxBuffer = data.toHex().toUpper();
    if( data.size() == fullPatchSize)
    {
        QString patchText;
        char r;
        int a = sysxNameOffset; // locate patch text start position from the start of the file
        for (int b=0;b<nameLength;b++)
        {
            r = (char)data[a+b];
            patchText.append(r);         // extract the text characters from the current patch name.
        };
        this->temp1Display->setMainText(patchText, Qt::AlignCenter);
        sysxIO->temp1_sysxMsg = sysxBuffer;
    };

    data.clear();
    QFile file2("temp-2.syx");   // Read the sysx file .
    if (file2.open(QIODevice::ReadOnly))
    {
        data = file2.readAll();
    };

    sysxBuffer = data.toHex().toUpper();
    if( data.size() == fullPatchSize)
    {
        QString patchText;
        char r;
        int a = sysxNameOffset; // locate patch text start position from the start of the file
        for (int b=0;b<nameLength;b++)
        {
            r = (char)data[a+b];
            patchText.append(r);         // extract the text characters from the current patch name.
        };
        this->temp2Display->setMainText(patchText, Qt::AlignCenter);
        sysxIO->temp2_sysxMsg = sysxBuffer;
    };

    data.clear();
    QFile file3("temp-3.syx");
    if (file3.open(QIODevice::ReadOnly))
    {
        data = file3.readAll();
    };
    sysxBuffer = data.toHex().toUpper();
    if( data.size() == fullPatchSize)
    {
        QString patchText;
        char r;
        int a = sysxNameOffset; // locate patch text start position from the start of the file
        for (int b=0;b<nameLength;b++)
        {
            r = (char)data[a+b];
            patchText.append(r);         // extract the text characters from the current patch name.
        };
        this->temp3Display->setMainText(patchText, Qt::AlignCenter);
        sysxIO->temp3_sysxMsg = sysxBuffer;
    };

    data.clear();
    QFile file4("temp-4.syx");   // Read the sysx file .
    if (file4.open(QIODevice::ReadOnly))
    {
        data = file4.readAll();
    };

    sysxBuffer = data.toHex().toUpper();
    if( data.size() == fullPatchSize)
    {
        QString patchText;
        char r;
        int a = sysxNameOffset; // locate patch text start position from the start of the file
        for (int b=0;b<nameLength;b++)
        {
            r = (char)data[a+b];
            patchText.append(r);         // extract the text characters from the current patch name.
        };
        this->temp4Display->setMainText(patchText, Qt::AlignCenter);
        sysxIO->temp4_sysxMsg = sysxBuffer;
    };

    data.clear();
    QFile file5("temp-5.syx");   // Read the sysx file .
    if (file5.open(QIODevice::ReadOnly))
    {
        data = file5.readAll();
    };

    sysxBuffer = data.toHex().toUpper();
    if( data.size() == fullPatchSize)
    {
        QString patchText;
        char r;
        int a = sysxNameOffset; // locate patch text start position from the start of the file
        for (int b=0;b<nameLength;b++)
        {
            r = (char)data[a+b];
            patchText.append(r);         // extract the text characters from the current patch name.
        };
        this->temp5Display->setMainText(patchText, Qt::AlignCenter);
        sysxIO->temp5_sysxMsg = sysxBuffer;
    };
}

void floorBoardDisplay::temp1_copy(bool value)
{
    Q_UNUSED(value);
    SysxIO *sysxIO = SysxIO::Instance();

    QString sysxMsg;
    QList< QList<QString> > patchData = sysxIO->getFileSource().hex; // Get the loaded patch data.
    QString addr1 = tempBulkWrite;  // temp address
    QString addr2 = QString::number(0, 16).toUpper();

    for(int i=0;i<patchData.size();++i)
    {
        QList<QString> data = patchData.at(i);
        for(int x=0;x<data.size();++x)
        {
            QString hex;
            if(x == sysxAddressOffset)
            { hex = addr1; }
            else if(x == sysxAddressOffset + 1)
            {	hex = addr2; }
            else
            {	hex = data.at(x);	};
            if (hex.length() < 2) hex.prepend("0");
            sysxMsg.append(hex);
        };
    };
    if( sysxMsg.size()/2 == fullPatchSize)
    {
        this->patchName = sysxIO->getCurrentPatchName();
        this->temp1Display->setMainText(patchName, Qt::AlignCenter);
        sysxIO->temp1_sysxMsg = sysxMsg;
        save_temp("temp-1.syx", sysxMsg);
    }
    else
    {
        QApplication::beep();
        QString size = QString::number(sysxMsg.size()/2, 10);
        sysxIO->emitStatusdBugMessage(tr("in-consistant patch data detected ") + size + tr("bytes: re-save or re-load file to correct"));
    };
}

void floorBoardDisplay::temp1_paste(bool value)
{
    Q_UNUSED(value);
    SysxIO *sysxIO = SysxIO::Instance();
    this->temp1_sysxMsg = sysxIO->temp1_sysxMsg;
    if (!temp1_sysxMsg.isEmpty())
    {
        SysxIO *sysxIO = SysxIO::Instance();
        sysxIO->setFileSource("patch", temp1_sysxMsg);
        sysxIO->history("clear");
        sysxIO->patchHistory.clear();
        sysxIO->patchHistory.append(temp1_sysxMsg);
        if(sysxIO->isConnected()) { sysxIO->writeToBuffer(); };
        emit updateSignal();
        if(sysxIO->isConnected()) {sysxIO->writeToBuffer();};
    }
    else
    {
        QApplication::beep();
        sysxIO->emitStatusdBugMessage(tr("patch must be copied to clipboard first"));
    };
}

void floorBoardDisplay::temp2_copy(bool value)
{
    Q_UNUSED(value);
    SysxIO *sysxIO = SysxIO::Instance();

    QString sysxMsg;
    QList< QList<QString> > patchData = sysxIO->getFileSource().hex; // Get the loaded patch data.
    QString addr1 = tempBulkWrite;  // temp address
    QString addr2 = QString::number(0, 16).toUpper();

    for(int i=0;i<patchData.size();++i)
    {
        QList<QString> data = patchData.at(i);
        for(int x=0;x<data.size();++x)
        {
            QString hex;
            if(x == sysxAddressOffset)
            { hex = addr1; }
            else if(x == sysxAddressOffset + 1)
            {	hex = addr2; }
            else
            {	hex = data.at(x);	};
            if (hex.length() < 2) hex.prepend("0");
            sysxMsg.append(hex);
        };
    };
    if( sysxMsg.size()/2 == fullPatchSize)
    {
        this->patchName = sysxIO->getCurrentPatchName();
        this->temp2Display->setMainText(patchName, Qt::AlignCenter);
        sysxIO->temp2_sysxMsg = sysxMsg;
        save_temp("temp-2.syx", sysxMsg);
    }
    else
    {
        QApplication::beep();
        QString size = QString::number(sysxMsg.size()/2, 10);
        sysxIO->emitStatusdBugMessage(tr("in-consistant patch data detected ") + size + tr("bytes: re-save or re-load file to correct"));
    };
}

void floorBoardDisplay::temp2_paste(bool value)
{
    Q_UNUSED(value);
    SysxIO *sysxIO = SysxIO::Instance();
    this->temp2_sysxMsg = sysxIO->temp2_sysxMsg;
    if (!temp2_sysxMsg.isEmpty())
    {
        SysxIO *sysxIO = SysxIO::Instance();
        sysxIO->setFileSource("patch", temp2_sysxMsg);
        sysxIO->history("clear");
        sysxIO->patchHistory.clear();
        sysxIO->patchHistory.append(temp2_sysxMsg);
        if(sysxIO->isConnected()) { sysxIO->writeToBuffer(); };
        emit updateSignal();
        if(sysxIO->isConnected()) {sysxIO->writeToBuffer();};
    }
    else
    {
        QApplication::beep();
        sysxIO->emitStatusdBugMessage(tr("patch must be copied to clipboard first"));
    };
}

void floorBoardDisplay::temp3_copy(bool value)
{
    Q_UNUSED(value);
    SysxIO *sysxIO = SysxIO::Instance();

    QString sysxMsg;
    QList< QList<QString> > patchData = sysxIO->getFileSource().hex; // Get the loaded patch data.
    QString addr1 = tempBulkWrite;  // temp address
    QString addr2 = QString::number(0, 16).toUpper();

    for(int i=0;i<patchData.size();++i)
    {
        QList<QString> data = patchData.at(i);
        for(int x=0;x<data.size();++x)
        {
            QString hex;
            if(x == sysxAddressOffset)
            { hex = addr1; }
            else if(x == sysxAddressOffset + 1)
            {	hex = addr2; }
            else
            {	hex = data.at(x);	};
            if (hex.length() < 2) hex.prepend("0");
            sysxMsg.append(hex);
        };
    };
    if( sysxMsg.size()/2 == fullPatchSize)
    {
        this->patchName = sysxIO->getCurrentPatchName();
        this->temp3Display->setMainText(patchName, Qt::AlignCenter);
        sysxIO->temp3_sysxMsg = sysxMsg;
        save_temp("temp-3.syx", sysxMsg);
    }
    else
    {
        QApplication::beep();
        QString size = QString::number(sysxMsg.size()/2, 10);
        sysxIO->emitStatusdBugMessage(tr("in-consistant patch data detected ") + size + tr("bytes: re-save or re-load file to correct"));
    };
}

void floorBoardDisplay::temp3_paste(bool value)
{
    Q_UNUSED(value);
    SysxIO *sysxIO = SysxIO::Instance();
    this->temp3_sysxMsg = sysxIO->temp3_sysxMsg;
    if (!temp3_sysxMsg.isEmpty())
    {
        SysxIO *sysxIO = SysxIO::Instance();
        sysxIO->setFileSource("patch", temp3_sysxMsg);
        sysxIO->history("clear");
        sysxIO->patchHistory.clear();
        sysxIO->patchHistory.append(temp3_sysxMsg);
        if(sysxIO->isConnected()) { sysxIO->writeToBuffer(); };
        emit updateSignal();
        if(sysxIO->isConnected()) {sysxIO->writeToBuffer();};
    }
    else
    {
        QApplication::beep();
        sysxIO->emitStatusdBugMessage(tr("patch must be copied to clipboard first"));
    };
}

void floorBoardDisplay::temp4_copy(bool value)
{
    Q_UNUSED(value);
    SysxIO *sysxIO = SysxIO::Instance();

    QString sysxMsg;
    QList< QList<QString> > patchData = sysxIO->getFileSource().hex; // Get the loaded patch data.
    QString addr1 = tempBulkWrite;  // temp address
    QString addr2 = QString::number(0, 16).toUpper();

    for(int i=0;i<patchData.size();++i)
    {
        QList<QString> data = patchData.at(i);
        for(int x=0;x<data.size();++x)
        {
            QString hex;
            if(x == sysxAddressOffset)
            { hex = addr1; }
            else if(x == sysxAddressOffset + 1)
            {	hex = addr2; }
            else
            {	hex = data.at(x);	};
            if (hex.length() < 2) hex.prepend("0");
            sysxMsg.append(hex);
        };
    };
    if( sysxMsg.size()/2 == fullPatchSize)
    {
        this->patchName = sysxIO->getCurrentPatchName();
        this->temp4Display->setMainText(patchName, Qt::AlignCenter);
        sysxIO->temp4_sysxMsg = sysxMsg;
        save_temp("temp-4.syx", sysxMsg);
    }
    else
    {
        QApplication::beep();
        QString size = QString::number(sysxMsg.size()/2, 10);
        sysxIO->emitStatusdBugMessage(tr("in-consistant patch data detected ") + size + tr("bytes: re-save or re-load file to correct"));
    };
}

void floorBoardDisplay::temp4_paste(bool value)
{
    Q_UNUSED(value);
    SysxIO *sysxIO = SysxIO::Instance();
    this->temp4_sysxMsg = sysxIO->temp4_sysxMsg;
    if (!temp4_sysxMsg.isEmpty())
    {
        SysxIO *sysxIO = SysxIO::Instance();
        sysxIO->setFileSource("patch", temp4_sysxMsg);
        sysxIO->history("clear");
        sysxIO->patchHistory.clear();
        sysxIO->patchHistory.append(temp4_sysxMsg);
        if(sysxIO->isConnected()) {sysxIO->writeToBuffer();};
        emit updateSignal();
        if(sysxIO->isConnected()) {sysxIO->writeToBuffer();};
    }
    else
    {
        QApplication::beep();
        sysxIO->emitStatusdBugMessage(tr("patch must be copied to clipboard first"));
    };
}

void floorBoardDisplay::temp5_copy(bool value)
{
    Q_UNUSED(value);
    SysxIO *sysxIO = SysxIO::Instance();

    QString sysxMsg;
    QList< QList<QString> > patchData = sysxIO->getFileSource().hex; // Get the loaded patch data.
    QString addr1 = tempBulkWrite;  // temp address
    QString addr2 = QString::number(0, 16).toUpper();

    for(int i=0;i<patchData.size();++i)
    {
        QList<QString> data = patchData.at(i);
        for(int x=0;x<data.size();++x)
        {
            QString hex;
            if(x == sysxAddressOffset)
            { hex = addr1; }
            else if(x == sysxAddressOffset + 1)
            {	hex = addr2; }
            else
            {	hex = data.at(x);	};
            if (hex.length() < 2) hex.prepend("0");
            sysxMsg.append(hex);
        };
    };
    if( sysxMsg.size()/2 == fullPatchSize)
    {
        this->patchName = sysxIO->getCurrentPatchName();
        this->temp5Display->setMainText(patchName, Qt::AlignCenter);
        sysxIO->temp5_sysxMsg = sysxMsg;
        save_temp("temp-5.syx", sysxMsg);
    } else {
        QApplication::beep();
        QString size = QString::number(sysxMsg.size()/2, 10);
        sysxIO->emitStatusdBugMessage(tr("in-consistant patch data detected ") + size + tr("bytes: re-save or re-load file to correct"));
    };
}

void floorBoardDisplay::temp5_paste(bool value)
{
    Q_UNUSED(value);
    SysxIO *sysxIO = SysxIO::Instance();
    this->temp5_sysxMsg = sysxIO->temp5_sysxMsg;
    if (!temp5_sysxMsg.isEmpty())
    {
        SysxIO *sysxIO = SysxIO::Instance();
        sysxIO->setFileSource("patch", temp5_sysxMsg);
        sysxIO->history("clear");
        sysxIO->patchHistory.clear();
        sysxIO->patchHistory.append(temp5_sysxMsg);
        if(sysxIO->isConnected()) {sysxIO->writeToBuffer();};
        emit updateSignal();
        if(sysxIO->isConnected()) {sysxIO->writeToBuffer();};
    }
    else
    {
        QApplication::beep();
        sysxIO->emitStatusdBugMessage(tr("patch must be copied to clipboard first"));
    };
}

void floorBoardDisplay::save_temp(QString fileName, QString sysxMsg)
{
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly))
    {
        QByteArray out;
        QString data = sysxMsg;
        int x = data.size()/2;
        for (int a=0;a<x;++a)
        {
            QString str = data.at(a*2);
            str.append(data.at((a*2)+1));
            bool ok;
            out.append((char)str.toInt(&ok, 16));
        };
        file.write(out);
    };
}

void floorBoardDisplay::connectSignal(bool value)
{
    SysxIO *sysxIO = SysxIO::Instance();
    this->connectButtonActive = value;
    if(connectButtonActive == true && sysxIO->deviceReady())
    {
        emit setStatusSymbol(2);
        emit setStatusMessage(tr("Connecting"));

        this->connectButton->setBlink(true);
        sysxIO->setDeviceReady(false); // Reserve the device for interaction.

        QObject::disconnect(sysxIO, SIGNAL(sysxReply(QString)));
        QObject::connect(sysxIO, SIGNAL(sysxReply(QString)),
                         this, SLOT(connectionResult(QString)));

        sysxIO->sendSysx(idRequestString); // GR55 Identity Request.
    }
    else
    {
        notConnected();
        sysxIO->setNoError(true);		// Reset the error status (else we could never retry :) ).
        this->connectButton->setText("Connect");
    };
}

void floorBoardDisplay::connectionResult(QString sysxMsg)
{
    SysxIO *sysxIO = SysxIO::Instance();
    QObject::disconnect(sysxIO, SIGNAL(sysxReply(QString)),
                        this, SLOT(connectionResult(QString)));

    sysxIO->setDeviceReady(true); // Free the device after finishing interaction.

    //DeBugGING OUTPUT
    Preferences *preferences = Preferences::Instance(); // Load the preferences.
    if(preferences->getPreferences("Midi", "DBug", "bool")=="true")
    {
        this->connectButton->setBlink(false);
        this->connectButton->setValue(true);
        this->connectButton->setText("Debug Mode");
        sysxIO->setConnected(true);
        emit connectedSignal();
        emit setStatusMessage(tr("Ready"));

        if(sysxIO->getBank() != 0)
        {
            this->writeButton->setBlink(false);
            this->writeButton->setValue(false);
        };
    }

    else if(sysxIO->noError())
    {
        if(sysxMsg.contains(idReplyPatern) && connectButtonActive == true)
        {
            this->connectButton->setBlink(false);
            this->connectButton->setValue(true);
            sysxIO->setConnected(true);
            emit connectedSignal();

            if(sysxIO->getBank() != 0)
            {
                this->writeButton->setBlink(false);
                this->writeButton->setValue(false);
            };
            this->connectButton->setText("On Line");
        }
        else if(!sysxMsg.isEmpty())
        {
            this->connectButton->setBlink(false);
            this->connectButton->setValue(false);
            sysxIO->setConnected(false);
            this->connectButton->setText("Connect");

            QMessageBox *msgBox = new QMessageBox();
            msgBox->setWindowTitle(deviceType + tr(" FloorBoard connection Error !!"));
            msgBox->setIcon(QMessageBox::Warning);
            msgBox->setTextFormat(Qt::RichText);
            QString msgText;
            msgText.append("<font size='+1'><b>");
            msgText.append(tr("The device connected is not a ROLAND ") + deviceType + tr(" Guitar Synthesizer."));
            if (sysxMsg.contains(idRequestString))
            {msgText.append(tr("<br>Midi loopback detected, ensure midi device 'thru' is switched off.")); };
            msgText.append("<b></font>");
            msgBox->setText(msgText);
            msgBox->show();
            QTimer::singleShot(3000, msgBox, SLOT(deleteLater()));
            notConnected();

            emit setStatusSymbol(0);
            emit setStatusProgress(0);
            emit setStatusMessage(tr("Not connected"));
        }
        else
        {
            this->connectButton->setBlink(false);
            this->connectButton->setValue(false);
            this->connectButton->setText("Connect");
            sysxIO->setConnected(false);

            QMessageBox *msgBox = new QMessageBox();
            msgBox->setWindowTitle(deviceType + tr(" FloorBoard connection Error !!"));
            msgBox->setIcon(QMessageBox::Warning);
            msgBox->setTextFormat(Qt::RichText);
            QString msgText;
            msgText.append("<font size='+1'><b>");
            msgText.append(tr("The ROLAND ") + deviceType + tr(" Guitar Synth was not found."));
            msgText.append(tr("<br><br>Ensure correct midi device is selected in Menu, "));
            msgText.append(tr("<br>ROLAND drivers are installed and the GR-55 is switched on,"));
            msgText.append("<b></font><br>");
            msgBox->setText(msgText);
            msgBox->show();
            QTimer::singleShot(3000, msgBox, SLOT(deleteLater()));

            notConnected();

            emit setStatusSymbol(0);
            emit setStatusProgress(0);
            emit setStatusMessage(tr("Not connected"));
        };
    }
    else
    {
        notConnected();
        sysxIO->setNoError(true);		// Reset the error status (else we could never retry :) ).
        this->connectButton->setText("Connect");
    };
}

void floorBoardDisplay::writeSignal(bool)
{
    autosync_off(true);
    this->writeButton->setValue(true);
    this->writeButton->setBlink(true);
    SysxIO *sysxIO = SysxIO::Instance();

    if(sysxIO->isConnected()/* && sysxIO->deviceReady()*/) /* Check if we are connected and if the device is free. */
    {        
        patchWriteDialog *writeDialog = new patchWriteDialog();
        QObject::connect(writeDialog, SIGNAL(fileUpdateSignal()), this->initPatch, SLOT(updateCombo()));
        writeDialog->show();
    };
    this->writeButton->setBlink(false);
    this->writeButton->setValue(false);
}

void floorBoardDisplay::writeToBuffer()
{

}

void floorBoardDisplay::writeToMemory()
{

}

void floorBoardDisplay::autosync_off(bool value)
{
    Q_UNUSED(value);
    autosyncTimer->stop();
    this->autoButton->setBlink(false);
    this->autoButton->setValue(false);
    emit setStatusMessage(tr("Ready"));
}

void floorBoardDisplay::autosyncSignal(bool value)
{
    SysxIO *sysxIO = SysxIO::Instance();
    this->autosyncButtonActive = value;
    if(autosyncButtonActive == true  && sysxIO->isConnected())
    {
        autosyncTimer->start(2000);
        autosync();
    }
    else
    {
        autosyncTimer->stop();
        this->autoButton->setBlink(false);
        this->autoButton->setValue(false);
        emit setStatusMessage(tr("Ready"));
    };
}

void floorBoardDisplay::autosync()
{
    SysxIO *sysxIO = SysxIO::Instance();
    if(autosyncButtonActive == true && sysxIO->deviceReady() && sysxIO->isConnected())
    {

        emit setStatusSymbol(2);
        emit setStatusMessage(tr("Auto Sync"));

        this->autoButton->setBlink(true);
        sysxIO->setDeviceReady(false); // Reserve the device for interaction.

        QObject::disconnect(sysxIO, SIGNAL(sysxReply(QString)));
        QObject::connect(sysxIO, SIGNAL(sysxReply(QString)),
                         this, SLOT(autosyncResult(QString)));

        sysxIO->requestPatch(0, 0); // GT100 patch request from temorary buffer memory.
    };
}

void floorBoardDisplay::autosyncResult(QString sysxMsg)
{
    SysxIO *sysxIO = SysxIO::Instance();
    QObject::disconnect(sysxIO, SIGNAL(sysxReply(QString)),
                        this, SLOT(autosyncResult(QString)));

    sysxIO->setDeviceReady(true); // Free the device after finishing interaction.
    this->autoButton->setBlink(false);
    sysxMsg = sysxMsg.remove(" ").toUpper();       /* TRANSLATE SYSX MESSAGE FORMAT to 128 byte data blocks */
    if (sysxMsg.size()/2 == patchReplySize){
        QString header = "F0411000005312";
        QString footer ="00F7";
        QString addressMsb = sysxMsg.mid(14,4);    //  copy patch address MSB.
        QString part1 = sysxMsg.mid(22, 256);      //  copy 128 bytes of address 00 data .
        part1.prepend("0000").prepend(addressMsb).prepend(header).append(footer);   //add LSB + MSB address, header and footer.
        QString part2 = sysxMsg.mid(278, 256);     // copy 114 bytes of address 01 data.
        part2.prepend("0100").prepend(addressMsb).prepend(header).append(footer); //add LSB + MSB address, header and footer.
        QString part3 = sysxMsg.mid(534, 156);     //  copy 78 bytes of address 02 data .
        part3.prepend("0200").prepend(addressMsb).prepend(header).append(footer);  //add LSB + MSB address, header and footer.
        QString part4 = sysxMsg.mid(716, 256);    //  copy 128 bytes of address 03 data .
        part4.prepend("0300").prepend(addressMsb).prepend(header).append(footer);  //add LSB + MSB address, header and footer.
        QString part5 = sysxMsg.mid(972, 256);    // copy 114 bytes of address 04 data.
        part5.prepend("0400").prepend(addressMsb).prepend(header).append(footer); //add LSB + MSB address, header and footer.
        QString part6 = sysxMsg.mid(1228, 36);    // copy 18 bytes of address 05 data.
        part6.prepend("0500").prepend(addressMsb).prepend(header).append(footer); //add LSB + MSB address, header and footer.
        QString part7 = sysxMsg.mid(1290, 60);    // copy 30 bytes of address 06 data.
        part7.prepend("0600").prepend(addressMsb).prepend(header).append(footer); //add LSB + MSB address, header and footer.
        QString part8 = sysxMsg.mid(1376, 250);   //  copy 125 bytes of address 07 data .
        part8.prepend("0700").prepend(addressMsb).prepend(header).append(footer); //add LSB + MSB address, header and footer.
        QString part9 = sysxMsg.mid(1652, 256);   //  copy 128 bytes of address 10 data .
        part9.prepend("1000").prepend(addressMsb).prepend(header).append(footer); //add LSB + MSB address, header and footer.
        QString part10 = sysxMsg.mid(1908,172);   //  copy 86 bytes of address 11 data .
        part10.prepend("1100").prepend(addressMsb).prepend(header).append(footer); //add LSB + MSB address, header and footer.
        QString part11 = sysxMsg.mid(2106, 70);    //  copy 35 bytes of address 20 data .
        part11.prepend("2000").prepend(addressMsb).prepend(header).append(footer); //add LSB + MSB address, header and footer.
        QString part12 = sysxMsg.mid(2202, 70);    //  copy 35 bytes of address 21 data .
        part12.prepend("2100").prepend(addressMsb).prepend(header).append(footer); //add LSB + MSB address, header and footer.
        QString part13 = sysxMsg.mid(2298, 104);   //  copy 52 bytes of address 30 data .
        part13.prepend("3000").prepend(addressMsb).prepend(header).append(footer);  //add LSB + MSB address, header and footer.
        QString part14 = sysxMsg.mid(2428, 104);   //  copy 52 bytes of address 31 data .
        part14.prepend("3100").prepend(addressMsb).prepend(header).append(footer); //add LSB + MSB address, header and footer.

        sysxMsg = "";
        sysxMsg.append(part1).append(part2).append(part3).append(part4).append(part5).append(part6).append(part7)
            .append(part8).append(part9).append(part10).append(part11).append(part12).append(part13).append(part14);

        QString reBuild = "";       /* Add correct checksum to patch strings */
        QString sysxEOF = "";
        QString hex = "";
        int msgLength = sysxMsg.length()/2;
        for(int i=0;i<msgLength*2;++i)
        {
            hex.append(sysxMsg.mid(i*2, 2));
            sysxEOF = (sysxMsg.mid((i*2)+4, 2));
            if (sysxEOF == "F7")
            {
                int dataSize = 0; bool ok;
                for(int h=checksumOffset;h<hex.size()-1;++h)
                { dataSize += hex.mid(h*2, 2).toInt(&ok, 16); };
                QString base = "80";                       // checksum calculate.
                unsigned int sum = dataSize % base.toInt(&ok, 16);
                if(sum!=0) { sum = base.toInt(&ok, 16) - sum; };
                QString checksum = QString::number(sum, 16).toUpper();
                if(checksum.length()<2) {checksum.prepend("0");};
                hex.append(checksum);
                hex.append("F7");
                reBuild.append(hex);
                hex = "";
                sysxEOF = "";
                i=i+2;
            };
        };
        sysxMsg = reBuild.simplified().toUpper().remove("0X").remove(" ");

        QList< QList<QString> > patchData = sysxIO->getFileSource().hex; // Get the loaded patch data.
        QString current_data;
        for(int i=0;i<patchData.size();++i)
        {
            QList<QString> data = patchData.at(i);
            for(int x=0;x<data.size();++x)
            {
                QString hex = data.at(x);
                if (hex.length() < 2) hex.prepend("0");
                current_data.append(hex);
            };
        };
        if(sysxMsg != current_data)
        {
            sysxIO->setFileSource("Structure", sysxMsg);		// Set the source to the data received.
            sysxIO->setDevice(true);				// Patch received from the device so this is set to true.
            sysxIO->setSyncStatus(true);			// We can't be more in sync than right now! :)
            emit updateSignal();
        };
    };
}

void floorBoardDisplay::patchChangeFailed()
{
    SysxIO *sysxIO = SysxIO::Instance();
    sysxIO->setBank(sysxIO->getLoadedBank());
    sysxIO->setPatch(sysxIO->getLoadedPatch());
    setPatchNumDisplay(sysxIO->getLoadedBank(), sysxIO->getLoadedPatch());
}

void floorBoardDisplay::resetDevice(QString sysxMsg)
{
    Q_UNUSED(sysxMsg);
    SysxIO *sysxIO = SysxIO::Instance();
    QObject::disconnect(sysxIO, SIGNAL(sysxReply(QString)), this, SLOT(resetDevice(QString)));

    if(sysxIO->getBank() != sysxIO->getLoadedBank() || sysxIO->getPatch() != sysxIO->getLoadedPatch())
    {
        sysxIO->setLoadedBank(sysxIO->getBank());
        sysxIO->setLoadedPatch(sysxIO->getPatch());
    };

    sysxIO->setDeviceReady(true);	// Free the device after finishing interaction.
    qApp->restoreOverrideCursor ();
}

void floorBoardDisplay::patchSelectSignal(int bank, int patch)
{
    SysxIO *sysxIO = SysxIO::Instance();
    if(blinkCount == 0)
    {
        currentSyncStatus = sysxIO->getSyncStatus();
        sysxIO->setSyncStatus(false);
        writeButton->setBlink(false);
    };

    sysxIO->setBank(bank);
    sysxIO->setPatch(patch);

    if(blinkCount == 0)
    {
        QObject::connect(timer, SIGNAL(timeout()), this, SLOT(blinkSellectedPatch()));
        timer->start(sellectionBlinkInterval);
    }
    else
    {
        blinkCount = 0;
    };
}

void floorBoardDisplay::blinkSellectedPatch(bool active)
{
    SysxIO *sysxIO = SysxIO::Instance();
    int bank = sysxIO->getBank();
    int patch = sysxIO->getPatch();

    if(active && blinkCount <= (sellectionBlinks * 2) - 1)
    {
        if(blinkCount % 2 == 0)
        {
            this->patchNumDisplay->clearAll();
        }
        else
        {
            setPatchNumDisplay(bank, patch);
        };
        blinkCount++;
    }
    else
    {
        QObject::disconnect(timer, SIGNAL(timeout()), this, SLOT(blinkSellectedPatch()));
        timer->stop();
        blinkCount = 0;
        sysxIO->setSyncStatus(currentSyncStatus);
        if(currentSyncStatus || sysxIO->getLoadedBank() == 0)
        {
            writeButton->setBlink(false);
        };
        setPatchNumDisplay(bank,patch);
    };
    emit setStatusSymbol(1);
}

void floorBoardDisplay::patchLoadSignal(int bank, int patch)
{
    blinkSellectedPatch(false);
    SysxIO *sysxIO = SysxIO::Instance();
    sysxIO->setBank(bank);
    sysxIO->setPatch(patch);
}

void floorBoardDisplay::notConnected()
{
    this->connectButton->setBlink(false);
    this->connectButton->setValue(false);
    this->writeButton->setBlink(false);
    this->autosyncTimer->stop();
    this->autoButton->setBlink(false);
    this->autoButton->setValue(false);
    this->writeButton->setValue(false);

    SysxIO *sysxIO = SysxIO::Instance();
    sysxIO->setConnected(false);
    sysxIO->setSyncStatus(false);
    sysxIO->setDeviceReady(true);	// Free the device after finishing interaction.

    emit setStatusSymbol(0);
    emit setStatusProgress(0);
    emit setStatusMessage(tr("Not connected"));
    emit sysxIO->closeMidiPorts();
}

void floorBoardDisplay::valueChanged(bool value, QString hex1, QString hex2, QString hex3)
{
    Q_UNUSED(value);
    Q_UNUSED(hex1);
    Q_UNUSED(hex2);
    Q_UNUSED(hex3);
}


