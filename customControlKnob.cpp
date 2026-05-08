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

#include "customControlKnob.h"
#include "MidiTable.h"
#include "SysxIO.h"
#include "Preferences.h"

customControlKnob::customControlKnob(QWidget *parent, 
                                     QString hex1, QString hex2, QString hex3,
                                     QString background, QString direction, int lenght)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double multiplier = 1.00;
    if(background.contains("ratio1.25")){multiplier = 1.25;};
    if(background.contains("ratio1.5")){multiplier = 1.5;};
    if(background.contains("ratio1.75")){multiplier = 1.75;};
    if(background.contains("ratio2")){multiplier = 2;};
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok)*multiplier;
    double fratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok)*multiplier;

    this->display = new QLineEdit(this);
    this->label = new customControlLabel(this);
    this->hex1 = hex1;
    this->hex2 = hex2;
    this->hex3 = hex3;
    this->area = background;

    MidiTable *midiTable = MidiTable::Instance();
    if (this->area != "System")
    {
        this->area = "Structure";
    };

    Midi items = midiTable->getMidiMap(this->area, hex1, hex2, hex3);

    this->label->setText(items.customdesc);
    this->label->setUpperCase(true);

    this->knob = new customKnob(this, hex1, hex2, hex3, background, this->area);
    this->knob->setWhatsThis(tr("hold down mouse button and drag up/down for quick adjustment")
                             + "<br>" + tr("use scroll wheel or up/down arrow keys for fine adjustment"));

    this->display->setObjectName("editdisplay");
    QFont Sfont( "Arial", 10*fratio, QFont::Normal);
    this->display->setFont(Sfont);
    this->display->setFixedWidth(lenght*ratio);
    this->display->setFixedHeight(16*ratio);
    this->display->setAlignment(Qt::AlignCenter);
    this->display->setDisabled(true);

    if(direction.contains("left"))
    {

    }
    else if(direction.contains("right") || direction.contains("hide"))
    {
        this->label->setAlignment(Qt::AlignLeft);
        this->display->setFixedWidth(lenght*ratio);

        QVBoxLayout *displayLayout = new QVBoxLayout;
        displayLayout->setContentsMargins(0,0,0,0);
        displayLayout->setSpacing(0);
        displayLayout->addStretch(0);
        displayLayout->addWidget(this->label, 0, Qt::AlignLeft);
        displayLayout->addWidget(this->display, 0, Qt::AlignLeft);
        displayLayout->addStretch(0);

        QHBoxLayout *mainLayout = new QHBoxLayout;
        mainLayout->setContentsMargins(0,0,0,0);
        mainLayout->setSpacing(0);
        if(!direction.contains("hide"))
        {
            mainLayout->addWidget(this->knob, 0, Qt::AlignCenter);
        }
        else
        {
            this->knob->hide();
        };
        mainLayout->addLayout(displayLayout);

        this->setLayout(mainLayout);
        this->setFixedHeight(this->knob->height()*ratio);

    }
    else if(direction.contains("top"))
    {

    }
    else if(direction.contains("bottom"))
    {
        this->label->setAlignment(Qt::AlignCenter);
        this->display->setFixedWidth(lenght*ratio);

        QVBoxLayout *mainLayout = new QVBoxLayout;
        mainLayout->setContentsMargins(0,0,0,0);
        mainLayout->setSpacing(0);
        mainLayout->addWidget(this->label, 0, Qt::AlignCenter);
        mainLayout->addWidget(this->knob, 0, Qt::AlignCenter);
        mainLayout->addWidget(this->display, 0, Qt::AlignCenter);
        mainLayout->addStretch(0);
        this->setLayout(mainLayout);
        this->setFixedHeight((this->knob->height() + 16 + 12)*ratio);
    }
    else if(direction.contains("System"))
    {
        this->label->setAlignment(Qt::AlignCenter);
        this->display->setFixedWidth(lenght*ratio);
        QVBoxLayout *mainLayout = new QVBoxLayout;
        mainLayout->setContentsMargins(0,0,0,0);
        mainLayout->setSpacing(0);
        mainLayout->addWidget(this->label, 0, Qt::AlignCenter);
        mainLayout->addWidget(this->knob, 0, Qt::AlignCenter);
        mainLayout->addWidget(this->display, 0, Qt::AlignCenter);
        mainLayout->addStretch(0);
        this->setLayout(mainLayout);
        this->setFixedHeight((this->knob->height() + 16 + 12)*ratio);
    };

    QObject::connect(this->parent(), SIGNAL( dialogUpdateSignal() ),
                     this, SLOT( dialogUpdateSignal() ));

    QObject::connect(this, SIGNAL( updateSignal() ),
                     this->parent(), SIGNAL( updateSignal() ));

    QObject::connect(this, SIGNAL( updateDisplay(QString) ),
                     this->display, SLOT( setText(QString) ));

    // QObject::connect(this, SIGNAL( updateDisplay(QString) ),
    //this->parent(), SLOT( updateDisplay(QString) ));
}

void customControlKnob::paintEvent(QPaintEvent *)
{

}

void customControlKnob::dialogUpdateSignal()
{
    SysxIO *sysxIO = SysxIO::Instance();

    int value = sysxIO->getSourceValue(this->area, this->hex1, this->hex2, this->hex3);
    this->knob->setValue(value);

    QString valueHex = QString::number(value, 16).toUpper();
    if(valueHex.length() < 2) valueHex.prepend("0");

    MidiTable *midiTable = MidiTable::Instance();
    QString valueStr = midiTable->getValue(this->area, hex1, hex2, hex3, valueHex);
    emit updateDisplay(valueStr);
}
