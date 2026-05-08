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

#include "midiIO.h"
#include "SysxIO.h"
#include "globalVariables.h"
#include "RtMidi.h"
#include "Preferences.h"

//#include <iostream>
#include <cstdlib>

int midiIO::bytesTotal = 0;
int midiIO::bytesReceived = 0;
bool midiIO::dataReceive = false;
QString midiIO::sysxBuffer;
QString midiIO::msgType = "name";
RtMidiOut *midiout = new RtMidiOut();
RtMidiIn *midiin = new RtMidiIn();

midiIO::midiIO()
{
    this->midi = false; // Set this to false until required;
    /* Connect signals */
    SysxIO *sysxIO = SysxIO::Instance();
    QObject::connect(this, SIGNAL(setStatusSymbol(int)), sysxIO, SIGNAL(setStatusSymbol(int)));
    QObject::connect(this, SIGNAL(setStatusProgress(int)), sysxIO, SIGNAL(setStatusProgress(int)));
    QObject::connect(this, SIGNAL(setStatusMessage(QString)), sysxIO, SIGNAL(setStatusMessage(QString)));
    QObject::connect(this, SIGNAL(setStatusdBugMessage(QString)), sysxIO, SIGNAL(setStatusdBugMessage(QString)));
    QObject::connect(this, SIGNAL(errorSignal(QString, QString)), sysxIO, SLOT(errorSignal(QString, QString)));
    QObject::connect(this, SIGNAL(replyMsg(QString)),	sysxIO, SLOT(receiveSysx(QString)));
    QObject::connect(this, SIGNAL(midiFinished()), sysxIO, SLOT(finishedSending()));
    QObject::connect(this, SIGNAL(errorEvent()), sysxIO, SLOT(errorEvent()));
    this->timer = new QTimer(this);
    QObject::connect(this->timer, SIGNAL(timeout()), this, SLOT(getData()));
    this->delay = new QTimer(this);
    QObject::connect(this->delay, SIGNAL(timeout()), this, SLOT(timerOn()));
    QObject::connect(this, SIGNAL(midiData(QString)), sysxIO, SLOT(receiveEvent(QString)));
    QObject::connect(this, SIGNAL(timerSignal(bool)), this, SLOT(timerOp(bool)));
    QObject::connect(sysxIO, SIGNAL(closeMidiPorts()), this, SLOT(closePorts()));
}
midiIO::~midiIO()
{
    this->timer->stop();
    midiout->closePort();
    midiin->closePort();
}

void midiIO::closePorts()
{
    qDebug() << "close midi ports";
    this->timer->stop();
    midiout->closePort();
    midiin->closePort();
}

void midiIO::timerOp(bool tmr)
{
    if(tmr==true)
    {
        this->timer->start(5);
    }
    else
    {
        this->timer->stop();
    };
}

void midiIO::timerOn()
{

    this->timer->start(5);
}

/*********************** queryMidiOutDevices() *****************************
 * Retrieves all MIDI Out devices installed on your system and stores them
 * as a QList of QStrings and device id's.
 *************************************************************************/
void midiIO::queryMidiOutDevices()
{
    std::string portName;
    uint outPorts;
    this->midiOutDevices.clear();
    try
    {
        outPorts = midiout->getPortCount();      /* Check outputs. */
        for (uint i=0; i<outPorts; i++)
        {
            portName = midiout->getPortName(i);
            QString name = QString::fromStdString(portName);
#if defined(Q_OS_WIN)
            name.chop(2);
#endif
            if(name.contains("GR-55")){name = "GR-55";};
            this->midiOutDevices.append(name);
        };
    }
    catch (RtMidiError &error)
    {
        emit errorSignal(tr("Midi Output Error"), tr("port availability error"));
        emit setStatusdBugMessage(QString::fromStdString( error.getMessage()));
        this->midiOutDevices.append("Device access error");
        emit errorEvent();
        emit this->timerSignal(false);
        midiout->closePort();
        //goto cleanup;
    };
    if (outPorts < 1)
    {
        this->midiOutDevices.push_back(tr("no midi device available"));
        emit this->timerSignal(false);
    };
    /* Clean up */
//cleanup:
    return;
}

