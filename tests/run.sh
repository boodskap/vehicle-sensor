#!/bin/sh
# Checks that need no hardware. Needs g++.
# The radio messages and the payload formatter are tested in the receiver's repository.
set -e
cd "$(dirname "$0")/.."
# The Arduino IDE wants every sketch to have its own copy
cmp firmware/vehicle_sensor/mmc5983.h firmware/field_meter/mmc5983.h
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
# The sketch itself, with stand-ins for the board, the chip and sensor_node.h
cp firmware/vehicle_sensor/*.ino firmware/vehicle_sensor/*.h "$out"
cp tests/fake_node/*.h tests/test_sketch.cpp "$out"
g++ -std=c++11 -O2 -Wall -Wextra -I"$out" "$out/test_sketch.cpp" -o "$out/sketch"
"$out/sketch"
