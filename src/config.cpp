/*This file contains mechanics allowing for configuring the needed output of the MIDI mixer.
    
File is integral part of MIDI-Controller's software, full source code, and license is avalible on github:
https://github.com/ANTowski-1/MIDI-Controller-Software/tree/main

Copyright 2026, Antoni Kołaczek
Licensed under GPL-3.0.*/

#include <Control_Surface.h>
#include <Preferences.h>
#include <display_and_conf.h>


// Define Preferences instance.
Preferences config;

// External MIDI Interaces and pipes.
extern USBMIDI_Interface USB_MIDI;
extern HardwareSerialMIDI_Interface SERIAL_MIDI;
extern HardwareSerialDebugMIDI_Interface DEBUG_MIDI;
extern BluetoothMIDI_Interface BLE_MIDI;

extern BidirectionalMIDI_PipeFactory<2> pipes;

// Array holding pointers to each of the MIDI interfaces and option holding variables.
uint8_t cfgSource1;
uint8_t cfgSource2;
uint8_t cfgSink1;
uint8_t cfgSink2;

TrueMIDI_SinkSource *transportInterfaces[] = {
    nullptr, // slot 0 (Control_Surface) added at runtime
    &USB_MIDI,
    &BLE_MIDI,
    &SERIAL_MIDI,
    &DEBUG_MIDI,
};

// Function for loading the config from NVS partition into the transportCfg stuct.
void loadCfg() {
    config.begin("midiTransport", true);
    cfgSource1 = config.getUInt("source1", 0); // 1st source, default to Control Surface
    cfgSource2 = config.getUInt("source2", 0); // 2nd source, default to Control Surface
    cfgSink1 = config.getUInt("sink1", 1); // 1st sink, default to USB
    cfgSink2 = config.getUInt("sink2", 3); // 2nd sink, default to SERIAL
    Serial0.printf("cfg: %u %u %u %u\n", cfgSource1, cfgSource2, cfgSink1, cfgSink2);
    config.end();
}

// Function saving the confing into NVS
void saveCfg() {
    config.begin("midiTransport", false);
    config.putUInt("source1", cfgSource1);
    config.putUInt("source2", cfgSource2);
    config.putUInt("sink1", cfgSink1);
    config.putUInt("sink2", cfgSink2);
    config.end();
}

// Function appling the config based on the transportCfg struct
void applyCfg() {
    if (debugMode == 1) {
        Serial0.print("cfg: ");
        Serial0.print(cfgSource1);
        Serial0.print(cfgSource2);
        Serial0.print(cfgSink1);
        Serial0.println(cfgSink2);
        for (int i = 0; i < 5; i++)
            Serial0.printf("iface[%d] = %p\n", i, (void*)transportInterfaces[i]);
    }

    *transportInterfaces[cfgSource1] | pipes | *transportInterfaces[cfgSink1];
    if (debugMode == 1) Serial0.println("Conn 1 OK");
    *transportInterfaces[cfgSource2] | pipes  | *transportInterfaces[cfgSink2];
    if (debugMode == 1) Serial0.println("Conn 2 OK");
}

// Function saving the config based on which tab of settings it's called from
void saveConfByTab(int tabNum, int chosenOption) {
    if (tabNum == 0) {
	cfgSource1 = chosenOption;
    } else if (tabNum == 1) {
	cfgSink1 = chosenOption;
    } else if (tabNum == 2) {
	cfgSource2 = chosenOption;
    } else if (tabNum == 3) {
	cfgSink2 = chosenOption;
    }
    saveCfg();
}

// Change nullptr in transportInterfaces array to Control_Surface ptr
void loadCSToTransIntStruct() {
    transportInterfaces[0] = &Control_Surface;
}
