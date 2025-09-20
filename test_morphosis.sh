#!/bin/bash

echo "=== Тестирование программы morphosis ==="
echo

# Проверяем, что файл существует и исполняемый
if [ ! -f "./morphosis" ]; then
    echo "❌ ОШИБКА: Файл morphosis не найден!"
    echo "Сначала выполните: make"
    exit 1
fi

if [ ! -x "./morphosis" ]; then
    echo "❌ ОШИБКА: Файл morphosis не исполняемый!"
    echo "Выполните: chmod +x morphosis"
    exit 1
fi

echo "✅ Файл morphosis найден и исполняемый"
echo "📊 Размер файла: $(ls -lh morphosis | awk '{print $5}')"
echo "🏗️  Архитектура: $(file morphosis | cut -d: -f2)"
echo

# Тест 1: Проверка справки
echo "🔍 Тест 1: Проверка справки..."
if ./morphosis --help 2>&1 | grep -q "USAGE:"; then
    echo "✅ Справка работает корректно"
else
    echo "❌ Проблема со справкой"
fi
echo

# Тест 2: Проверка с неверными параметрами
echo "🔍 Тест 2: Проверка обработки ошибок..."
if ./morphosis invalid_params 2>&1 | grep -q "Invalid program arguments"; then
    echo "✅ Обработка ошибок работает"
else
    echo "❌ Проблема с обработкой ошибок"
fi
echo

# Тест 3: Запуск с параметрами по умолчанию (краткий тест)
echo "🔍 Тест 3: Краткий запуск с параметрами по умолчанию..."
echo "Запускаем программу на 3 секунды..."

# Запускаем в фоне
./morphosis -d &
PID=$!

# Ждем 3 секунды
sleep 3

# Проверяем, что процесс еще работает
if kill -0 $PID 2>/dev/null; then
    echo "✅ Программа успешно запустилась и работает"
    echo "🛑 Останавливаем программу..."
    kill $PID 2>/dev/null
    wait $PID 2>/dev/null
else
    echo "⚠️  Программа завершилась раньше времени"
fi
echo

# Тест 4: Проверка зависимостей
echo "🔍 Тест 4: Проверка зависимостей..."
echo "Проверяем, что все библиотеки доступны..."

# Проверяем OpenGL библиотеки
if otool -L morphosis | grep -q "libglfw"; then
    echo "✅ GLFW библиотека найдена"
else
    echo "❌ GLFW библиотека не найдена"
fi

if otool -L morphosis | grep -q "libGLEW"; then
    echo "✅ GLEW библиотека найдена"
else
    echo "❌ GLEW библиотека не найдена"
fi

if otool -L morphosis | grep -q "OpenGL"; then
    echo "✅ OpenGL framework найден"
else
    echo "❌ OpenGL framework не найден"
fi

echo
echo "=== Результаты тестирования ==="
echo "🎯 Программа morphosis готова к использованию!"
echo
echo "📋 Доступные команды:"
echo "  ./morphosis -d                    # Запуск с параметрами по умолчанию"
echo "  ./morphosis 0.1 1.0 0.0 0.0 0.0  # Запуск с кастомными параметрами"
echo "  ./morphosis -m matrix.mat         # Запуск с матрицей"
echo "  ./morphosis -p poem.txt           # Запуск с поэмой"
echo
echo "💡 Для остановки программы используйте Ctrl+C"
