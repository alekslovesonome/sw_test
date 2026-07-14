#!/usr/bin/env bash
# Собирает проект и запускает сценарий 4.
# Использование: ./run_scenario_4.sh
set -euo pipefail

# Каталог, где лежит сам скрипт (чтобы работал из любого места)
DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$DIR"

# Конфигурируем сборку только один раз
if [ ! -d build ]; then
    cmake -S . -B build
fi

# Пересобираем (быстро, если ничего не менялось)
cmake --build build

echo "===== scenario_4.txt ====="
./build/sw_battle_test scenario_4.txt
