# Black Screen Toggle  
**Мгновенное отключение экрана по клику** / **Instant black screen on click**

---

### 🇷🇺 Русский  
Простое borderless-приложение, которое:  
- Разворачивается на весь экран, где находится курсор  
- Заливает его чёрным (полезно для OLED — предотвращает прогар)  
- Закрывается по клику мыши  

Используется для:  
- Отдыха OLED-мониторов  
- Игры в тёмных играх без мешающего второго экрана  
- Быстрого «выключения» без блокировки системы  

Сборка: `g++ -mwindows -lgdi32 src/black.cpp -o black.exe`

---

### 🇬🇧 English  
A minimal borderless app that:  
- Opens full-screen on the monitor with the cursor  
- Fills it with pure black (helps prevent OLED burn-in)  
- Closes on mouse click  

Use cases:  
- OLED screen rest  
- Gaming in dark titles without distracting secondary displays  
- Quick “screen off” without locking the system  

Build: `g++ -mwindows -lgdi32 src/black.cpp -o black.exe`