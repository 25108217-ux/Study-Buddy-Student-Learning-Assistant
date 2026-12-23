#!/usr/bin/env bash
set -e
cd "$(dirname "$0")"
command -v g++ >/dev/null || { echo "Please install g++ first (for example: sudo apt install g++)."; exit 1; }
g++ -std=c++17 -O2 cpp/studybuddy.cpp -o cpp/studybuddy
python3 server.py
