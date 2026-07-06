# STM32 Brick Breaker Game (OLED & UART)

A classic Brick Breaker game implemented on an STM32 microcontroller. The game features multiple difficulty levels, a score tracking system, and is controlled via a UART-based serial interface.

## Game Overview
![Brick Breaker Gameplay](level1.png)
![Level 2](level2.png)
![Level 3](level3.png)


## Features
- **Levels:** Progressive difficulty levels with varying brick patterns.
- **Dynamic Controls:** Use UART input ('A', 'D', 'W') to control the paddle and launch the ball.
- **Scoring & Lives:** Real-time score tracking and 3-life system.
- **State Machine:** Robust implementation including Menu, Playing, Paused, Level Complete, and Game Over states.
- **Visuals:** Custom bitmap rendering for hearts and game elements on an SSD1306 OLED display.

## Technical Details


- **Microcontroller:** STM32
- **Display:** SSD1306 OLED (I2C)
- **Input:** UART Serial Interface
- **Language:** C (HAL Library)

## How to Play
1. **Connect:** Open a serial terminal (e.g., Tera Term) at 115200 baud.
2. **Start:** Press 'W' to start the game from the menu.
3. **Control:**
   - **A / D:** Move paddle Left / Right.
   - **Space / W:** Launch the ball.
   - **P:** Pause / Resume.

## License
Copyright (c) 2026 STMicroelectronics. Provided as-is.

--------------------------------------------------------------------------------------------------------------------------------------------------------------------

# STM32 Brick Breaker Oyunu (OLED & UART)

STM32 mikrokontrolcüsü üzerinde geliştirilmiş klasik bir tuğla kırma oyunu. Çoklu zorluk seviyeleri, skor takip sistemi ve UART üzerinden seri haberleşme kontrollü bir oyun deneyimi sunar.

## Özellikler
- **Seviyeler:** Farklı tuğla dizilimlerine sahip artan zorluk dereceleri.
- **Dinamik Kontroller:** Raketi hareket ettirmek ve topu fırlatmak için UART komutları ('A', 'D', 'W').
- **Skor & Can:** Gerçek zamanlı skor takibi ve 3 can sistemi.
- **Durum Makinesi:** Menü, Oyun, Duraklatıldı, Seviye Tamamlandı ve Oyun Bitti gibi aşamaları içeren kararlı yapı.
- **Görseller:** SSD1306 OLED ekran üzerinde kalp ve tuğla grafikleri.

## Teknik Detaylar


- **Mikrokontrolcü:** STM32
- **Ekran:** SSD1306 OLED (I2C)
- **Giriş:** UART Seri Arayüz
- **Programlama Dili:** C (HAL Kütüphanesi)

## Nasıl Oynanır?
1. **Bağlan:** Bir seri terminal programı (örneğin Tera Term) ile 115200 baud hızında bağlan.
2. **Başlat:** Menüden oyunu başlatmak için 'W' tuşuna bas.
3. **Kontroller:**
   - **A / D:** Raketi Sola / Sağa hareket ettir.
   - **Boşluk / W:** Topu fırlat.
   - **P:** Oyunu Duraklat / Devam ettir.

## Lisans
Telif Hakkı (c) 2026 STMicroelectronics. "Olduğu gibi" sağlanmıştır.
