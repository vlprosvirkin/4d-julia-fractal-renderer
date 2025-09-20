#!/bin/bash

# Простой скрипт для запуска morphosis
# Использование: ./run_morphosis.sh [параметры]

echo "🚀 Запуск программы morphosis..."
echo

# Проверяем, что программа скомпилирована
if [ ! -f "./morphosis" ]; then
    echo "❌ Программа не скомпилирована!"
    echo "Выполните: make"
    exit 1
fi

# Если параметры не переданы, используем -d
if [ $# -eq 0 ]; then
    echo "📋 Запуск с параметрами по умолчанию (-d)"
    echo "💡 Для остановки используйте Ctrl+C"
    echo
    ./morphosis -d
else
    echo "📋 Запуск с параметрами: $@"
    echo "💡 Для остановки используйте Ctrl+C"
    echo
    ./morphosis "$@"
fi
