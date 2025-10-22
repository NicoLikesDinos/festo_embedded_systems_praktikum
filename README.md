# ESEP-2024WiSe-Team-1-1

Embedded Systems Engineering Project (winter semester 2024). Team-based development of control software for a two-conveyor sorting system, targeting BeagleBone Black hardware with QNX realtime OS.

[Project introduction on YouTube](https://youtu.be/B0PWUrhSCQ8)


## Project Overview

We implement a workpiece sorting system built from two conveyor modules ("Festo Transfersysteme"). Each conveyor has its own controller (Master-Master) and both communicate over Ethernet (Qnet). The goal is to classify parts and to ensure that the final outfeed from conveyor 2 presents a strict sequence of parts for a downstream machine 

- Workpiece classes include: flat parts; tall parts with/without bore; with/without metal insert; and binary-coded parts. Colors, weight and friction vary; coded parts are 3D-printed in various materials.

- Target sequence at the end of conveyor 2: bore+metal -> bore no-metal -> bore+metal. Any deviations have to be diverted earlier.

- If required, divert on conveyor 1; otherwise on conveyor 2; unknown/defective parts must be rejected. Max one part may be on conveyor 2 at any time. 

## Github Mirror

The source of truth is hosted on the HAW-GitLab (per course setup). A mirror is hosted on GitHub to share/backup.

## Authors

Felix Kemner, Leander Hofherr, Nico Peter, Paul Lange, Philipp Schneider