# FloodMon – Smart Flood & Pollution Alert System

Team Innovexa | Chennai Institute of Technology | 2026–2027

This repository contains starter firmware, a concept circuit diagram, concept artwork, a report, and a presentation for FloodMon.

## Contents
- `src/floodmon.ino` — ESP32 starter sketch
- `src/README_PINOUT.txt` — pin map and wiring cautions
- `docs/FloodMon_Circuit_Concept.png` — conceptual wiring illustration
- `docs/FloodMon_Project_Report.pdf` — project report
- `images/FloodMon_Concept_Illustration.png` — illustrative concept graphic
- `presentation/FloodMon_Presentation.pptx` — presentation deck

## Libraries
- DFRobotDFPlayerMini (Arduino library)
- ESP32 Arduino board package

## Important
This is a starter concept, not validated field hardware. Thresholds are examples and must be calibrated. HC-SR04 Echo should be level-shifted/divided to 3.3V before connecting to an ESP32. Use suitable drivers for buzzer/load current and verify all wiring. The analog water-quality sensor reading is not a definitive pollution measurement without calibration and interpretation.

FloodMon is not a substitute for official disaster warnings or evacuation instructions.
