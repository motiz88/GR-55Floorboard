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

#include "stompbox_dd.h"

stompbox_dd::stompbox_dd(QWidget *parent)
    : stompBox(parent)
{
    /* DELAY */
    setImage(":/images/dd.png");
    setLSB("06", "05");
    setKnob1("06", "00", "0B");
    setKnob2("06", "00", "0A");
    setComboBox("06", "00", "06");
    setSwitch("06", "00", "05");
    editDetails()->patchPos(1404, 14, "06", "05"); //correct
    setEditPages();
}

void stompbox_dd::updateSignal()
{
    updateKnob1("06", "00", "0B");
    updateKnob2("06", "00", "0A");
    updateComboBox("06", "00", "06");
    updateSwitch("06", "00", "05");
}

void stompbox_dd::setEditPages()
{
    editDetails()->page()->newGroupBox("Effect");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "06", "00", "05", "middle", Qt::AlignCenter); //sw
    editDetails()->page()->addComboBox(1, 0, 1, 1, "06", "00", "06", "large"); //type
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("Delay");
    editDetails()->page()->addDataKnob(0, 0, 1, 1, "06", "00", "07", "ratio1.75_DELAY3400", "bottom", 120); // 3 byte time
    editDetails()->page()->addKnob(0, 1, 1, 1, "06", "00", "0A", "ratio1.75");  //feedback
    editDetails()->page()->addGroupBox(0, 1, 1, 1);

    editDetails()->page()->newGroupBox("Level");
    editDetails()->page()->addKnob(0, 0, 1, 1, "06", "00", "0B", "ratio1.75_turbo"); //level
    editDetails()->page()->addGroupBox(0, 2, 1, 1);

    editDetails()->page()->newGroupBox(tr("Send Levels"));
    editDetails()->page()->addKnob(0, 0, 1, 1, "07", "00", "12", "ratio1.5");           //MOD
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "01", "ratio1.5");           //MFX
    editDetails()->page()->addKnob(0, 2, 1, 1, "02", "00", "3F", "ratio1.5");           //bypass
    editDetails()->page()->addGroupBox(2, 0, 1, 4);

    editDetails()->addPage();
}