QList<QString> midiIO::getMidiOutDevices()
{
    queryMidiOutDevices();
    return this->midiOutDevices;
}

/*********************** queryMidiInDevices() ******************************
 * Retrieves all MIDI In devices installed on your system and stores them
 * as a QList of QStrings and device id's.
 *************************************************************************/
void midiIO::queryMidiInDevices()
{
    std::string portName;
    uint inPorts;
    this->midiInDevices.clear();
    try
    {
        inPorts = midiin->getPortCount();      /* Check inputs. */
        for ( uint i=0; i<inPorts; i++ )
        {
            portName = midiin->getPortName(i);
            QString name = QString::fromStdString(portName);
#if defined(Q_OS_WIN)
            name.chop(2);
#endif 
            if(name.contains("GR-55")){name = "GR-55";};
            this->midiInDevices.append(name);
        };
    }
    catch (RtMidiError &error)
    {
        emit errorSignal(tr("Midi Input Error"), tr("port availability error"));
        emit setStatusdBugMessage(QString::fromStdString( error.getMessage()));
        this->midiInDevices.append("Device access error");
        emit this->timerSignal(false);
        emit errorEvent();
        midiin->closePort();
        //goto cleanup;
    };
    if (inPorts < 1)
    {
        this->midiInDevices.push_back(tr("no midi device available"));
        emit this->timerSignal(false);
    };
    // Clean up
//cleanup:
    return;
}

QList<QString> midiIO::getMidiInDevices()
{
    queryMidiInDevices();
    return this->midiInDevices;
}

/*********************** sendMsg() **********************************
 * Prepares the sysx message before sending on the MIDI Out device. It
 * converts the message from a QString to a std::vector and opens, sends
 * and closes the MIDI device.
 *************************************************************************/
void midiIO::sendSysx(QString sysxOutMsg)
{
    int wait = 0;
    int s = sysxOutMsg.size()/100;
    int p=0;
    int retryCount = 0;
    std::vector<uchar> message;
    QString debug;

RETRY:
    try{
        if(midiout->getPortCount() < 1)
        {
            return;
        };

        if(!midiout->isPortOpen())
        {
            midiout->openPort(midiOutPort);  // Open selected port.
        };

        for(int i=0;i<sysxOutMsg.length();++i)
        {
            QString hex = sysxOutMsg.mid(i, 2);          
            bool ok;
            message.push_back(uchar(hex.toInt(&ok, 16)));		// insert the char* string into a std::vector
            debug.append(hex);
            wait++;
            p=p+s;
            emit setStatusProgress(wait*QRandomGenerator::global()->generateDouble()*10);
            i=i+1;

            if(hex=="F7")
            {
                midiout->sendMessage(&message);
                //qDebug() << "sendMsg=" << msgType << debug;
                message.clear();
                msleep(10);
                debug.clear();
            };
        };
        //goto cleanup;
    }
    catch (RtMidiError &error)
    {
        //msleep(100);
        retryCount = retryCount + 1;
        if (retryCount < 4)
        {
            goto RETRY;
        };
        emit errorSignal(tr("Syx Output Error"), tr("data error"));
        emit setStatusdBugMessage(QString::fromStdString( error.getMessage()));
        emit errorEvent();
        midiout->closePort();
        qDebug() << "RtMidiOut Error" << QString::fromStdString( error.getMessage());
        //goto cleanup;
    };
    /* Clean up */
//cleanup:
    //if(midiout->isPortOpen()) midiout->closePort();
    return;
}

/*********** send midi messages *******************************/
void midiIO::sendMidiMsg(QString sysxOutMsg)
{
    uint nPorts = midiout->getPortCount();   // Check available ports.
    if ( nPorts < 1 )
    {
        return;
    };
    try {
        if(!midiout->isPortOpen()) { midiout->openPort(midiOutPort); };	// Open selected port.

        std::vector<uchar> message;
        for(int i=0;i<sysxOutMsg.length();++i)
        {
            QString hex;
            hex.append(sysxOutMsg.mid(i, 2));
            bool ok;
            message.push_back(char(hex.toUInt(&ok, 16)));		// insert the char* string into a std::vector
            i=i+1;
        };
        midiout->sendMessage(&message);  // send the midi data as a std::vector

        //goto cleanup;
    }
    catch (RtMidiError &error)
    {
        emit errorSignal(tr("Midi Output Error"), tr("data error"));
        emit setStatusdBugMessage(QString::fromStdString( error.getMessage()));
        emit errorEvent();
        midiout->closePort();
        qDebug() << "RtMidiOut Error" << QString::fromStdString( error.getMessage());
        //goto cleanup;
    };

//cleanup:
    //msleep(25);
    //if(midiout->isPortOpen()) midiout->closePort();
    return;
}

