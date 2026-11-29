# Digital Controlled Intelligent Battery Management System

Bachelor’s final-year design project in Electrical Engineering (2024)  
Pak-Austria Fachhochschule: Institute of Applied Sciences and Technology

**Team leader:** Muhammad Hashir  
**Team members:** Abdul Wasey and Hizbullah Ishfaq Khan  
**Supervisor:** Dr. Muhammad Aamir

## Project overview

We developed a battery management system for four lithium-ion cells connected
in series. An Arduino Mega monitors individual cell voltages, pack current,
and temperature. The firmware controls passive cell balancing, estimates
state of charge from pack voltage, and displays readings on an OLED.

## Explore the project
- [Read the full bachelor’s thesis on Zenodo](https://doi.org/10.5281/zenodo.24654752)
- [Final-year poster](Final-year%20project%20poster.pdf) — one-page project overview.
- [Final defense slides](4S_BMS_Final_Defense_Slides.pdf) — presentation from the project defense.
- [Hardware](Hardware/) — editable EasyEDA circuit schematic and PCB layout.
- [Firmware](Firmware/) — Arduino Mega controller and an ESP8266 ThingSpeak demo
  that uploads prerecorded battery readings.
