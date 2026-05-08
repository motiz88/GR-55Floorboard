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

#include "soundSource_modeling.h"

soundsource_modeling::soundsource_modeling(QWidget *parent)
    : soundSource(parent)
{
    /* MODELING */
    this->setImage(":/images/modeling.png");
    setLSB("10", "00");
    setSwitch("10", "INVERT", "0A");
    setComboBox("02", "routeSwitch", "2D");
    setKnob1("10", "00", "00");
    setKnob2("10", "00", "09");
    editDetails()->patchPos(1756, 256, "10", "00");
    setEditPages();
}

void soundsource_modeling::updateSignal()
{
    updateSwitch("10", "00", "0A");
    updateComboBox("02", "routeSwitch", "2D");
    updateKnob1("10", "00", "00");
    updateKnob2("10", "00", "09");
}

void soundsource_modeling::setEditPages()
{
    editDetails()->page()->newGroupBox("Guitar Mode Modeling_blue");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "0A", "invert", Qt::AlignCenter);
    editDetails()->page()->addComboBox(0, 1, 1, 1, "02", "00", "2D", "large"); //route switch
    editDetails()->page()->newStackControl(0);
    editDetails()->page()->addComboBox(0, 2, 1, 1, "10", "00", "00", "large"); // modeling select
    editDetails()->page()->addStackControl();
    editDetails()->page()->addKnob(0, 3, 1, 1, "10", "00", "09", "ratio1.25", "right");  //level
    editDetails()->page()->insertStackField(0, 1, 0, 1, 4);
    editDetails()->page()->addGroupBox(0, 0, 4, 1);

    editDetails()->page()->newGroupBox("String Level_blue");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "0B", "ratio1.25");  //string 1
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "0C", "ratio1.25");  //2
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "0D", "ratio1.25");  //3
    editDetails()->page()->addKnob(0, 3, 1, 1, "10", "00", "0E", "ratio1.25");  //4
    editDetails()->page()->addKnob(0, 4, 1, 1, "10", "00", "0F", "ratio1.25");  //5
    editDetails()->page()->addKnob(0, 5, 1, 1, "10", "00", "10", "ratio1.25");  //6
    editDetails()->page()->addGroupBox(4, 0, 1, 1);

    editDetails()->page()->newStackField(0);
    //editDetails()->page()->newGroupBox("");
    editDetails()->page()->newGroupBox("Electric Guitar Type_blue");
    editDetails()->page()->newStackControl(1);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "01", "large"); // guitar select
    editDetails()->page()->addStackControl();
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->insertStackField(1, 0, 1, 1, 1);
    //editDetails()->page()->addGroupBox(2, 0, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(0);
    //editDetails()->page()->newGroupBox("");
    editDetails()->page()->newGroupBox("Acoustic Guitar Type_blue");
    editDetails()->page()->newStackControl(2);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "02", "large"); // acoustic select
    editDetails()->page()->addStackControl();
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->insertStackField(2, 0, 1, 1, 1);
    //editDetails()->page()->addGroupBox(2, 0, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(0);
    //editDetails()->page()->newGroupBox("");
    editDetails()->page()->newGroupBox("Electric Bass Type_blue");
    editDetails()->page()->newStackControl(3);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "03", "large"); // E.bass select
    editDetails()->page()->addStackControl();
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->insertStackField(3, 0, 1, 1, 1);
    //editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->page()->newStackField(0);
    //editDetails()->page()->newGroupBox("");
    editDetails()->page()->newGroupBox("Synth Type_blue");
    editDetails()->page()->newStackControl(4);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "04"); // synth select
    editDetails()->page()->addStackControl();
    editDetails()->page()->addGroupBox(0, 0, 3, 1);
    editDetails()->page()->insertStackField(4, 0, 1, 3, 1);
    //editDetails()->page()->addGroupBox(2, 0, 3, 1);
    editDetails()->page()->addStackField();

    // CLA ST
    editDetails()->page()->newStackField(1);
    editDetails()->page()->newGroupBox("Fender Classic Strat_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "2F"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "31", "ratio1.5");  //volume
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "32", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Suppressor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->addStackField();

    // MOD ST
    editDetails()->page()->newStackField(1);
    editDetails()->page()->newGroupBox("Fender Modern Strat_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "2F"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "31", "ratio1.5");  //volume
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "32", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->addStackField();

    // H+H ST
    editDetails()->page()->newStackField(1);
    editDetails()->page()->newGroupBox("Fender Humbucker Strat_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "2E"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "31", "ratio1.5");  //volume
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "32", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->addStackField();

    // TELE
    editDetails()->page()->newStackField(1);
    editDetails()->page()->newGroupBox("Fender Telecaster_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "2E"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "31", "ratio1.5");  //volume
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "32", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->addStackField();

    // LP
    editDetails()->page()->newStackField(1);
    editDetails()->page()->newGroupBox("Gibson Les Paul_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "2E"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "31", "ratio1.5");  //volume
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "32", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->addStackField();

    // P90
    editDetails()->page()->newStackField(1);
    editDetails()->page()->newGroupBox("Gibson Les Paul P90_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "2E"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "31", "ratio1.5");  //volume
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "32", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->addStackField();

    // LIPS
    editDetails()->page()->newStackField(1);
    editDetails()->page()->newGroupBox("Danelectro 56-U3_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "30"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "31", "ratio1.5");  //volume
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "32", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->addStackField();

    // RICK
    editDetails()->page()->newStackField(1);
    editDetails()->page()->newGroupBox("Rickenbacker 360_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "2E"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "31", "ratio1.5");  //volume
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "32", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->addStackField();

    // 335
    editDetails()->page()->newStackField(1);
    editDetails()->page()->newGroupBox("Gibson ES-335_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "2E"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "31", "ratio1.5");  //volume
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "32", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // L4
    editDetails()->page()->newStackField(1);
    editDetails()->page()->newGroupBox("Gibson L4-CES_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "2E"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "31", "ratio1.5");  //volume
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "32", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // STEEL
    editDetails()->page()->newStackField(2);
    editDetails()->page()->newGroupBox("Acoustic Steel_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "33"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "34", "ratio1.5");  //body
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "35", "ratio1.5");  //tone - steel
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // NYLON
    editDetails()->page()->newStackField(2);
    editDetails()->page()->newGroupBox("Acoustic Nylon_blue");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "36", "ratio1.5");  //body
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "37", "ratio1.5");  //attack
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "38", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->addStackField();

    // Sitar
    editDetails()->page()->newStackField(2);
    editDetails()->page()->newGroupBox("Sitar_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "39"); //PU select
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "3A", "ratio1.25");  //sens
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "3B", "ratio1.25");  //body
    editDetails()->page()->addKnob(0, 3, 1, 1, "10", "00", "3C", "ratio1.25");   //color
    editDetails()->page()->addKnob(0, 4, 1, 1, "10", "00", "3D", "ratio1.25");   //decay
    editDetails()->page()->addKnob(0, 5, 1, 1, "10", "00", "3E", "ratio1.25");   //buzz
    editDetails()->page()->addKnob(0, 6, 1, 1, "10", "00", "3F", "ratio1.25");   //attack level
    editDetails()->page()->addKnob(0, 7, 1, 1, "10", "00", "40", "ratio1.25");   //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->addStackField();

    // Banjo
    editDetails()->page()->newStackField(2);
    editDetails()->page()->newGroupBox("Banjo_blue");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "41", "ratio1.5");  //attack
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "42", "ratio1.5");  //reso
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "43", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Reso
    editDetails()->page()->newStackField(2);
    editDetails()->page()->newGroupBox("dobro Resonator_blue");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "44", "ratio1.5");  //sustain
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "45", "ratio1.5");  //reso
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "46", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 1, 1, 1);
    editDetails()->page()->addStackField();

    // Jazz Bass
    editDetails()->page()->newStackField(3);
    editDetails()->page()->newGroupBox("Fender Jazz Bass_blue");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "47", "ratio1.5");  //front Vol
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "48", "ratio1.5");  //rear Vol
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "49", "ratio1.5");  //Volume
    editDetails()->page()->addKnob(0, 3, 1, 1, "10", "00", "4A", "ratio1.5");  //Tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->addStackField();

    // P Bass
    editDetails()->page()->newStackField(3);
    editDetails()->page()->newGroupBox("Fender P Bass_blue");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "49", "ratio1.5");  //volume
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "4A", "ratio1.5");  //tone
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->newGroupBox("Noise Supperssor_nsup");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "2B", "middle", Qt::AlignCenter); // NS sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2C", "ratio1.25");  //thresh
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "2D", "ratio1.25");  //release
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->addStackField();

    // Analog GR
    editDetails()->page()->newStackField(4);
    editDetails()->page()->newGroupBox("Analog GR_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "4B"); //mode
    editDetails()->page()->addSwitch(0, 1, 1, 1, "10", "00", "4C", "middle", Qt::AlignCenter); //comp
    editDetails()->page()->addKnob(1, 0, 1, 1, "10", "00", "4D");  //filter cutoff
    editDetails()->page()->addKnob(1, 1, 1, 1, "10", "00", "4E");  //filter reso
    editDetails()->page()->addGroupBox(0, 0, 2, 1);
    editDetails()->page()->newGroupBox("Envelope Modulation_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 2, "10", "00", "4F"); //env mod sw
    editDetails()->page()->addKnob(1, 0, 1, 1, "10", "00", "50");  //env mod sens
    editDetails()->page()->addKnob(1, 1, 1, 1, "10", "00", "51");  //env mod attack
    editDetails()->page()->addGroupBox(0, 2, 2, 1);
    editDetails()->page()->newGroupBox("Pitch_blue");
    editDetails()->page()->addKnob(1, 0, 1, 1, "10", "00", "53");  //pitch A
    editDetails()->page()->addKnob(1, 1, 1, 1, "10", "00", "54");  //pitch A fine
    editDetails()->page()->addKnob(1, 2, 1, 1, "10", "00", "55");  //pitch B
    editDetails()->page()->addKnob(1, 3, 1, 1, "10", "00", "56");  //pitch B fine
    editDetails()->page()->addKnob(1, 4, 1, 1, "10", "00", "59");  //pitch sweep rise
    editDetails()->page()->addKnob(1, 5, 1, 1, "10", "00", "5A");  //pitch sweep fall
    editDetails()->page()->addComboBox(0, 0, 1, 2, "10", "00", "52"); //pitch sw
    editDetails()->page()->addSwitch(0, 2, 1, 2, "10", "00", "57", "middle", Qt::AlignCenter); //duet
    editDetails()->page()->addSwitch(0, 4, 1, 2, "10", "00", "58", "middle", Qt::AlignCenter); //pitch sweep
    editDetails()->page()->addGroupBox(0, 3, 2, 2);
    editDetails()->page()->newGroupBox("Vibrato_blue");
    editDetails()->page()->addSwitch(0, 0, 1, 2, "10", "00", "5B", "middle", Qt::AlignCenter); //vibrato sw
    editDetails()->page()->addKnob(1, 0, 1, 1, "10", "00", "5C");  //vibrato rate
    editDetails()->page()->addKnob(1, 1, 1, 1, "10", "00", "5D");  //vibrato depth
    editDetails()->page()->addGroupBox(0, 5, 2, 1);
    editDetails()->page()->addStackField();

    //wave synth
    editDetails()->page()->newStackField(4);
    editDetails()->page()->newGroupBox("Wave Synth_blue");
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "5E", "large"); //type
    editDetails()->page()->addKnob(0, 3, 1, 1, "10", "00", "5F", "ratio1.5");  //colour
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->addStackField();

    // filter bass
    editDetails()->page()->newStackField(4);
    editDetails()->page()->newGroupBox("Filter Bass_blue");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "60", "ratio1.5");  //filter cutoff
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "61", "ratio1.5");  //filter reso
    editDetails()->page()->addKnob(0, 4, 1, 1, "10", "00", "62", "ratio1.5");  //filter decay
    editDetails()->page()->addKnob(0, 6, 1, 1, "10", "00", "63", "ratio1.5");  //touch sens
    editDetails()->page()->addKnob(0, 8, 1, 1, "10", "00", "64", "ratio1.5");  //colour
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->addStackField();

    // crystal
    editDetails()->page()->newStackField(4);
    editDetails()->page()->newGroupBox("Crystal_blue");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "65", "ratio1.5");  //attack length
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "66", "ratio1.5");  //mod tune
    editDetails()->page()->addKnob(0, 4, 1, 1, "10", "00", "67", "ratio1.5");  //mod depth
    editDetails()->page()->addKnob(0, 6, 1, 1, "10", "00", "68", "ratio1.5");  //attack level
    editDetails()->page()->addKnob(0, 8, 1, 1, "10", "00", "69", "ratio1.5");  //body level
    editDetails()->page()->addKnob(0, 10, 1, 1, "10", "00", "6A", "ratio1.5");  //sustain
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->addStackField();

    // organ
    editDetails()->page()->newStackField(4);
    editDetails()->page()->newGroupBox("Organ_blue");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "6B", "ratio1.5");  //feet16
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "6C", "ratio1.5");  //feet8
    editDetails()->page()->addKnob(0, 4, 1, 1, "10", "00", "6D", "ratio1.5");  //feet4
    editDetails()->page()->addKnob(0, 6, 1, 1, "10", "00", "6E", "ratio1.5");  //sustain
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->addStackField();

    // brass
    editDetails()->page()->newStackField(4);
    editDetails()->page()->newGroupBox("Brass_blue");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "6F", "ratio1.5");  //filter cutoff
    editDetails()->page()->addKnob(0, 2, 1, 1, "10", "00", "70", "ratio1.5");  //filter reso
    editDetails()->page()->addKnob(0, 4, 1, 1, "10", "00", "71", "ratio1.5");  //touch sens
    editDetails()->page()->addKnob(0, 6, 1, 1, "10", "00", "72", "ratio1.5");  //sustain
    editDetails()->page()->addGroupBox(0, 0, 1, 1);
    editDetails()->page()->addStackField();

    editDetails()->addPage("00", "00", "7E", "00", "Tables");


    editDetails()->page()->newGroupBox("Pitch_blue");
    editDetails()->page()->newStackControl(0);
    editDetails()->page()->addComboBox(0, 0, 1, 1, "10", "00", "11", "large");  //pitch
    editDetails()->page()->addStackControl();
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "12", "ratio1.5");  //pitch fine
    editDetails()->page()->addGroupBox(0, 0, 1, 1);

    editDetails()->page()->newGroupBox("12 String_blue");
    editDetails()->page()->insertStackField(0, 1, 0, 1, 11);
    editDetails()->page()->addGroupBox(1, 0, 1, 1);

    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);
    editDetails()->page()->addSwitch(0, 0, 1, 1, "10", "00", "1D", "middle", Qt::AlignCenter); // 12 str sw
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "1E");  // direct level
    editDetails()->page()->newGroupBox("[H] String 1");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "1F");  //12 string shift 1
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "20");  //12 string shift fine 1
    editDetails()->page()->addGroupBox(0, 2, 1, 1);
    editDetails()->page()->newGroupBox("String 2");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "21");  //2
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "22");  //2
    editDetails()->page()->addGroupBox(0, 3, 1, 1);
    editDetails()->page()->newGroupBox("String 3");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "23");  //3
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "24");  //3
    editDetails()->page()->addGroupBox(0, 4, 1, 1);
    editDetails()->page()->newGroupBox("String 4");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "25");  //4
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "26");  //4
    editDetails()->page()->addGroupBox(0, 5, 1, 1);
    editDetails()->page()->newGroupBox("String 5");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "27");  //5
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "28");  //5
    editDetails()->page()->addGroupBox(0, 6, 1, 1);
    editDetails()->page()->newGroupBox("String 6 [L]");
    editDetails()->page()->addKnob(0, 0, 1, 1, "10", "00", "29");  //6
    editDetails()->page()->addKnob(0, 1, 1, 1, "10", "00", "2A");  //6
    editDetails()->page()->addGroupBox(0, 7, 1, 1);
    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();
    editDetails()->page()->newStackField(0);    editDetails()->page()->addStackField();


    editDetails()->addPage("00", "00", "7E", "01", "Tables");


    //editDetails()->addPage();
}