void midiIO::receiveMsg()
{
    count = 0;
    bool ok;
    int loopCount=0;
    emit setStatusSymbol(3);
    int q = 1;
    int x = 0;
    int s = 1;
    int t = 1;
    if (msgType == "patch"){ loopCount = q*300; count = patchReplySize; }
    else if(msgType == "system"){ loopCount = q*600; count = 1173; }
    else if(msgType == "mpt"){ loopCount = q*200; count = 397; }
    else if (msgType == "name") { loopCount = q*50; count = 29; }
    else if (msgType == "identity") { loopCount = q*50; count = 15; }
    else if (msgType == "write") { loopCount = q*200; count = 40; }
    else if(msgType == "block") {loopCount = 100; count = (sysxOutMsg.mid(26, 2).toInt(&ok,16)*128)+(sysxOutMsg.mid(28, 2).toInt(&ok,16))+13;}
    else  { loopCount = q*10; count = 0; };

    try {
        if(midiin->getPortCount() < 1 )
        {
            return;
        };
        midiin->ignoreTypes(false, true, true);  //don,t ignore sysex messages, but ignore other crap like active-sensing
        if(!midiin->isPortOpen())
        {
            midiin->openPort(midiInPort);
        };
        emit timerSignal(false);
        sendSysx(sysxOutMsg);      // send the data request message out

        while (x<loopCount && sysxBuffer.size()/2 < count)  // wait until exact bytes received or timeout
        {
            msleep(5);
            getMsg();
            s = ((this->sysxBuffer.size()*50)+1)/(count+1);
            t = (x*100)/loopCount;
            if(s>t){t=s;};
            emit setStatusProgress(t);
            x++;
        };                   // time it takes to get all sysx messages in.
    }
    catch (RtMidiError &error)
    {
        emit errorSignal(tr("Midi Input Error"), tr("data error"));
        emit setStatusdBugMessage(QString::fromStdString( error.getMessage()));
        emit errorEvent();
        if(midiin->isPortOpen())midiin->closePort();
        qDebug() << "RtMidiIn Error" << QString::fromStdString( error.getMessage());
    };


    emit setStatusProgress(100);
    this->sysxInMsg = this->sysxBuffer;		   //get the returning data string
    dataReceive = true;
    //if(midiin->isPortOpen())midiin->closePort();
}

