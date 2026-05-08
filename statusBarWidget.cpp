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
#include "statusBarWidget.h"
#include "Preferences.h"

statusBarWidget::statusBarWidget(QWidget *parent)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);

    this->progressBar = new QProgressBar(this);
    this->progressBar->setTextVisible(false);
    this->progressBar->setFixedSize(80*ratio, 13*ratio);
    this->progressBar->setRange(0, 100);
    this->progressBar->setValue(0);

    this->symbol = new statusBarSymbol(this);
    this->symbol->setValue(0);
    this->timer = new QTimer;

    QFont labelFont;
    labelFont.setFamily("Arial");
    labelFont.setPixelSize(11*ratio);

    QFont dBugFont;
    dBugFont.setFamily("Arial");
    dBugFont.setPixelSize(8*ratio);

    this->label = new QLabel(this);
    this->label->setFixedWidth(150*ratio);
    this->label->setText("");
    this->label->setFont(labelFont);

    this->dBuglabel = new QStatusBar(this);
    this->dBuglabel->setFixedWidth(950*ratio);
    this->dBuglabel->showMessage(tr(""));
    this->dBuglabel->setFont(dBugFont);

    QHBoxLayout *widgetLayout = new QHBoxLayout;
    widgetLayout->setContentsMargins(0,0,0,0);
    widgetLayout->addWidget(this->progressBar, Qt::AlignCenter);
    widgetLayout->addWidget(this->symbol, Qt::AlignCenter);
    widgetLayout->addWidget(this->label, Qt::AlignCenter);
    widgetLayout->addWidget(this->dBuglabel, Qt::AlignCenter);
    widgetLayout->addStretch(0);
    this->setLayout(widgetLayout);
    QObject::connect(this->timer, SIGNAL(timeout()), this, SLOT(dBugMsg()));
    this->timer->start(100);
}

void statusBarWidget::setStatusMessage(QString message)
{
    this->label->setText(message);
}

void statusBarWidget::setStatusdBugMessage(QString dBug)
{
    last.prepend("    "+dBug);
    Preferences *preferences = Preferences::Instance(); // Load the preferences.
    if(preferences->getPreferences("Midi", "DBug", "bool")=="true")
    {
        this->dBuglabel->showMessage(last, 30000);
    }
    else
    {
        this->dBuglabel->showMessage(last, 10000);
    };
}

void statusBarWidget::setStatusProgress(int value)
{
    this->progressBar->setValue(value);
}

void statusBarWidget::setStatusSymbol(int value)
{
    this->symbol->setValue(value);
}

void statusBarWidget::dBugMsg()
{
    if(progressBar->value()>0)progressBar->setValue(progressBar->value()-5);
    this->last.prepend(" ");
    this->dBuglabel->showMessage(last, 100);
    if(last.size()>400) last.truncate(400);
    if(last.size()>60) last.remove(last.size()-2, 2);
}


