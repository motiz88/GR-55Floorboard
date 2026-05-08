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

#include "stompbox_mfx.h"

stompbox_mfx::stompbox_mfx(QWidget *parent)
    : stompBox(parent)
{
    /* MFX */
    setImage(":/images/mfx.png");
    setLSB("03", "04");
    setComboBox("03", "00", "05");
    setSwitch("03", "00", "04");
    setKnob1("03", "CENTER", "06");
    editDetails()->patchPos(776, 248, "03", "04");
    editDetails()->patchPos(1050, 256, "04", "00");
    setEditPages();
}

void stompbox_mfx::updateSignal()
{
    updateComboBox("03", "00", "05");
    updateSwitch("03", "00", "04");
    updateKnob1("03", "00", "06");
}

void stompbox_mfx::setEditPages()
{
    editDetails()->page()->newGroupBox("Select_cyan");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "03", "00", "04", "middle", Qt::AlignCenter);
    editDetails()->page()->newStackControl(0);
    editDetails()->page()->addComboBox(1, 0, 1, 1, "03", "00", "05", "large");  //type
    editDetails()->page()->addStackControl();
    editDetails()->page()->addKnob(2, 0, 1, 1, "03", "00", "06", "ratio1.25");   // pan
    editDetails()->page()->addGroupBox(0, 0, 2, 1);
    editDetails()->page()->insertStackField(0, 0, 1, 3, 2);

    // EQ
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Equalizer_cyan");
    editDetails()->page()->addParaEQ(0, 1, 2, 4, "03", "00", "07", "MFX");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Filter
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Super Filter_cyan");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "03", "00", "12");  // type
    editDetails()->page()->addComboBox(1, 0, 1, 1, "03", "00", "13");  // slope
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "14", "ratio1.75");       //cutoff
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "15", "ratio1.75");       //resonance
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "16", "ratio1.75");        // gain
    editDetails()->page()->addComboBox(0, 4, 1, 1, "03", "00", "17");  // modulation
    editDetails()->page()->addComboBox(1, 4, 1, 1, "03", "00", "18");  // mod wave
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("Super Filter_cyan");
    editDetails()->page()->newStackControl(1);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "03", "00", "19");  //Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(1, 0, 1, 1, 1);
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "1C", "ratio1.75");  //depth
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "1D", "ratio1.75");  // attack
    editDetails()->page()->addKnob(0, 4, 1, 1, "03", "00", "1E", "ratio1.75");   // level
    editDetails()->page()->addGroupBox(1, 0, 1, 1);
    editDetails()->page()->addStackField();


    editDetails()->page()->newStackField(1);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "1A", "normal_ratio1.75", "bottom", 130);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(1);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "1B", "normal_ratio1.75", "bottom", 130);   // rate
    editDetails()->page()->addStackField();

    // Phaser
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Phaser_cyan");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "03", "00", "1F", "bottom", Qt::AlignRight);//mode
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "20", "ratio1.5");   //manual
    editDetails()->page()->newStackControl(2);
    editDetails()->page()->addComboBox(0, 2, 1, 1, "03", "00", "21");  //Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(2, 0, 3, 1, 1);
    editDetails()->page()->addKnob(0, 4, 1, 1, "03", "00", "24", "ratio1.5");    //depth
    editDetails()->page()->addGroupBox(0, 0, 1, 2);

    editDetails()->page()->newGroupBox("Phaser_cyan");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "03", "00", "25", "bottom", Qt::AlignRight);//polarity
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "26", "ratio1.5");    //reso
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "27", "ratio1.5");   //cross fb
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "28", "ratio1.5");     //mix
    editDetails()->page()->addGroupBox(1, 0, 1, 1);

    editDetails()->page()->newGroupBox("Level_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "29", "ratio1.5");     // low gain
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "2A", "ratio1.5");     //high gain
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "2B", "ratio1.5");     //level
    editDetails()->page()->addGroupBox(1, 1, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(2);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "22", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(2);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "23", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();

    // Step Phaser
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Step Phaser_cyan");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "03", "00", "2C", "bottom", Qt::AlignRight);//mode
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "2D", "ratio1.5");   //manual
    editDetails()->page()->newStackControl(3);
    editDetails()->page()->addComboBox(0, 2, 1, 1, "03", "00", "2E");  //Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(3, 0, 3, 1, 1);
    editDetails()->page()->addKnob(0, 4, 1, 1, "03", "00", "31", "ratio1.5");    //depth
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("Step Phaser_cyan");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "03", "00", "32", "bottom", Qt::AlignRight);//polarity
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "33", "ratio1.5");    //reso
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "34", "ratio1.5");   //cross fb
    editDetails()->page()->newStackControl(4);
    editDetails()->page()->addComboBox(0, 3, 1, 1, "03", "00", "35");  //Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(4, 0, 4, 1, 1);
    editDetails()->page()->addKnob(0, 5, 1, 1, "03", "00", "38", "ratio1.5");     //mix
    editDetails()->page()->addGroupBox(1, 0, 1, 1);

    editDetails()->page()->newGroupBox("Level_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "3A", "ratio1.5");     //high gain
    editDetails()->page()->addKnob(1, 0, 1, 1, "03", "00", "39", "ratio1.5");     // low gain
    editDetails()->page()->addKnob(2, 0, 1, 1, "03", "00", "3B", "ratio1.5");     //level
    editDetails()->page()->addGroupBox(0, 1, 2, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(3);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "2F", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(3);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "30", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(4);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "36", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(4);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "37", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();

    // Ring Modulator
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Ring Modulator_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "3C", "ratio1.75");    // freq
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "3D", "ratio1.75");    //sens
    editDetails()->page()->addComboBox(0, 3, 1, 1, "03", "00", "3E");  //polarity
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("Level_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "3F", "ratio1.75");  //lo gain
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "40", "ratio1.75");    //hi gain
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "41", "ratio1.75");    //balance
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "42", "ratio1.75");    //level
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Tremolo
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Tremolo_cyan");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "03", "00", "43", "bottom", Qt::AlignRight);//mod wave
    editDetails()->page()->newStackControl(5);
    editDetails()->page()->addComboBox(0, 1, 1, 1, "03", "00", "44");  //Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(5, 0, 2, 1, 1);
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "47", "ratio1.5");    //depth
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("Level_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "48", "ratio1.5");  //lo gain
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "49", "ratio1.5");    //hi gain
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "4A", "ratio1.5");    //level
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(5);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "45", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(5);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "46", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();


    // Auto Pan
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Auto Pan_cyan");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "03", "00", "4B", "bottom", Qt::AlignRight);//mod wave
    editDetails()->page()->newStackControl(6);
    editDetails()->page()->addComboBox(0, 1, 1, 1, "03", "00", "4C");  //Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(6, 0, 2, 1, 1);
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "4F", "ratio1.5");    //depth
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("Level_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "50", "ratio1.5");  //lo gain
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "51", "ratio1.5");    //hi gain
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "52", "ratio1.5");    //level
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(6);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "4D", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(6);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "4E", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();

    // Slicer
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Slicer_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "53", "normal_ratio1.5", "bottom", 105);    //pattern
    editDetails()->page()->newStackControl(7);
    editDetails()->page()->addComboBox(0, 1, 1, 1, "03", "00", "54");  //Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(7, 0, 2, 1, 1);
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("Slicer_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "57", "ratio1.5");  //attack
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "58", "ratio1.5");    //input sync
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "59", "ratio1.5");    //sync thresh
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "5A", "ratio1.5");    //level
    editDetails()->page()->addGroupBox(1, 0, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(7);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "55", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(7);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "56", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();

    // VK Rotary
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("VK Rotary_cyan");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "03", "00", "5B");  //speed
    editDetails()->page()->addComboBox(1, 0, 1, 1, "03", "00", "5C");  //brake
    editDetails()->page()->addGroupBox(0, 0, 2, 1);

    editDetails()->page()->newGroupBox("Wooofer_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "5D", "ratio1.5");  //
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "5E", "ratio1.5");    //
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "5F", "ratio1.5");    //
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "60", "ratio1.5");    //
    editDetails()->page()->addKnob(0, 4, 1, 1, "03", "00", "61", "ratio1.5");    //
    editDetails()->page()->addGroupBox(1, 1, 1, 1);

    editDetails()->page()->newGroupBox("Tweeter_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "62", "ratio1.5");  //
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "63", "ratio1.5");    //
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "64", "ratio1.5");    //
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "65", "ratio1.5");    //
    editDetails()->page()->addKnob(0, 4, 1, 1, "03", "00", "66", "ratio1.5");    //
    editDetails()->page()->addGroupBox(0, 1, 1, 1);

    editDetails()->page()->newGroupBox("VK Rotary_cyan");
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "67", "ratio1.5");  //spread
    editDetails()->page()->addKnob(1, 0, 1, 1, "03", "00", "68", "ratio1.5");    //
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "69", "ratio1.5");    //
    editDetails()->page()->addKnob(1, 1, 1, 1, "03", "00", "6A", "ratio1.5");    //level
    editDetails()->page()->addGroupBox(0, 3, 2, 1);
    editDetails()->page()->addStackField();

    // Hexa chorus
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Hexa-Chorus_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "6B", "normal_ratio1.5", "bottom", 60);    //predelay
    editDetails()->page()->newStackControl(8);
    editDetails()->page()->addComboBox(0, 1, 1, 1, "03", "00", "6C");  //Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(8, 0, 2, 1, 1);
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "6F", "ratio1.5");  //depth
    editDetails()->page()->addGroupBox(0, 0, 1, 2);

    editDetails()->page()->newGroupBox("Deviation_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "70", "normal_ratio1.5", "bottom", 60);    //pre del dev
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "71", "ratio1.5");    //depth dev
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "72", "ratio1.5");    //pan dev
    editDetails()->page()->addGroupBox(1, 0, 1, 1);

    editDetails()->page()->newGroupBox("Output_cyan");
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "73", "ratio1.5");    //balance
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "74", "ratio1.5");    //output
    editDetails()->page()->addGroupBox(1, 1, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(8);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "6D", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(8);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "6E", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();

    // Space-D
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Space-D_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "75", "normal_ratio1.5", "bottom", 60);    //predelay
    editDetails()->page()->newStackControl(9);
    editDetails()->page()->addComboBox(0, 1, 1, 1, "03", "00", "76");  //Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(9, 0, 2, 1, 1);
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "79", "ratio1.5");  //depth
    editDetails()->page()->addKnob(0, 4, 1, 1, "03", "00", "7A", "ratio1.5");  //phase
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("Output_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "7B", "ratio1.5");    //low gain
    editDetails()->page()->addKnob(0, 1, 1, 1, "03", "00", "7C", "ratio1.5");    //high gain
    editDetails()->page()->addKnob(0, 2, 1, 1, "03", "00", "7D", "ratio1.5");    //balance
    editDetails()->page()->addKnob(0, 3, 1, 1, "03", "00", "7E", "ratio1.5");    //level
    editDetails()->page()->addGroupBox(1, 0, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(9);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "77", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(9);
    editDetails()->page()->addKnob(0, 0, 1, 1, "03", "00", "78", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();


    // Flanger
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Flanger_cyan");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "03", "00", "7F");// filter type
    editDetails()->page()->addKnob(1, 0, 1, 1, "04", "00", "00", "ratio1.5");  // cutoff freq
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "01", "normal_ratio1.5", "bottom", 60);    //predelay
    editDetails()->page()->newStackControl(10);
    editDetails()->page()->addComboBox(0, 2, 1, 1, "04", "00", "02");  //Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(10, 0, 3, 1, 1);
    editDetails()->page()->addKnob(1, 1, 1, 1, "04", "00", "05", "ratio1.5");
    editDetails()->page()->addKnob(1, 2, 1, 1, "04", "00", "06", "ratio1.5");
    editDetails()->page()->addKnob(1, 3, 1, 1, "04", "00", "07", "ratio1.5");
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("Level_cyan");
    editDetails()->page()->addKnob(1, 0, 1, 1, "04", "00", "08", "ratio1.5");
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "09", "ratio1.5");
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "0A", "ratio1.5");
    editDetails()->page()->addKnob(1, 1, 1, 1, "04", "00", "0B", "ratio1.5");
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(10);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "03", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(10);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "04", "normal_ratio1.5", "bottom", 130);   // rate
    editDetails()->page()->addStackField();

    // Step Flanger
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Step Flanger_cyan");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "04", "00", "0C");// filter type
    editDetails()->page()->addKnob(1, 0, 1, 1, "04", "00", "0D", "ratio1.25");  // cutoff freq
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "0E", "normal_ratio1.25", "bottom", 60);    //predelay
    editDetails()->page()->newStackControl(11);
    editDetails()->page()->addComboBox(0, 2, 1, 1, "04", "00", "0F");  //Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(11, 0, 3, 1, 1);
    editDetails()->page()->addKnob(1, 1, 1, 1, "04", "00", "12", "ratio1.25"); //depth
    editDetails()->page()->addKnob(0, 4, 1, 1, "04", "00", "13", "ratio1.25"); //phase
    editDetails()->page()->addKnob(1, 4, 1, 1, "04", "00", "14", "ratio1.25"); //feedback
    editDetails()->page()->newStackControl(12);
    editDetails()->page()->addComboBox(1, 2, 1, 1, "04", "00", "15");  //step Rate type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(12, 1, 3, 1, 1);
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("Level_cyan");
    editDetails()->page()->addKnob(1, 0, 1, 1, "04", "00", "18", "ratio1.25");
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "19", "ratio1.25");
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "1A", "ratio1.25");
    editDetails()->page()->addKnob(1, 1, 1, 1, "04", "00", "1B", "ratio1.25");
    editDetails()->page()->addGroupBox(0, 2, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(11);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "10", "normal_ratio1.25", "bottom", 130);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(11);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "11", "normal_ratio1.25", "bottom", 130);   // rate
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(12);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "16", "normal_ratio1.25", "bottom", 120);   // rate
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(12);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "17", "normal_ratio1.25", "bottom", 120);   // rate
    editDetails()->page()->addStackField();


    // Amp Spkr
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Amp_cyan", Qt::AlignTop | Qt::AlignHCenter);
    editDetails()->page()->addSwitch(0, 0, 1, 1, "04", "00", "1C", "middle", Qt::AlignCenter); //sw
    editDetails()->page()->newStackControl(13);
    editDetails()->page()->addComboBox(1, 0, 1, 1, "04", "00", "1D", "large");// type
    editDetails()->page()->addStackControl();
    editDetails()->page()->addKnob(1, 1, 1, 1, "04", "00", "1E", "ratio1.25");   //pre vol
    editDetails()->page()->addKnob(1, 2, 1, 1, "04", "00", "1F", "ratio1.25");   // pre master
    editDetails()->page()->addKnob(1, 3, 1, 1, "04", "00", "20", "ratio1.25");   //gain
    editDetails()->page()->addKnob(1, 4, 1, 1, "04", "00", "21", "ratio1.25");   //bass
    editDetails()->page()->addKnob(1, 5, 1, 1, "04", "00", "22", "ratio1.25");    //middle
    editDetails()->page()->addKnob(1, 6, 1, 1, "04", "00", "23", "ratio1.25");    //treble
    editDetails()->page()->addKnob(1, 7, 1, 1, "04", "00", "24", "ratio1.25");    //presence
    editDetails()->page()->insertStackField(13, 0, 7, 1, 1);
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("Speaker_cyan", Qt::AlignTop | Qt::AlignHCenter);
    editDetails()->page()->addSwitch(0, 0, 1, 1, "04", "00", "26", "middle", Qt::AlignCenter); //sw
    editDetails()->page()->addComboBox(0, 1, 1, 1, "04", "00", "27", "large");// type
    editDetails()->page()->addKnob(0, 2, 1, 1, "04", "00", "28" , "ratio1.25");   //mic setting
    editDetails()->page()->addKnob(0, 3, 1, 1, "04", "00", "29", "ratio1.25");   //mic level
    editDetails()->page()->addKnob(0, 4, 1, 1, "04", "00", "2A", "ratio1.25");   // direct
    editDetails()->page()->addKnob(0, 5, 1, 1, "04", "00", "2B", "ratio1.25");   //pan
    editDetails()->page()->addKnob(0, 6, 1, 1, "04", "00", "2C", "ratio1.25");   //level
    editDetails()->page()->addGroupBox(1, 0, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(13);
    editDetails()->page()->addSwitch(0, 8, 1, 1, "04", "00", "25", "middle", Qt::AlignCenter); //bright sw
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addSwitch(0, 8, 1, 1, "04", "00", "25", "middle", Qt::AlignCenter); //bright sw
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addSwitch(0, 8, 1, 1, "04", "00", "25", "middle", Qt::AlignCenter); //bright sw
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(13);
    editDetails()->page()->addStackField();


    // Compressor
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Compressor_cyan", Qt::AlignTop | Qt::AlignHCenter);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "2D", "ratio1.5");   //attack
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "2E", "ratio1.5");   //threshold
    editDetails()->page()->addKnob(0, 2, 1, 1, "04", "00", "2F", "ratio1.5");   //post gain
    editDetails()->page()->addKnob(0, 3, 1, 1, "04", "00", "30", "ratio1.5");   //low gain
    editDetails()->page()->addKnob(0, 4, 1, 1, "04", "00", "31", "ratio1.5");    //high gain
    editDetails()->page()->addKnob(0, 5, 1, 1, "04", "00", "32", "ratio1.5");    //level
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->addStackField();

    // Limiter
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Limiter_cyan", Qt::AlignTop | Qt::AlignHCenter);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "33", "ratio1.5");   //attack
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "34", "ratio1.5");   //threshold
    editDetails()->page()->addKnob(0, 2, 1, 1, "04", "00", "35", "ratio1.5");   //ratio
    editDetails()->page()->addKnob(0, 3, 1, 1, "04", "00", "36", "ratio1.5");   //post gain
    editDetails()->page()->addKnob(0, 4, 1, 1, "04", "00", "37", "ratio1.5");    //low gain
    editDetails()->page()->addKnob(0, 5, 1, 1, "04", "00", "38", "ratio1.5");    //high gain
    editDetails()->page()->addKnob(0, 6, 1, 1, "04", "00", "39", "ratio1.5");    //level
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->addStackField();

    // 3Tap pan delay
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("3Tap Pan Delay Left_cyan", Qt::AlignTop | Qt::AlignHCenter);
    editDetails()->page()->newStackControl(14);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "04", "00", "3A");// left type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(14, 1, 0, 1, 1);
    editDetails()->page()->addKnob(3, 0, 1, 1, "04", "00", "4B", "ratio1.25");   //left level
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("3Tap Pan Delay Center_cyan", Qt::AlignTop | Qt::AlignHCenter);
    editDetails()->page()->newStackControl(15);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "04", "00", "44");// center type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(15, 1, 0, 1, 1);
    editDetails()->page()->addKnob(2, 0, 1, 1, "04", "00", "49", "ratio1.25");   //center fback
    editDetails()->page()->addKnob(3, 0, 1, 1, "04", "00", "4D", "ratio1.25");   //center level
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->newGroupBox("3Tap Pan Delay Right_cyan", Qt::AlignTop | Qt::AlignHCenter);
    editDetails()->page()->newStackControl(16);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "04", "00", "3F");// right type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(16, 1, 0, 1, 1);
    editDetails()->page()->addKnob(3, 0, 1, 1, "04", "00", "4C", "ratio1.25");    //right level
    editDetails()->page()->addGroupBox(0, 2, 1, 1);
    editDetails()->page()->newGroupBox("Level_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "4F", "ratio1.25");   // high gain
    editDetails()->page()->addKnob(2, 0, 1, 1, "04", "00", "4E", "ratio1.25");   // low gain
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "4A", "ratio1.25");   //hf damp
    editDetails()->page()->addKnob(1, 1, 1, 1, "04", "00", "50", "ratio1.25");   //balance
    editDetails()->page()->addKnob(2, 1, 1, 1, "04", "00", "51", "ratio1.25");   //level
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->addStackField();


    editDetails()->page()->newStackField(14);
    editDetails()->page()->addDataKnob(0, 0, 1, 1, "04", "00", "3B", "DELAY2600_ratio1.25", "bottom", 120); // left time
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(14);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "3E", "normal_ratio1.25", "bottom", 120);   // left Rate
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(15);
    editDetails()->page()->addDataKnob(0, 0, 1, 1, "04", "00", "45", "DELAY2600_ratio1.25", "bottom", 120); // center time
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(15);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "48", "normal_ratio1.25", "bottom", 120);   // center Rate
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(16);
    editDetails()->page()->addDataKnob(0, 0, 1, 1, "04", "00", "40", "DELAY2600_ratio1.25", "bottom", 120); // right time
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(16);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "43", "normal_ratio1.25", "bottom", 120);   // right Rate
    editDetails()->page()->addStackField();

    // Time CTRL delay
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Time Based Delay_cyan", Qt::AlignTop | Qt::AlignHCenter);
    editDetails()->page()->newStackControl(17);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "04", "00", "52");    // time type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(17, 0, 1, 1, 1);
    editDetails()->page()->addKnob(0, 2, 1, 1, "04", "00", "57", "ratio1.25");   //acceleration
    editDetails()->page()->addKnob(0, 3, 1, 1, "04", "00", "58", "ratio1.25");   //feedback
    editDetails()->page()->addKnob(0, 4, 1, 1, "04", "00", "59", "ratio1.25");   //hf damp
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Level_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "5A", "ratio1.25");   // low gain
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "5B", "ratio1.25");   // high gain
    editDetails()->page()->addKnob(0, 2, 1, 1, "04", "00", "5C", "ratio1.25");   //balance
    editDetails()->page()->addKnob(0, 3, 1, 1, "04", "00", "5D", "ratio1.25");   //level
    editDetails()->page()->addGroupBox(1, 0, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(17);
    editDetails()->page()->addDataKnob(0, 0, 1, 1, "04", "00", "53", "DELAY1300_ratio1.25", "bottom", 120); // time
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(17);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "56", "normal_ratio1.25", "bottom", 120);   // Rate
    editDetails()->page()->addStackField();

    // LoFi Compressor
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("LoFi Compressor_cyan", Qt::AlignTop | Qt::AlignHCenter);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "5E", "ratio1.25");   //pre filt type
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "5F", "ratio1.25");   //lofi type
    editDetails()->page()->addKnob(0, 2, 1, 1, "04", "00", "60", "normal_ratio1.25", "bottom", 105);   //filter type
    editDetails()->page()->addKnob(0, 3, 1, 1, "04", "00", "61", "ratio1.25");   //post filter cut
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Level_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "62", "ratio1.25");   // low gain
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "63", "ratio1.25");   // high gain
    editDetails()->page()->addKnob(0, 2, 1, 1, "04", "00", "64", "ratio1.25");   //balance
    editDetails()->page()->addKnob(0, 3, 1, 1, "04", "00", "65", "ratio1.25");   //level
    editDetails()->page()->addGroupBox(1, 0, 1, 1);
    editDetails()->page()->addStackField();

    // Pitch Shifter
    editDetails()->page()->newStackField(0);
    editDetails()->page()->newGroupBox("Pitch Shifter_cyan", Qt::AlignTop | Qt::AlignHCenter);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "66", "normal_ratio1.25", "bottom", 120);   //pitch coarse
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "67", "normal_ratio1.25", "bottom", 120);   //pitch fine
    editDetails()->page()->newStackControl(18);
    editDetails()->page()->addComboBox(0, 2, 1, 1, "04", "00", "68");    // time type
    editDetails()->page()->addStackControl();
    editDetails()->page()->insertStackField(18, 0, 3, 1, 1);
    editDetails()->page()->addKnob(0, 4, 1, 1, "04", "00", "6D", "ratio1.25");   //feedback
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Level_cyan");
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "6E", "ratio1.25");   // low gain
    editDetails()->page()->addKnob(0, 1, 1, 1, "04", "00", "6F", "ratio1.25");   // high gain
    editDetails()->page()->addKnob(0, 2, 1, 1, "04", "00", "70", "ratio1.25");   //balance
    editDetails()->page()->addKnob(0, 3, 1, 1, "04", "00", "71", "ratio1.25");   //level
    editDetails()->page()->addGroupBox(1, 0, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(18);
    editDetails()->page()->addDataKnob(0, 0, 1, 1, "04", "00", "69", "DELAY1300_ratio1.25", "bottom", 120); // time
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(18);
    editDetails()->page()->addKnob(0, 0, 1, 1, "04", "00", "6C", "normal_ratio1.25", "bottom", 120);   // Rate
    editDetails()->page()->addStackField();


    editDetails()->addPage();
}
