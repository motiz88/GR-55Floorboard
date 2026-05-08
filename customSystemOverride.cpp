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

#include "customSystemOverride.h"
//#include "MidiTable.h"
#include "SysxIO.h"
#include "Preferences.h"

customSystemOverride::customSystemOverride(QWidget *parent,
                                           QString hex0, QString hex1, QString hex2, QString hex3,
                                           QString index, QString type, int rowSpan, int columnSpan)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);
    double fratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);
    QFont Sfont( "Arial", 8*fratio, QFont::Bold);

    this->label = new customControlLabel(this);
    this->label2 = new customControlLabel(this);
    this->area = hex0;
    this->hex1 = hex1;
    this->hex2 = hex2;
    this->hex3 = hex3;
    this->index = index;
    this->type = type;
    this->rowSpan =rowSpan;
    this->columnSpan = columnSpan;
    this->label->setText("OVERRIDE BY");
    if(hex0.contains("System"))
    {
        this->label2->setText("SYSTEM SETTING");
    }
    else
    {
        this->label2->setText("PATCH SETTING");
    };
    this->label->setFont(Sfont);
    this->label2->setFont(Sfont);
    this->label->setAlignment(Qt::AlignTop);
    this->label2->setAlignment(Qt::AlignTop);

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->setContentsMargins(20*ratio,20*ratio,20*ratio,20*ratio);
    mainLayout->setSpacing(0);
    mainLayout->addStretch(0);
    mainLayout->addWidget(this->label, 0, Qt::AlignTop);
    mainLayout->addWidget(this->label2, 0, Qt::AlignTop);
    mainLayout->setSpacing(20*ratio);

    this->setLayout(mainLayout);

    QObject::connect(this->parent(), SIGNAL( dialogUpdateSignal() ),
                     this, SLOT( dialogUpdateSignal() ));

    QObject::connect(this->parent(), SIGNAL( updateSignal() ),
                     this, SLOT( dialogUpdateSignal() ));

    QObject::connect(this->parent(), SIGNAL( timerUpdateSignal() ),
                     this, SLOT( dialogUpdateSignal() ));

}

void customSystemOverride::paintEvent(QPaintEvent *)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);

    /*DRAWS BLACK BACKGROUND FOR MASKING */
    QPixmap image(":images/override.png");

    QRectF target(0.0, 0.0, (this->width()*(this->columnSpan))*ratio, (this->height()*(this->rowSpan))*ratio);
    QRectF source(0.0, 0.0, this->width(), this->height());

    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter.drawPixmap(target, image, source);
}

void customSystemOverride::dialogUpdateSignal()
{
    SysxIO *sysxIO = SysxIO::Instance();
    bool ok;
    int value = sysxIO->getSourceValue(this->area, this->hex1, this->hex2, this->hex3);
    int indexValue = this->index.toInt(&ok, 16);
    if(type.contains("more_than")){if(value > indexValue){this->show();}else{this->hide();};};
    if(type.contains("less_than")){if(value < indexValue){this->show();}else{this->hide();};};
    if(type.contains("equal")){if(value == indexValue){this->show();}else{this->hide();};};
    if(type.contains("not_equal")){if(value != indexValue){this->show();}else{this->hide();};};
}