void midiIO::getMsg()
{
    try{
        emit setStatusSymbol(3);
        midiin->ignoreTypes(false, true, true);       //don,t ignore sysex messages, but ignore other crap like active-sensing
       // if(!midiin->isPortOpen()) {midiin->openPort(this->midiInPort);};            // open the midi in port
        std::vector<unsigned char> message;
        double stamp = midiin->getMessage(&message);
        Q_UNUSED(stamp);
        QString rxData;

        for (uint i=0; i<message.size(); i++ )
        {
            uint n = uint(message.at(i));					// convert std::vector to QString
            QString hex = QString::number(n, 16).toUpper();
            if (hex.length() < 2) hex.prepend("0");
            rxData.append(hex);
        };
        QString debug;

        if(rxData[0]==QString("8")){debug.append("NoteOff removed  "); rxData.clear();};
        if(rxData[0]==QString("9")){debug.append("NoteOn  removed  "); rxData.clear();};
        if(rxData[0]==QString("A")){debug.append("AfterTouch removed  "); rxData.clear();};
        if(rxData[0]==QString("B")){debug.append("CC# removed  "); rxData.clear();};
        if(rxData[0]==QString("C")){debug.append("P.C.# removed  "); rxData.clear();};
        if(rxData[0]==QString("D")){debug.append("AfterTouch removed  "); rxData.clear();};
        if(rxData[0]==QString("E")){debug.append("PitchWheel removed  "); rxData.clear();};
        if(rxData[0]==QString("F") && rxData.at(1)!=QString("0") && rxData.at(1)!=QString("7")){debug.append("Event removed  "); rxData.clear();};
        if(rxData.contains("F8")){debug.append("F8 removed  "); rxData.remove(rxData.indexOf("F8"), 2);};
        if(rxData.contains("FE")){debug.append("FE removed  "); rxData.remove(rxData.indexOf("FE"), 2);};
        //if(rxData.contains(sysxOutMsg)){rxData.remove(0, sysxOutMsg.size()*2);};
        if(rxData.contains("F041100051")){rxData.clear(); debug.append("V-Link removed  ");};
        if(rxData.contains("F0411000005311")){rxData.clear(); debug.append("loopback removed  ");};
        if(rxData.contains("F07E100601F7")){rxData.clear(); debug.append("loopback removed  ");};
        if(!debug.isEmpty())
        {
            qDebug() << "midiIO::getMsg()= " << debug;
            emit setStatusdBugMessage("midi in data " + debug);
        };
        if(rxData.size()>16)
        {
            sysxBuffer.append(rxData);
        };
    }
    catch(RtMidiError &error)
    {
        emit errorSignal(tr("getMsg() Midi Input Error"), tr("data error"));
        emit setStatusdBugMessage(QString::fromStdString( error.getMessage()));
        emit errorEvent();
        qDebug() << "RtMidiIn Error" << QString::fromStdString( error.getMessage());
        if(midiin->isPortOpen()) midiin->closePort();
    };
    return;
}

void midiIO::getData()
{
    try{
        setPorts();
        if(this->midiInPort>-1 && this->midiInPort<20)
        {
            midiin->ignoreTypes(false, true, true);
            if(!midiin->isPortOpen())
            {
                midiin->openPort(this->midiInPort);
            };
            std::vector<uchar> message;
            double stamp = midiin->getMessage(&message);
            Q_UNUSED(stamp);
            QString rxData;

            for (uint i=0; i<message.size(); i++)
            {
                QString hex = QString::number(uint(message.at(i)), 16).toUpper();
                if (hex.length() < 2) hex.prepend("0");
                rxData.append(hex);
            };
            //if(rxData.size()>1) qDebug() << "getData=" << rxData;
            if(rxData.contains(idReplyPatern) || rxData.contains("F0411000005312")) {sysxBuffer.append(rxData); rxData.clear();};
            if(rxData.size()>1)
            {
                emit midiData(rxData);
                rxData.clear();
                emit setStatusProgress(50);
            };
        };
    }
    catch (RtMidiError &error)
    {
        if(midiin->isPortOpen())midiin->closePort();
        emit errorSignal(tr("getData() Midi Input Error"), tr("data error"));
        emit setStatusdBugMessage(QString::fromStdString( "getData() " + error.getMessage()));
        emit errorEvent();
        qDebug() << "RtMidiIn Error" << QString::fromStdString( error.getMessage());
    };
    return;
}

/**************************** run() **************************************
 * New QThread that processes the sysex or midi message and handles if yes
 * or no it has to start receiving a reply on the MIDI In device midiIn. If
 * so midiCallback() will handle the receive of the incomming sysx message.
 *************************************************************************/
