#!/bin/sh
set -e
cd "$(dirname "$0")"
mkdir -p data
g++ -O3 -march=native -o census census.cpp
g++ -O3 -march=native -o verify2 verify2.cpp
if [ "$FULL" = 1 ]; then
  nice -n 10 ./census 10000000 > census-full.log
  grep -E "^N=|^a\(|^min" census-full.log
  echo "b9ea5ed736cf604c4e2c628a0060f178258e1cf5ede2ae7c355646757cb6b2d1  data/a401291.txt" | sha256sum -c -
else
  nice -n 10 ./census 1000000 > census-1e6.log
  grep -E "^N=|^a\(|^min" census-1e6.log
fi
nice -n 10 ./verify2 1000000
nice -n 10 python3 verify.py
