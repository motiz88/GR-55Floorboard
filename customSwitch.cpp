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

#include <QtWidgets>
#include "customSwitch.h"
#include "Preferences.h"

customSwitch::customSwitch(bool active, QWidget *parent, QString hex1, QString hex2, QString hex3,
                           QString imagePath)
                               : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);
    invert = false;
    this->hex1 = hex1;
    if(hex2 == "INVERT") {
        invert = true;
        this->hex2 = "00";
        this->imagePath = ":/images/switch_invert.png";
    } else {
        this->hex2 = hex2;
        this->imagePath = imagePath;
    };

    this->hex3 = hex3;
    this->active = active;

    QSize imageSize = QPixmap(imagePath).size();
    this->switchSize = QSize(imageSize.width(), imageSize.height()/3);
    this->imageRange = 1;
    this->setOffset(0);
    this->setFixedSize(switchSize*ratio);

    QObject::connect(this, SIGNAL( valueChanged(bool, QString, QString, QString) ),
                     this->parent(), SLOT( valueChanged(bool, QString, QString, QString) ));
}

void customSwitch::paintEvent(QPaintEvent *)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);

    QRectF target(0.0 , 0.0, switchSize.width()*ratio, switchSize.height()*ratio);
    QRectF source(0.0, yOffset, switchSize.width(), switchSize.height());
    QPixmap image(imagePath);

    QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
    painter.drawPixmap(target, image, source);
}

void customSwitch::setOffset(signed int imageNr)
{
    this->yOffset = imageNr*switchSize.height();
    this->update();
}

void customSwitch::mousePressEvent(QMouseEvent *event)
{
    if ( event->button() == Qt::LeftButton )
    {
        this->dragStartPosition = event->pos();
        setFocus();
        setOffset(2);
        event->accept();
    };
}

void customSwitch::mouseReleaseEvent(QMouseEvent *event)
{
    if ( event->button() == Qt::LeftButton )
    {
        if(active)
        {
            setOffset(0);
            emitValue(false);
        }
        else
        {
            setOffset(1);
            emitValue(true);
        };
        clearFocus();
        event->accept();
    };
}

void customSwitch::wheelEvent(QWheelEvent *event)
{
    if (!event->angleDelta().isNull())
    {
        if(active)
        {
            if(invert){setOffset(1);}else{setOffset(0);};
            emitValue(false);
        }
        else
        {
            if(invert){setOffset(0);}else{setOffset(1);};
            emitValue(true);
        };
        clearFocus();
        event->accept();
    };
}

void customSwitch::emitValue(bool value)
{
    this->active = value;
    if (value != m_value) { this->m_value = value; };
     emit valueChanged((bool)value, this->hex1, this->hex2, this->hex3);
}

void customSwitch::mouseMoveEvent(QMouseEvent *event)
{
    if (!(event->buttons() == Qt::LeftButton) && (event->pos() - dragStartPosition).manhattanLength() < QApplication::startDragDistance())
    {
        event->accept();
        return;
    };
}

void customSwitch::setValue(bool value)
{
    this->active = value;
    if(active)
    {
        setOffset(1);
    }
    else
    {
        setOffset(0);
    };
    clearFocus();
}
