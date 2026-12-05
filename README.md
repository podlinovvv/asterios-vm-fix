# Asterios — фикс ошибки "cannot run under a Virtual Machine"

Фикс для ошибки `Sorry, this application cannot run under a Virtual Machine.` на Windows 10/11 при включённой изоляции ядра (VBS), Hyper-V, WSL2 или Docker.

Настройки Windows и BIOS отключать не нужно.

## Установка

1. Скачать **[wtsapi32.dll](https://github.com/podlinovvv/asterios-vm-fix/releases/latest/download/wtsapi32.dll)**.
2. Положить в папку **`asterios`** рядом с `AsteriosGame.exe` (не в корень с `Asterios.exe`).
3. Запускать игру как обычно.

Чтобы откатить — просто удалите `wtsapi32.dll`.

Для настоящей VMware/VirtualBox не подойдёт. Использование на свой страх и риск.
