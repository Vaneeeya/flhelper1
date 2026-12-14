# flhelper — AI Mixing Engine (V1 foundation)

Первая техническая версия VST3-плагина: Input Gain, Output Gain, Bypass, mono/stereo, автоматизация параметров и сохранение состояния проекта.

## Требования для сборки на Windows 11 x64
- Visual Studio 2022 с workload **Desktop development with C++**
- CMake 3.22+
- JUCE 8 с доступным `JUCEConfig.cmake`
- FL Studio 24 для последующей проверки

## Сборка
1. Установите Visual Studio 2022, CMake и JUCE 8.
2. Распакуйте проект в отдельную папку.
3. Откройте PowerShell в папке проекта.
4. Запустите:

```powershell
Set-ExecutionPolicy -Scope Process Bypass
.\build_windows.ps1 -JucePath "C:\JUCE"
```

`-JucePath` должен указывать на папку JUCE, внутри которой находится `JUCEConfig.cmake` (скрипт ищет файл рекурсивно).

После успешной сборки скрипт покажет путь к `flhelper.vst3`. Скопируйте всю папку `.vst3` в:

`C:\Program Files\Common Files\VST3`

Затем перезапустите FL Studio 24 и выполните поиск/сканирование VST3.

## Что входит в V1
- Input Gain: -24…+24 dB
- Output Gain: -24…+24 dB
- Bypass
- Сохранение и восстановление параметров через состояние плагина
- Параметры доступны для автоматизации в DAW
- Поддержка mono/stereo bus layouts
- При обоих gain = 0 dB звук не изменяется (если Bypass выключен)

## Важно
Это исходный проект, а не готовый скомпилированный `.vst3`. Сборка Windows должна выполняться на Windows-машине с установленными Visual Studio, CMake и JUCE. Этот архив не содержит JUCE SDK и не заявляет о прохождении компиляции или тестирования в FL Studio.
