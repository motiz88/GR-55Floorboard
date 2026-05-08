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

#include "soundSource_synth_a.h"
//#include "Preferences.h"

soundsource_synth_a::soundsource_synth_a(QWidget *parent)
    : soundSource(parent)
{
    /* SYNTH_A */
    setImage(":/images/ch_a.png");
    setLSB("20", "00");
    setSwitch("20", "INVERT", "03");
    setComboBox("20", "routeSwitch", "16");
    setKnob1("20", "00", "01");
    setKnob2("20", "00", "04");
    editDetails()->patchPos(2236, 70, "20", "00");
    editDetails()->patchPos(2428, 104, "30", "00");
    setEditPages();
}

void soundsource_synth_a::updateSignal()
{
    updateSwitch("20", "00", "03");
    updateComboBox("20", "routeSwitch", "16");
    updateKnob1("20", "00", "01");
    updateKnob2("20", "00", "04");
}

void soundsource_synth_a::setEditPages()
{
    editDetails()->page()->newGroupBox("Tone_purple");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "20", "00", "03", "invert", Qt::AlignCenter);   // off/on effect
    editDetails()->page()->addComboBox(1, 0, 1, 1, "20", "00", "16");                            //line route
    editDetails()->page()->addKnob(0, 1, 2, 1, "20", "00", "04", "ratio1.5");                    // tone level
    editDetails()->page()->addKnob(0, 2, 2, 1, "20", "00", "09", "ratio1.25");                   // pan
    editDetails()->page()->addSwitch(0, 3, 1, 1, "20", "00", "08");                              //nuance
    editDetails()->page()->addSwitch(1, 3, 1, 1, "20", "00", "07");                              //legato
    editDetails()->page()->addGroupBox(0, 0, 1, 4);

    editDetails()->page()->newGroupBox(tr("PCM Synth_purple"));
    editDetails()->page()->addComboBox(0, 1, 1, 1, "20", "00", "01", "large");           // PCM tone
    editDetails()->page()->addGroupBox(0, 4, 1, 6);

    editDetails()->page()->newGroupBox(tr("String level_purple"));
    editDetails()->page()->addKnob(0, 0, 1, 1, "20", "00", "10", "ratio1.25");            //string level 1
    editDetails()->page()->addKnob(0, 1, 1, 1, "20", "00", "11", "ratio1.25");            //string level 2
    editDetails()->page()->addKnob(0, 2, 1, 1, "20", "00", "12", "ratio1.25");            //string level 3
    editDetails()->page()->addKnob(0, 3, 1, 1, "20", "00", "13", "ratio1.25");            //string level 4
    editDetails()->page()->addKnob(0, 4, 1, 1, "20", "00", "14", "ratio1.25");            //string level 5
    editDetails()->page()->addKnob(0, 5, 1, 1, "20", "00", "15", "ratio1.25");            //string level 6
    editDetails()->page()->addGroupBox(1, 0, 1, 6);

    editDetails()->page()->newGroupBox("Pitch_purple");
    editDetails()->page()->addSwitch(0, 0, 1, 1, "20", "00", "06");                          //chromatic
    editDetails()->page()->addKnob(0, 1, 1, 1, "20", "00", "05", "ratio1.25");               //octave
    editDetails()->page()->addKnob(0, 2, 1, 1, "20", "00", "0A", "ratio1.25");               // pitch shift
    editDetails()->page()->addKnob(0, 3, 1, 1, "20", "00", "0B", "ratio1.25");               // pitch fine
    editDetails()->page()->addGroupBox(1, 6, 1, 4);

    editDetails()->page()->newGroupBox("Portamento_purple");
    editDetails()->page()->addComboBox(0, 0, 1, 2, "20", "00", "0C", "bottom", Qt::AlignLeft); //portamento sw
    editDetails()->page()->addComboBox(1, 0, 1, 2, "30", "00", "1B");                          //portamento type
    editDetails()->page()->addDataKnob(0, 2, 2, 1, "20", "00", "0D", "PORTAMENTO_ratio1.25");  // portamento time
    editDetails()->page()->addSystemOverride(0, 0, 2, 3, "Structure", "20", "00", "00", "58", "less_than");
    editDetails()->page()->addGroupBox(2, 0, 1, 3);

    editDetails()->page()->newGroupBox(tr("Filter_purple"));
    editDetails()->page()->addComboBox(0, 0, 1, 1, "30", "00", "00");                     //filter type
    editDetails()->page()->addKnob(0, 1, 1, 1, "30", "00", "01", "ratio1.25");            //cutoff
    editDetails()->page()->addKnob(0, 2, 1, 1, "30", "00", "02", "ratio1.25");            //resonance
    editDetails()->page()->addSystemOverride(0, 0, 1, 3, "Structure", "20", "00", "00", "58", "less_than");
    editDetails()->page()->addGroupBox(2, 3, 1, 3);

    editDetails()->page()->newGroupBox(tr("Filter Cutoff_purple"));
    editDetails()->page()->addKnob(0, 0, 1, 1, "30", "00", "03", "ratio1.25");            //cutoff velo sens
    editDetails()->page()->addComboBox(0, 1, 1, 1, "30", "00", "04");                     //cutoff velo curve
    editDetails()->page()->addKnob(0, 2, 1, 1, "30", "00", "05", "ratio1.25");            //cutoff key follow
    editDetails()->page()->addKnob(0, 3, 1, 1, "30", "00", "06", "ratio1.25");            //cutoff nuance sens
    editDetails()->page()->addSystemOverride(0, 0, 1, 4, "Structure", "20", "00", "00", "58", "less_than");
    editDetails()->page()->addGroupBox(2, 6, 1, 4);

    editDetails()->addPage("00", "00", "7D", "00", "Tables");

    editDetails()->page()->newGroupBox(tr("TVF_purple"));
    editDetails()->page()->addKnob(0, 0, 1, 1, "30", "00", "07", "ratio1.25");            //env depth
    editDetails()->page()->addKnob(0, 1, 1, 1, "30", "00", "08", "ratio1.25");            //attack time
    editDetails()->page()->addKnob(0, 2, 1, 1, "30", "00", "09", "ratio1.25");            //decay time
    editDetails()->page()->addKnob(0, 3, 1, 1, "30", "00", "0A", "ratio1.25");            //sustain level
    editDetails()->page()->addKnob(0, 4, 1, 1, "30", "00", "0B", "ratio1.25");            //release time
    editDetails()->page()->addKnob(0, 5, 1, 1, "30", "00", "0C", "ratio1.25");            //attack velocity sens
    editDetails()->page()->addKnob(0, 6, 1, 1, "30", "00", "0D", "ratio1.25");            //attack nuance sens
    editDetails()->page()->addSystemOverride(0, 0, 1, 7, "Structure", "20", "00", "00", "58", "less_than");
    editDetails()->page()->addGroupBox(0, 0, 1, 6);

    editDetails()->page()->newGroupBox(tr("Pitch ENV_purple"));
    editDetails()->page()->addKnob(0, 0, 1, 1, "30", "00", "17", "ratio1.25");            //env vel sens
    editDetails()->page()->addKnob(0, 1, 1, 1, "30", "00", "18", "ratio1.25");            //env depth
    editDetails()->page()->addKnob(0, 2, 1, 1, "30", "00", "19", "ratio1.25");            //attack time
    editDetails()->page()->addKnob(0, 3, 1, 1, "30", "00", "1A", "ratio1.25");            //decay time
    editDetails()->page()->addSystemOverride(0, 0, 1, 4, "Structure", "20", "00", "00", "58", "less_than");
    editDetails()->page()->addGroupBox(0, 6, 1, 4);

    editDetails()->page()->newGroupBox(tr("TVA_purple"));
    editDetails()->page()->addKnob(0, 0, 1, 1, "30", "00", "10", "ratio1.25");            //attack time
    editDetails()->page()->addKnob(0, 1, 1, 1, "30", "00", "11", "ratio1.25");            //decay time
    editDetails()->page()->addKnob(0, 2, 1, 1, "30", "00", "12", "ratio1.25");            //sustain level
    editDetails()->page()->addKnob(0, 3, 1, 1, "30", "00", "13", "ratio1.25");            //release time
    editDetails()->page()->addKnob(0, 4, 1, 1, "30", "00", "14", "ratio1.25");            //attack velocity sense
    editDetails()->page()->addKnob(0, 5, 1, 1, "30", "00", "15", "ratio1.25");            //attack nuance sense
    editDetails()->page()->addKnob(0, 6, 1, 1, "30", "00", "16", "ratio1.25");            //leve; nuance sense
    editDetails()->page()->addComboBox(0, 7, 1, 1, "20", "00", "0F");                     //TVA release mode
    editDetails()->page()->addSystemOverride(0, 0, 1, 8, "Structure", "20", "00", "00", "58", "less_than");
    editDetails()->page()->addGroupBox(1, 0, 1, 7);

    editDetails()->page()->newGroupBox(tr("Velocity_purple"));
    editDetails()->page()->addKnob(0, 0, 1, 1, "30", "00", "0E", "ratio1.25");                          //level velocity sens
    editDetails()->page()->addComboBox(0, 1, 1, 1, "30", "00", "0F");                                   //velocity curve type
    editDetails()->page()->addSystemOverride(0, 0, 1, 2, "Structure", "20", "00", "00", "58", "less_than");
    editDetails()->page()->addGroupBox(1, 7, 1, 3);

    editDetails()->page()->newGroupBox(tr("LFO 1_purple"));
    editDetails()->page()->addKnob(0, 0, 1, 1, "30", "00", "1E", "ratio1.25");                          //pitch depth
    editDetails()->page()->addKnob(0, 1, 1, 1, "30", "00", "1F", "ratio1.25");                          //TVF depth
    editDetails()->page()->addKnob(0, 2, 1, 1, "30", "00", "20", "ratio1.25");                          //TVA depth
    editDetails()->page()->addKnob(0, 3, 1, 1, "30", "00", "21", "ratio1.25");                          //pan depth
    editDetails()->page()->addDataKnob(0, 4, 1, 1, "30", "00", "1C", "RATE_ratio1.25", "bottom", 120);  //Rate
    editDetails()->page()->addSystemOverride(0, 0, 1, 5, "Structure", "20", "00", "00", "58", "less_than");
    editDetails()->page()->addGroupBox(2, 0, 1, 5);

    editDetails()->page()->newGroupBox(tr("LFO 2_purple"));
    editDetails()->page()->addKnob(0, 0, 1, 1, "30", "00", "24", "ratio1.25");                          //pitch depth
    editDetails()->page()->addKnob(0, 1, 1, 1, "30", "00", "25", "ratio1.25");                          //TVF depth
    editDetails()->page()->addKnob(0, 2, 1, 1, "30", "00", "26", "ratio1.25");                          //TVA depth
    editDetails()->page()->addKnob(0, 3, 1, 1, "30", "00", "27", "ratio1.25");                          //pan depth
    editDetails()->page()->addDataKnob(0, 4, 1, 1, "30", "00", "22", "RATE_ratio1.25", "bottom", 120);  //Rate
    editDetails()->page()->addSystemOverride(0, 0, 1, 5, "Structure", "20", "00", "00", "58", "less_than");
    editDetails()->page()->addGroupBox(2, 5, 1, 5);

    editDetails()->addPage("00", "00", "7D", "01", "Tables");
}
