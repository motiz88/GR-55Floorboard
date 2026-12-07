#############################################################################
##
## Copyright (C) 2007~2026 Colin Willcocks.
## Copyright (C) 2005~2007 Uco Mesdag. 
## All rights reserved.
##
## This file is part of "GR-55 FloorBoard".
##
## This program is free software; you can redistribute it and/or modify
## it under the terms of the GNU General Public License as published by
## the Free Software Foundation; either version 2 of the License, or
## (at your option) any later version.
##
## This program is distributed in the hope that it will be useful,
## but WITHOUT ANY WARRANTY; without even the implied warranty of
## MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
## GNU General Public License for more details.
##
## You should have received a copy of the GNU General Public License along
## with this program; if not, write to the Free Software Foundation, Inc.,
## 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
##
#############################################################################

TEMPLATE = app
CONFIG += embed_manifest_exe
CONFIG += release
TARGET = "GR-55FloorBoard"
DESTDIR = ./packager

	OBJECTS_DIR += release
	UI_DIR += ./generatedfiles
	MOC_DIR += ./generatedfiles/release
INCLUDEPATH += ./generatedfiles \
    ./generatedfiles/release \
    .
    
TRANSLATIONS = language_fr.ts \
               language_ge.ts \
               language_ch.ts \
               language_es.ts \
               language_jp.ts \
               language_pt.ts \
               language_pl.ts
               
CODECFORTR = UTF-8

DEPENDPATH += .
QT += xml
QT += widgets
QT += printsupport
QT += bluetooth
equals(QT_VERSION, 5){
QT += bluetooth
}

#Platform dependent file(s)

# RtMidi backend for each platform. RtMidi.cpp/.h are upstream 6.1.0, unmodified.
win32: DEFINES += RTMIDI_API_WINMM
macx|ios: DEFINES += RTMIDI_API_CORE
linux:!android: DEFINES += RTMIDI_API_ALSA
android: DEFINES += RTMIDI_API_AMIDI
wasm: DEFINES += RTMIDI_API_WEBMIDI
win32-g++:contains(QMAKE_HOST.arch, x86):{
       message("x86 build")

       ## Windows x86 (32bit) specific build here
       exists("C:\Qt\grfloorboard_ble\windows\WinMM.Lib")
               {	# <-- Change the path to WinMM.Lib here!
                   LIBS += C:\Qt\grfloorboard_ble\windows\WinMM.Lib	# <-- Change the path here also!
               }
       message(Including Windows 32 specific headers and sources...)
}
win32:contains(QMAKE_HOST.arch, x86_64):{
       message("x86_64 build")

       ## Windows x86_64 (64bit) specific build here
       exists("C:\Qt\grfloorboard\win64\WinMM.Lib")
               {	# <-- Change the path to WinMM.Lib here!
                   LIBS += C:\Qt\grfloorboard\win64\WinMM.Lib	# <-- Change the path here also!
               }
       message(Including Windows 64 specific headers and sources...)
}
linux-g++{
        LIBS += -lasound
	message("ALSA LIBRARIES SHOULD BE INSTALLED or ERROR will Occur") 
	message("Please install the ALSA Audio System packages if not present") 	
	message(Including Linux 32 specific headers and sources...)
}
linux-g++-64{
        LIBS += -lasound
	message("ALSA LIBRARIES SHOULD BE INSTALLED or ERROR will Occur") 
	message("Please install the ALSA Audio System packages if not present") 	
	message(Including Linux 64 specific headers and sources...)
}
macx{
        CONFIG+=sdk_no_version_check
        LIBS += -framework CoreMidi -framework CoreAudio -framework CoreFoundation -framework CoreBluetooth
        INCLUDEPATH += /Users/user/Qt/5.15.2/clang_64/bin
	message("X-Code LIBRARIES SHOULD BE INSTALLED or ERROR will Occur") 
	message("Please install the X-Code Audio System packages if not present") 
	ICON = GR-55FloorBoard.icns
	message(Including Mac OS X specific headers and sources...)
        QMAKE_INFO_PLIST = MyInfo.plist
}
ios{
        LIBS += -framework CoreMidi -framework CoreAudio -framework CoreFoundation
        message("X-Code LIBRARIES SHOULD BE INSTALLED or ERROR will Occur")
        message("Please install the X-Code Audio System packages if not present")
        ICON = GR-55FloorBoard.icns
        message(Including Apple IOS specific headers and sources...)
}
android|wasm: RESOURCES += fonts/fonts.qrc

android{
        message(Including Android specific headers and sources...)
        lessThan(QT_MAJOR_VERSION, 6): QT += androidextras
        greaterThan(QT_MAJOR_VERSION, 5) {
            QT += core-private
            HEADERS += androidMidi.h
            SOURCES += androidMidi.cpp
        }
        LIBS += -lamidi -landroid -llog    # NDK MIDI (AMidi) for RtMidi
        # AMidi needs Android 10 (API 29). Qt's default build platform is API 28,
        # so retarget the compiler too (as ANDROID_NDK_PLATFORM=android-29 would).
        lessThan(ANDROID_MIN_SDK_VERSION, 29) {
            for(var, $$list(QMAKE_CFLAGS QMAKE_CXXFLAGS QMAKE_LINK)) {
                $$var = $$replace($$var, android$$ANDROID_MIN_SDK_VERSION, android29)
                $$var = $$replace($$var, androideabi$$ANDROID_MIN_SDK_VERSION, androideabi29)
            }
            ANDROID_MIN_SDK_VERSION = 29
        }
        ANDROID_TARGET_SDK_VERSION = 35
        ANDROID_VERSION_NAME = 20260508
        ANDROID_VERSION_CODE = 20260508
        ANDROID_PACKAGE_SOURCE_DIR = $$PWD/android
        DISTFILES += \
            android/AndroidManifest.xml \
            $$files(android/src/*.java, true)
}

wasm{
        message(Including WebAssembly specific headers and sources...)
        # Modal dialogs (exec()) need Asyncify; midiIO and bluetoothIO are
        # QThreads, so this needs Qt's multithreaded WebAssembly build.
        QMAKE_LFLAGS += -sASYNCIFY -sASYNCIFY_STACK_SIZE=65536
        QMAKE_LFLAGS += -lidbfs.js
        QT_WASM_PTHREAD_POOL_SIZE = 8
        QT_WASM_INITIAL_MEMORY = 256MB
        # IDBFS and the run dependencies: the page's persistent working directory.
        # ccall and HEAPU8: RtMidi's Web MIDI backend calls through Module.
        QT_WASM_EXTRA_EXPORTED_METHODS = IDBFS,addRunDependency,removeRunDependency,ccall,HEAPU8
        CONFIG += resources_big    # the images are 50 MB; rcc writes an object file directly
        # Our own page replaces Qt's generic one; see wasm/GR-55FloorBoard.html.
        QMAKE_POST_LINK += $$QMAKE_COPY $$shell_path($$PWD/wasm/GR-55FloorBoard.html) $$shell_path($$OUT_PWD/$$DESTDIR/) && \
                           $$QMAKE_COPY $$shell_path($$PWD/wasm/coi-serviceworker.js) $$shell_path($$OUT_PWD/$$DESTDIR/)
        DISTFILES += wasm/GR-55FloorBoard.html wasm/coi-serviceworker.js
}



#Include file(s)
include(GR-55FloorBoard.pri)

#Windows resource file
win32:RC_FILE = GR-55FloorBoard.rc





