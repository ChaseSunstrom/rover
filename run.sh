#!/bin/bash

arg="${1,,}" # lowercase the argument

run_mega() {
  ./rover/atmega328p/run.sh
}

run_esp() {
  ./rover/esp32/run.sh
}

run_r4wifi() {
  ./controller/r4wifi/run.sh
}

case "$arg" in
mega)
  echo "Running setup for atmega328p..."
  run_mega
  ;;
esp*)
  echo "Running setup for esp32..."
  run_esp
  ;;
r4*)
  echo "Running setup for r4wifi..."
  run_r4wifi
  ;;
rover)
  echo "Running setup for atmega328p..."
  run_mega
  echo "Running setup for esp32..."
  run_esp
  ;;
all)
  echo "Running setup for atmega328p..."
  run_mega
  echo "Running setup for esp32..."
  run_esp
  echo "Running setup for r4wifi..."
  run_r4wifi
  ;;
*)
  echo "Usage: $0 {mega|esp|r4|rover|all}"
  exit 1
  ;;
esac

echo "All done."
