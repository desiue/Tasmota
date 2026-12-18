/*
  user_config_eigen.h - eigene Bauvarianten (Zweig "eigen" in desiue/Tasmota)

  Wird nur eingebunden, wenn -DUSE_CONFIG_EIGEN gesetzt ist (siehe
  platformio_tasmota_eigen.ini). Ohne diesen Schalter baut der Zweig genau
  wie das offizielle Tasmota.

  Schalter (in build_flags der Umgebung):
    -DEIGEN_SML      Scripter + Smart Meter Interface (SML) fuer IR-Lesekoepfe
                     (z. B. Hichi). Rules sind damit aus (Tasmota erlaubt nur
                     Rules ODER Scripter).
    -DEIGEN_1M       ESP8266 mit 1 MB Flash: kein Dateisystem, Skript im
                     Flash-Sektor (8 KB), unnoetige Treiber aus, damit OTA passt.

  Vorlage fuer die SML-Auswahl: ottelo9/tasmota-sml-images (nur Schalter, die
  es auch im offiziellen Tasmota gibt).

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.
*/

#ifndef _USER_CONFIG_EIGEN_H_
#define _USER_CONFIG_EIGEN_H_

#ifdef EIGEN_SML

  // --- Scripter statt Rules ---------------------------------------------------
  #undef  USE_RULES
  #ifndef USE_SCRIPT
    #define USE_SCRIPT
  #endif

  // --- Smart Meter Interface ----------------------------------------------------
  #define USE_SML_M                      // SML/OBIS/Modbus-Zaehler ueber Script-Abschnitt >M
  #define USE_SML_CRC                    // CRC-Pruefung fuer binaeres SML (im Skript einschalten)
  #define USE_SML_SCRIPT_CMD             // sml()-Funktionen im Skript (Baudrate, Senden, Werte)
  #define NO_USE_SML_DECRYPT             // keine verschluesselten Zaehler -> kein TLS noetig (spart Platz)

  // --- Skript-Funktionen für Anzeige ------------------------------------------
  #define USE_SCRIPT_WEB_DISPLAY         // Abschnitt >W: eigene Zeilen auf der Hauptseite
  #define USE_SCRIPT_JSON_EXPORT         // Abschnitt >J: eigene Werte in Tele/SENSOR
  #define USE_SCRIPT_GLOBVARS            // globale Variablen zwischen Geraeten (UDP)

  #ifdef ESP32
    #define USE_GOOGLE_CHARTS            // Verlaufsdiagramme auf der Webseite
    #define LARGE_ARRAYS                 // Arrays > 127 Eintraege (Tages-/Wochenverlauf)
    #define SCRIPT_LARGE_VNBUFF          // mehr Platz fuer Variablennamen
    #define USE_SCRIPT_FATFS_EXT         // Dateibefehle im Skript (fo, fw, fr, ...)
  #else
    #ifdef EIGEN_1M
      // 1 MB: kein Dateisystem, Skript im eigenen Flash-Sektor
      #define USE_EEPROM
      #undef  EEP_SCRIPT_SIZE
      #define EEP_SCRIPT_SIZE 8192
    #else
      // ESP8266 mit 4 MB: Dateisystem ist automatisch an (tasmota_configurations.h)
      #define USE_GOOGLE_CHARTS
      #define USE_SCRIPT_FATFS_EXT
    #endif
  #endif

#endif  // EIGEN_SML

#ifdef EIGEN_1M
  // Platz schaffen auf 1-MB-Geraeten (Lampen, Dimmer und Spezialgeraete braucht ein Zaehler nicht)
  #undef USE_DOMOTICZ
  #undef USE_EMULATION_HUE
  #undef USE_EMULATION_WEMO
  #undef ROTARY_V1
  #undef USE_SONOFF_RF
  #undef USE_SONOFF_SC
  #undef USE_TUYA_MCU
  #undef USE_ARMTRONIX_DIMMERS
  #undef USE_PS_16_DZ
  #undef USE_SONOFF_IFAN
  #undef USE_BUZZER
  #undef USE_ARILUX_RF
  #undef USE_SHUTTER
  #undef USE_EXS_DIMMER
  #undef USE_DEVICE_GROUPS
  #undef USE_PWM_DIMMER
  #undef USE_SONOFF_D1
  #undef USE_SHELLY_DIMMER
  #undef USE_LIGHT
  #undef USE_WS2812
  #undef USE_MY92X1
  #undef USE_SM16716
  #undef USE_SM2135
  #undef USE_SM2335
  #undef USE_BP1658CJ
  #undef USE_BP5758D
  #undef USE_SONOFF_L1
  #undef USE_ELECTRIQ_MOODL
  #undef USE_LIGHT_PALETTE
  #undef USE_LIGHT_VIRTUAL_CT
  #undef USE_DGR_LIGHT_SEQUENCE
  #undef USE_ENERGY_DUMMY
  #undef USE_IR_REMOTE
  #undef USE_PZEM004T
  #undef USE_PZEM_AC
  #undef USE_PZEM_DC
  #undef USE_MCP39F501
#endif  // EIGEN_1M

#endif  // _USER_CONFIG_EIGEN_H_
