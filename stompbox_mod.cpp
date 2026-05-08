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

#include "stompbox_mod.h"

stompbox_mod::stompbox_mod(QWidget *parent)
    : stompBox(parent)
{
    /* MOD */
    setImage(":/images/mod.png");
    setLSB("07", "15");
    setComboBox("07", "00", "16");
    setKnob1("07", "CENTER", "17");
    setSwitch("07", "00", "15");
    editDetails()->patchPos(1522, 138, "07", "15"); //correct
    setEditPages();
}

void stompbox_mod::updateSignal()
{
    updateComboBox("07", "00", "16");
    updateKnob1("07", "00", "17");
    updateSwitch("07", "00", "15");
}

void stompbox_mod::setEditPages()
{
    editDetails()->page()->newGroupBox("MOD_green");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "07", "00", "15", "middle", Qt::AlignCenter);
    editDetails()->page()->newStackControl(0);
    editDetails()->page()->addComboBox(1, 0, 1, 1, "07", "00", "16", "large"); //type
    editDetails()->page()->addStackControl();
    editDetails()->page()->addKnob(2, 0, 1, 1, "07", "00", "17", "ratio1.5");   //pan
    editDetails()->page()->addGroupBox(0, 0, 3, 1);
    editDetails()->page()->insertStackField(0, 0, 1, 3, 1);

    // ODDS
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Distortion_green");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "07", "00", "18", "large");
    editDetails()->page()->addKnob(0, 1, 1, 1, "07", "00", "19", "turbo_ratio1.75");
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "1A", "ratio1.75");
    editDetails()->page()->addKnob(0, 3, 1, 1, "07", "00", "1B", "ratio1.75");
    editDetails()->page()->addGroupBox(1, 2, 1, 1);
    editDetails()->page()->addStackField();

    // WAH
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Wah_green");
    editDetails()->page()->newStackControl(1);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "07", "00", "1C", "large");
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(1, 0, 1, 1, 1);
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(1);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "07", "00", "1D", "large"); //type
    editDetails()->page()->addKnob(0, 1, 1, 1, "07", "00", "1E", "ratio1.75");     //position
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "22", "ratio1.75");     //level
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(1);
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "1F", "ratio1.75");     //sens
    editDetails()->page()->addKnob(0, 3, 1, 1, "07", "00", "20", "ratio1.75");     //freq
    editDetails()->page()->addKnob(0, 4, 1, 1, "07", "00", "21", "ratio1.75");     //peak
    editDetails()->page()->addKnob(0, 5, 1, 1, "07", "00", "22", "ratio1.75");     //level
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(1);
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "1F", "ratio1.75");     //sens
    editDetails()->page()->addKnob(0, 3, 1, 1, "07", "00", "20", "ratio1.75");     //freq
    editDetails()->page()->addKnob(0, 4, 1, 1, "07", "00", "21", "ratio1.75");     //peak
    editDetails()->page()->addKnob(0, 5, 1, 1, "07", "00", "22", "ratio1.75");     //level
    editDetails()->page()->addStackField();

    // Compressor
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Compressor_green");
    editDetails()->page()->addKnob(0, 0, 1, 1, "07", "00", "23", "ratio1.75");
    editDetails()->page()->addKnob(0, 1, 1, 1, "07", "00", "24", "ratio1.75");
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "25", "ratio1.75");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Limiter
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Limitter_green");
    editDetails()->page()->addKnob(0, 0, 1, 1, "07", "00", "26", "ratio1.75");
    editDetails()->page()->addKnob(0, 1, 1, 1, "07", "00", "27", "ratio1.75");
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "28", "ratio1.75");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Octave
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Octave_green");
    editDetails()->page()->addKnob(0, 0, 1, 1, "07", "00", "29", "ratio2");
    editDetails()->page()->addKnob(0, 1, 1, 1, "07", "00", "2A", "ratio2");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Phaser
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Phaser_green");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "07", "00", "2B", "large");
    editDetails()->page()->addKnob(0, 1, 1, 1, "07", "00", "2C", "normal_ratio1.75", "bottom", 120);
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "2D", "ratio1.75");
    editDetails()->page()->addKnob(0, 3, 1, 1, "07", "00", "2E", "ratio1.75");
    editDetails()->page()->addKnob(0, 4, 1, 1, "07", "00", "2F", "ratio1.75");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Flanger
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Flanger_green");
    editDetails()->page()->addKnob(0, 0, 1, 1, "07", "00", "30", "normal_ratio1.75", "bottom", 120);
    editDetails()->page()->addKnob(0, 1, 1, 1, "07", "00", "31", "ratio1.75");
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "32", "ratio1.75");
    editDetails()->page()->addKnob(0, 3, 1, 1, "07", "00", "33", "ratio1.75");
    editDetails()->page()->addKnob(0, 4, 1, 1, "07", "00", "34", "ratio1.75");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();


    // Tremolo
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Tremolo_green");
    editDetails()->page()->addKnob(0, 0, 1, 1, "07", "00", "35", "normal_ratio1.75", "bottom", 120);
    editDetails()->page()->addKnob(0, 1, 1, 1, "07", "00", "36", "ratio1.75");
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "37", "ratio1.75");
    editDetails()->page()->addKnob(0, 3, 1, 1, "07", "00", "38", "ratio1.75");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Rotary
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Rotary_green");
    editDetails()->page()->addKnob(0, 0, 1, 1, "07", "00", "39", "normal_ratio1.75", "bottom", 120);
    editDetails()->page()->addKnob(2, 0, 1, 1, "07", "00", "3A", "normal_ratio1.75", "bottom", 120);
    editDetails()->page()->addKnob(1, 1, 1, 1, "07", "00", "3C", "ratio1.75");
    editDetails()->page()->addKnob(1, 2, 1, 1, "07", "00", "3B", "ratio1.75");
    editDetails()->page()->addKnob(1, 3, 1, 1, "07", "00", "3D", "ratio1.75");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Uni V
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Uni-Vibe_green");
    editDetails()->page()->addKnob(0, 0, 1, 1, "07", "00", "3E", "normal_ratio1.75", "bottom", 120);
    editDetails()->page()->addKnob(0, 1, 1, 1, "07", "00", "3F", "ratio1.75");
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "40", "ratio1.75");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();


    // Panner
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Panner_green");
    editDetails()->page()->addKnob(0, 0, 1, 1, "07", "00", "41", "normal_ratio1.75", "bottom", 120);
    editDetails()->page()->addKnob(0, 1, 1, 1, "07", "00", "42", "ratio1.75");
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "43", "ratio1.75");
    editDetails()->page()->addKnob(0, 3, 1, 1, "07", "00", "44", "ratio1.75");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();


    // Delay
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Delay_green");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "07", "00", "45", "large"); //type
    editDetails()->page()->addDataKnob(0, 1, 1, 1, "07", "00", "46", "DELAY3400_ratio1.75", "bottom", 120);       //time
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "49", "ratio1.75");       //feedback
    editDetails()->page()->addKnob(0, 3, 1, 1, "07", "00", "4A", "ratio1.75");       //level
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Chorus
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Chorus_green");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "07", "00", "4B", "large");
    editDetails()->page()->addKnob(0, 1, 1, 1, "07", "00", "4C", "normal_ratio1.75", "bottom", 120);
    editDetails()->page()->addKnob(0, 2, 1, 1, "07", "00", "4D", "ratio1.75");
    editDetails()->page()->addKnob(0, 3, 1, 1, "07", "00", "4E", "ratio1.75");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Equalizer
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Equalizer_green");
    editDetails()->page()->addParaEQ(0, 1, 2, 4, "07", "00", "4F", "MOD");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->addPage();
}
