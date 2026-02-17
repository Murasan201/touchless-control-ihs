# IHS 動作テスト環境 ハードウェア構成ガイド

## 1. 前提

- IHS 本体には **Arduino Nano R4** が接続済み（インターフェースボードとして付属）
- IHS ↔ Arduino Nano R4 間の SPI/GPIO 配線は済んでいる
- Arduino Nano R4 の USB Type-C ポートからセンサーデータを取得できる

---

## 2. システム構成図

### 構成A: USB 接続方式（推奨・最小構成）

```
┌──────────────────────────────────┐   USB Type-C   ┌──────────────────┐
│  IHS + Arduino Nano R4（一体）    │◄──────────────►│                  │
│                                  │  USBシリアル    │  Raspberry Pi 5  │
│  センサー読取り + USB出力         │  115200bps     │                  │
│                                  │  /dev/ttyACM0  │  データ処理/表示  │
└──────────────────────────────────┘               └──────────────────┘
     │                                                      │
     └── 電源: RPi5 の USBポートから給電 ──────────────────┘
```

- **IHS → Raspberry Pi**: USB Type-C ケーブル1本で接続するだけ
- **シリアル通信**: 115200bps、CSV形式（例: `1234, 567, 89, 0, 45, 2300, 100, 3800,`）
- **電源**: Raspberry Pi の USB ポートから Arduino + IHS に給電（別途電源不要）
- **Raspberry Pi 側**: Python の `pyserial` で `/dev/ttyACM0` を読み取り

### 構成B: Raspberry Pi 5 GPIO 直結方式

```
┌─────────────┐   SPI/GPIO(14本)   ┌──────────────────┐
│             │◄─────────────────────►│                  │
│  IHS本体    │  ジャンパーワイヤー   │  Raspberry Pi 5  │
│  (JP1端子)  │                      │                  │
│             │                      │  Python で制御   │
└─────────────┘                      └──────────────────┘
     │                                       │
     └── 5V電源: Raspberry Piから供給 ───────┘
```

- Arduino を介さず、Raspberry Pi の GPIO から直接 IHS を SPI 制御
- JP1 コネクタからメス-メス ジャンパーワイヤー14本で接続
- Python（spidev / lgpio）で直接通信

---

## 3. 必要なもの一覧

### 構成A: USB接続方式（最小構成）

| # | 品名 | 数量 | 備考 |
|---|------|------|------|
| 1 | IHS 本体（Arduino Nano R4 付属） | 1台 | 手持ち |
| 2 | USB Type-C ケーブル（データ通信対応） | 1本 | IHS(Arduino) ↔ RPi5 接続用。**充電専用ケーブルは不可** |
| 3 | Raspberry Pi 5（4GB以上推奨） | 1台 | データ受信・処理側 |
| 4 | Raspberry Pi 5 用電源アダプタ | 1個 | 5V/5A USB-C（公式推奨） |
| 5 | microSD カード（32GB以上） | 1枚 | Raspberry Pi OS 書き込み済み |
| 6 | Micro HDMI → HDMI ケーブル | 1本 | ディスプレイ接続用 |
| 7 | ディスプレイ（HDMI入力付き） | 1台 | SSH接続なら不要 |
| 8 | USB キーボード + マウス | 各1台 | SSH接続なら不要 |

### 構成B: GPIO直結方式（構成Aに追加）

| # | 品名 | 数量 | 備考 |
|---|------|------|------|
| 9 | メス-メス ジャンパーワイヤー | 14本以上 | IHS JP1 ↔ RPi5 GPIO 接続用 |

※ Raspberry Pi 一式は構成A と共用

### あると便利なもの

| # | 品名 | 数量 | 備考 |
|---|------|------|------|
| 10 | テスター（マルチメーター） | 1台 | 配線確認・電圧チェック用 |
| 11 | 静電気防止リストバンド | 1個 | ESD対策（マニュアルに注意記載あり） |

---

## 4. 配線表（構成B: GPIO 直結時のみ必要）

| JP1ピン | 信号名     | RPi5 GPIO    | RPi5 物理ピン番号 | 備考                    |
|---------|-----------|-------------|-----------------|------------------------|
| 1       | +5V       | 5V Power    | Pin 2 or 4     | 電源供給                |
| 2       | GND       | GND         | Pin 6          | グランド                |
| 3       | A         | GPIO 18     | Pin 12         | チャネル選択 bit0        |
| 4       | B         | GPIO 23     | Pin 16         | チャネル選択 bit1        |
| 5       | C         | GPIO 24     | Pin 18         | チャネル選択 bit2        |
| 6       | SS        | GPIO 8      | Pin 24         | SPI0 CE0（固定ピン）     |
| 7       | MOSI      | GPIO 10     | Pin 19         | SPI0 MOSI（固定ピン）    |
| 8       | MISO      | GPIO 9      | Pin 21         | SPI0 MISO（固定ピン）    |
| 9       | SCLK      | GPIO 11     | Pin 23         | SPI0 SCLK（固定ピン）    |
| 10      | SEL_SEN   | GPIO 5      | Pin 29         | センサーモード選択        |
| 11      | OE_ILED   | GPIO 6      | Pin 31         | 赤外LED制御             |
| 12      | FIX_CLED  | GPIO 13     | Pin 33         | カラーLEDラッチ          |
| 13      | OE_CLED   | GPIO 19     | Pin 35         | カラーLED出力制御        |
| 14      | PWM_CLED  | GPIO 26     | Pin 37         | PWM輝度制御             |

---

## 5. 通信仕様

### 構成A: USB シリアル通信

| 項目 | 値 |
|------|-----|
| 接続方式 | USB Type-C（CDC-ACM クラス） |
| デバイスパス | `/dev/ttyACM0` |
| ボーレート | 115200 bps |
| データビット / パリティ / ストップビット | 8N1 |
| フロー制御 | なし |
| データ形式 | CSV（例: `1234, 567, 89, 0, 45, 2300, 100, 3800,`） |
| チャネル数 | 8（各チャネル 0〜4095） |

### 構成B: SPI 通信（GPIO 直結時）

| 項目 | 値 |
|------|-----|
| SPI クロック | 1.96 MHz |
| SPI モード | MODE 0 |
| ビットオーダー | MSB First |
| ADC | MCP3208（12bit） |
| データ範囲 | 0〜4095 |

### Raspberry Pi での受信例（構成A・Python）

```python
import serial

ser = serial.Serial('/dev/ttyACM0', 115200, timeout=1)
while True:
    line = ser.readline().decode('utf-8').strip()
    if line:
        values = [int(v.strip()) for v in line.split(',') if v.strip()]
        print(f"8ch data: {values}")
```

---

## 6. 注意事項

- **起動時のキャリブレーション**: 電源投入後、LEDが青色になるまでセンサー近くに手や物体を置かないこと
- **静電気対策**: 電源ON中はセンサーやマイコンの端子に直接触れないこと（ESD破損のリスク）
- **赤外線干渉**: IHS の赤外LED発光が近くのリモコンに影響する場合がある
- **配線変更時**: 必ず電源を切ってから配線を変更すること
- **USB ケーブル**: データ通信対応のケーブルを使うこと（充電専用は不可）
