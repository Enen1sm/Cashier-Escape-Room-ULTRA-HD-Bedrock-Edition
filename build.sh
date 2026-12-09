#!/usr/bin/env bash
set -euo pipefail

cmd="${1:-test}"
shift || true

mkdir -p build

if [[ "$cmd" == "run" ]]; then
  files="$(find src/main -name '*.cpp' | sort)"
  g++ -std=c++17 ${OPT:--O2} -I src/main $files -o build/app
  exec ./build/app
fi

files="$(find src/main -name '*.cpp' ! -name 'App.cpp' | sort)"
files="$files $(find src/test -name '*.cpp' | sort)"
for dir in "$@"; do
  files="$files $(find "$dir" -name '*.cpp' | sort)"
done

g++ -std=c++17 ${OPT:--O2} -I src/main -I src/test $files -o build/tests
exec ./build/tests