void midiIO::run()
{
    emit timerSignal(false);
    int repeat = 5;
    if(midi && midiMsg.size() > 1)	// Check if we are going to send sysx or midi data & have an actual midi message to send.
    {
        if (midiMsg.size() <= 6)		// if the midi message is <= 3 words
        {
            sysxOutMsg = midiMsg;   // use the same sending routine as sysx messages.
            sendMidiMsg(sysxOutMsg);
        }
        else
        {
            sysxOutMsg = midiMsg.mid(0,6);
            sendMidiMsg(sysxOutMsg);
            sysxOutMsg = midiMsg.mid(6,6);
            sendMidiMsg(sysxOutMsg);
            sysxOutMsg = midiMsg.mid(12,4);
            sendMidiMsg(sysxOutMsg);
        };
        emit setStatusSymbol(2);
        emit setStatusProgress(33); // time wasting sinusidal statusbar progress animation
        //msleep(50);
        emit setStatusProgress(66);
        //msleep(50);
        emit setStatusProgress(100);
        //msleep(50);
        emit setStatusProgress(75);
        //msleep(50);
        emit setStatusProgress(42);
        //msleep(50);
        emit setStatusProgress(0);
        emit midiFinished(); // We are finished so we send a signal to free the device.
    }
    else   // if not a midi message, then it must be a sysx message
    {
    RECEIVE:
        dataReceive = false;
        this->sysxBuffer.clear();
        this->sysxInMsg.clear();
        /* Check if we are going to receive something on sending */
        bool receive;
        (this->sysxOutMsg.mid(sysxAddressOffset*2-2, 2) != "12")? receive = true: receive = false;
        if(receive == true || msgType == "write")
        {
            emit setStatusSymbol(3);
            /* Get the size of data bytes returned to calculate the progress percentage */
            bool ok;
            QString sizeChunk = sysxOutMsg.mid(sysxDataOffset * 2, 4 * 2);
            int dataLenght = sizeChunk.toInt(&ok, 16);
            bytesTotal = (sysxDataOffset + 2) + dataLenght;
            if(dataLenght == 0) // Id request>
            {
                bytesTotal += 2;
            }
            else if(sizeChunk == patchRequestDataSize) // Patch Request data size
            {
                bytesTotal = patchReplySize;     // progressbar scaled to patch size
            }
            else if (sizeChunk == "01010000")
            {
                bytesTotal = systemSize;
            };
            dataReceive = true;
            receiveMsg();
            Preferences *preferences = Preferences::Instance(); // Load the preferences.
            if((sysxBuffer.size()/2 != count) && (repeat<3) && preferences->getPreferences("Midi", "DBug", "bool")!="true" && msgType != "write")
            {
                emit setStatusMessage(tr("retrying data request"));
                repeat = repeat+1;
                //msleep(100);
                goto RECEIVE;
            };
        }
        else
        {
            emit setStatusSymbol(2);
            emit setStatusMessage(tr("Sending"));
            sendSysx(this->sysxOutMsg);
            emit setStatusProgress(33);  // do the statusbar progress thing
            //msleep(5);		// and wait predetermined time before being able to send more again.
            emit setStatusProgress(66);
            //msleep(5);
            emit setStatusProgress(100);
            //msleep(5);
            emit setStatusProgress(75);
            //msleep(5);
        };
        emit replyMsg(sysxInMsg);
        emit setStatusSymbol(1);
        emit setStatusProgress(0);
        emit midiFinished(); // We are finished so we send a signal to free the device.
        emit timerSignal(true);
    };
}

/*********************** sendSysxMsg() ***********************************
 * Starts a new thread that handles the send and receive of sysex messages.
 *************************************************************************/
