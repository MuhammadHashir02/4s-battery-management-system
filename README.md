# Digital Controlled Intelligent Battery Management System
![Top view of the assembled 4S battery management system](Images/bms-prototype-top-view.jpg)

Bachelor’s final-year design project in Electrical Engineering (2024)  
Pak-Austria Fachhochschule: Institute of Applied Sciences and Technology

**Team leader:** Muhammad Hashir  
**Team members:** Abdul Wasey and Hizbullah Ishfaq Khan  
**Supervisor:** Dr. Muhammad Aamir

## Project overview

We developed a battery management system for a 4S9P lithium-ion battery pack. The pack contains 36 cells arranged in four series-connected groups, each with nine cells in parallel. It has a nominal voltage of 14.8 V, a full-charge voltage of 16.8 V, and a rated capacity of 52.2 Ah.

An Arduino Mega 2560 monitors the voltage of each series group, measures pack current and temperature, and switches the charger, load, and cooling fan. The firmware compares the four group voltages and activates passive balancing when a group exceeds the lowest group voltage by a configured threshold. It also estimates state of charge from pack voltage and displays battery measurements on an OLED screen.

## Explore the project
- [Read the full bachelor’s thesis on Zenodo](https://doi.org/10.5281/zenodo.24654752)
- [Final-year poster](Final-year%20project%20poster.pdf) — one-page project overview.
- [Final defense slides](4S_BMS_Final_Defense_Slides.pdf) — presentation from the project defense.
- [Hardware](Hardware/) — editable EasyEDA circuit schematic and PCB layout.
- [Firmware](Firmware/) — Arduino Mega controller and an ESP8266 ThingSpeak demo
  that uploads prerecorded battery readings.
