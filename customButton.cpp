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
#include "customButton.h"
#include "globalVariables.h"
#include "Preferences.h"
#include <QTouchEvent>

customButton::customButton(bool active, QPoint buttonPos, QWidget *parent, QString hex1, QString hex2, QString hex3, 
						   QString imagePath)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);

	this->hex1 = hex1;
	this->hex2 = hex2;
	this->hex3 = hex3;
	this->active = active;
	this->imagePath = imagePath;
    QSize imageSize = QPixmap(imagePath).size();
    this->buttonSize =  QSize(imageSize.width(), imageSize.height()/4);
	this->buttonPos = buttonPos;
	setOffset(0);
    setGeometry(buttonPos.x(), buttonPos.y(), buttonSize.width()*ratio, buttonSize.height()*ratio);

	timer = new QTimer(this);
	QObject::connect(this, SIGNAL( valueChanged(bool, QString, QString, QString) ),
                this->parent(), SLOT( valueChanged(bool, QString, QString, QString) ));
}

customButton::customButton(QString text, bool active, QPoint buttonPos, QWidget *parent, 
						   QString imagePath)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);
    double fratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);

	this->active = active;
	this->text = text;
	this->imagePath = imagePath;
    QSize imageSize = QPixmap(imagePath).size();
    this->buttonSize =  QSize(imageSize.width(), imageSize.height()/4);
	this->buttonPos = buttonPos;
	setOffset(0);
    setGeometry(buttonPos.x(), buttonPos.y(), buttonSize.width()*ratio, buttonSize.height()*ratio);

    textLabel = new QLabel(this);
	textLabel->setObjectName("button");
    QFont Mfont( "Arial", 9*fratio, QFont::Normal);
    textLabel->setFont(Mfont);
	textLabel->setText(this->text);
	textLabel->setAlignment(Qt::AlignCenter);
    textLabel->setGeometry(0, (buttonSize.height() - textLabel->height())/2*ratio, buttonSize.width()*ratio, textLabel->height()*ratio);

	timer = new QTimer(this);
    QObject::connect(timer, SIGNAL(timeout()), this, SLOT(blink()) );

	QObject::connect(this, SIGNAL( valueChanged(bool, QString, QString, QString) ),
                this->parent(), SLOT( valueChanged(bool, QString, QString, QString) ));
}

void customButton::setText(QString txt)
{
    textLabel->setText(txt);
};

void customButton::paintEvent(QPaintEvent *)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);

    QRectF target(0.0 , 0.0, buttonSize.width()*ratio, buttonSize.height()*ratio);
	QRectF source(0.0, yOffset, buttonSize.width(), buttonSize.height());
	QPixmap image(imagePath);

	QPainter painter(this);
    painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
	painter.drawPixmap(target, image, source);
}

void customButton::setOffset(signed int imageNr)
{
	this->yOffset = imageNr*buttonSize.height();
	this->update();
}

void customButton::mousePressEvent(QMouseEvent *event)
{
    if ( event->button() == Qt::LeftButton )
	{	
        this->dragStartPosition = event->pos();
		if(active)
		{
			setOffset(3);
		}
		else
		{
			setOffset(1);
		};
		setFocus();
	};
    event->accept();
}

void customButton::mouseReleaseEvent(QMouseEvent *event)
{
    if ( event->button() == Qt::LeftButton )
	{	
		if(active)
		{
			setOffset(0);
			setBlink(false);
			emitValue(false);
		}
		else
		{
			setOffset(2);
			emitValue(true);
		};
		clearFocus();
	};
    event->accept();
}

void customButton::emitValue(bool value)
{
    this->active = value;
		if(this->hex1.isEmpty() && this->hex2.isEmpty() && this->hex3.isEmpty())
		{
			emit valueChanged((bool)value);
		}
		else
		{
			emit valueChanged((bool)value, this->hex1, this->hex2, this->hex3);
		};
}

void customButton::mouseMoveEvent(QMouseEvent *event)
{
    if (!(event->buttons() == Qt::LeftButton) && (event->pos() - dragStartPosition).manhattanLength() < QApplication::startDragDistance())
	{
        event->accept();
        return;
	};
}

void customButton::wheelEvent(QWheelEvent *event)
{
    if (!event->angleDelta().isNull())
    {
        if(active)
        {
            setOffset(0);
            setBlink(false);
            emitValue(false);
        }
        else
        {
            setOffset(2);
            emitValue(true);
        };
        clearFocus();
        event->accept();
    };
}

void customButton::setValue(bool value)
{
	this->active = value;
	if(active)
	{
		setOffset(2);
	}
	else
	{
		setOffset(0);
	};
    clearFocus();
}

void customButton::setBlink(bool value)
{
	 if(value)
	 {
		timer->start(buttonBlinkInterval);
	 }
	 else
	 {
		timer->stop();
		if(active)
		{
			setOffset(2);
		}
		else
		{
			setOffset(0);
		};
	 };
}

void customButton::blink()
{
	if(on)
	{
		on = false;
		setOffset(0);
	}
	else
	{
		on = true;
		setOffset(2);
	};
	clearFocus();
}