void midiIO::sendSysxMsg(QString sysxOutMsg)
{
    setPorts();
    if(sysxOutMsg.size()/2 == 1333 || sysxOutMsg.size()/2 == 1347) {
        sysxOutMsg = sysxOutMsg.remove(139*2, 13*2);
        sysxOutMsg = sysxOutMsg.remove(267*2, 13*2);
        sysxOutMsg = sysxOutMsg.remove(486*2, 13*2);
        sysxOutMsg = sysxOutMsg.remove(614*2, 13*2);
        sysxOutMsg = sysxOutMsg.remove(954*2, 13*2);
    };
    QString reBuild;
    QString sysxEOF;
    QString hex;
    int msgLength = sysxOutMsg.length()/2;
    for(int i=0;i<msgLength*2;++i)
    {
        hex.append(sysxOutMsg.mid(i*2, 2));
        sysxEOF = sysxOutMsg.mid((i*2)+4, 2);
        if (sysxEOF == "F7")
        {
            int dataSize = 0; bool ok;
            for(int h=checksumOffset;h<hex.size()-1;++h)
            { dataSize += hex.mid(h*2, 2).toInt(&ok, 16); };
            QString base = "80";                       // checksum calculate.
            unsigned int sum = dataSize % base.toInt(&ok, 16);
            if(sum!=0) { sum = base.toInt(&ok, 16) - sum; };
            QString checksum = QString::number(sum, 16).toUpper();
            if(checksum.length()<2) {checksum.prepend("0");};
            hex.append(checksum);
            hex.append("F7");
            reBuild.append(hex);
            hex.clear();
            sysxEOF.clear();
            i=i+2;
        };
    };
    msgType.clear();
    bool ok;
    if (sysxOutMsg.contains(idRequestString))
    { msgType = "identity";  emit setStatusMessage(tr("identity request")); };  // identity request not require checksum
    this->sysxOutMsg = sysxOutMsg.toUpper();

    if((sysxOutMsg.size() == (sysxDataOffset*2 + 12)) && (sysxOutMsg.mid(sysxOutMsg.size()-12, 8).toInt(&ok, 16)>100) && (sysxOutMsg.mid((sysxAddressOffset*2-2), 2) == "11") )
    { msgType = "patch"; emit setStatusMessage(tr("patch request")); };

    if((sysxOutMsg.size() == 34) && (sysxOutMsg.contains("00000010")) && (sysxOutMsg.mid((sysxAddressOffset*2-2), 2) == "11"))
    { msgType = "name";  emit setStatusMessage(tr("name request")); };

    if (sysxOutMsg.contains(systemRequest))
    { msgType = "system"; emit setStatusMessage(tr("system request")); };

    if((sysxOutMsg.size() == 34) && (sysxOutMsg.contains("00000300")) && (sysxOutMsg.mid((sysxAddressOffset*2-2), 2) == "11"))
    { msgType = "mpt";  emit setStatusMessage(tr("MPT request")); };

    if (sysxOutMsg.contains("F04110000053120F000001016FF7") )
    { msgType = "write"; emit setStatusMessage(tr("patch write")); };

    this->midi = false;
    Preferences *preferences = Preferences::Instance();// Load the preferences.
    QString midiOut = preferences->getPreferences("Midi", "MidiOut", "device");
    //if(preferences->getPreferences("Midi", "DBug", "bool")=="true")
    //{
       // emit setStatusdBugMessage(sysxOutMsg);
       // qDebug() << "midiIO::sendSysxMsg: " << sysxOutMsg << "  MsgType=" << msgType;
    //};
    if(!midiOut.isEmpty() && this->midiInPort>-1)
    {
        emit timerSignal(false);
        start();
    }
    else
    {
        emit setStatusSymbol(0);
        emit setStatusMessage(tr("no midi device set"));
        emit replyMsg("");
    };
}

/*********************** sendMidi() **********************************
 * Starts a new thread that handles the sending of the midi messages.
 **********************************************************************/
void midiIO::sendMidi(QString midiMsg)
{
    setPorts();
    this->midiMsg = midiMsg;
    this->midi = true;
    Preferences *preferences = Preferences::Instance();// Load the preferences.
    QString midiOut = preferences->getPreferences("Midi", "MidiOut", "device");
    if(midiOut!="")
    {
        start();
        // qDebug() << "midiIO::sendMidi()=" << midiMsg;
    }
    else
    {
        emit setStatusSymbol(0);
        emit setStatusMessage(tr("no midi device set"));
    };
}

void midiIO::setPorts()
{
    bool ok;
    Preferences *preferences = Preferences::Instance();// Load the preferences.
    QString midiIn = preferences->getPreferences("Midi", "MidiIn", "device");
    QString midiOut = preferences->getPreferences("Midi", "MidiOut", "device");
    midiInPort = 0;
    midiOutPort = 0;
    if(midiIn.toInt(&ok, 10)>0){midiInPort=midiIn.toInt(&ok, 10);};
    if(midiOut.toInt(&ok, 10)>0){midiOutPort=midiOut.toInt(&ok, 10);};
    if(preferences->getPreferences("Midi", "Device", "bool")=="true")
    {
        QList<QString> midiOutDevices = getMidiOutDevices();
        if ( midiOutDevices.contains("GR-55") )
        {
            midiOutPort = midiOutDevices.indexOf("GR-55");
        };
        QList<QString> midiInDevices = getMidiInDevices();
        if ( midiInDevices.contains("GR-55") )
        {
            midiInPort = midiInDevices.indexOf("GR-55");
        };
    };
}

