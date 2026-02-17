# 双方向ハンドセンサー（IHS）技術調査報告

## 1. 製品概要

- **製品名**: 双方向ハンドセンサー（Interactive Hand Sensor / IHS）
- **公式サイト**: <https://interactive-hand-sensor.com/root/>
- **マニュアル（Google Drive）**: <https://drive.google.com/drive/folders/1apqLGDlBQQrGnEpgINgA0En2ZdTqqJnb>
- **商品コード**: 3DUILAB-001（スイッチサイエンス SKU: 6495）
- 非接触の空間センサーで、手の位置・速度・方向を検出する「ソフトウェアセンサー」技術
- 距離センサーアレイにより3D空間をグラフィカルに表現
- **検出距離**: 約20cm
- **処理サイクル**: 8センサーを1.2msで処理
- **スイッチング・フォトリフレクタ（SPR）技術**を採用（特許取得済み）
- 赤外線LED発光: 10μs間、1.5A電流
- **ADコンバータ**: MCP3208（12bit、SPI接続）
- **電源電圧**: 5V（USB電源）
- **消費電流**: 180mA
- **消費電力**: 1W

---

## 2. Raspberry Piとの接続方法

2つのパターンが存在する。

### パターン1: Arduino経由 USB接続

```
IHS基板 --(SPI/GPIO)--> Arduino Nano Every/R4 --(USB)--> Raspberry Pi
```

- ファームウェア書き込み済みのArduinoをUSBで繋ぐとセンサー+カラーLEDは即動作する
- ただしシリアルデータ出力はデフォルトで無効（`#define Monitor` がコメントアウト状態）
- 有効化すればCSV形式で8ch分のAD値がUSBシリアル経由で出力される

**シリアル通信仕様:**

| 項目 | 値 |
|------|-----|
| ボーレート | 115200（最新版） / 57600（旧版） |
| フォーマット | CSV: `1234, 567, 89, 0, 45, 2300, 100, 3800, ` |
| データ数 | 8個（固定） / 値の範囲: 0〜約4300 |
| デバイスパス | `/dev/ttyACM0`（R4） / `/dev/ttyUSB0`（Every） |
| 設定 | 8N1、フロー制御なし |

### パターン2: Raspberry Pi 直結（Arduinoなし）

```
IHS基板 --(SPI/GPIO)--> Raspberry Pi 5 / Pico
```

- Raspberry PiのGPIOピンで直接SPI通信（1.96MHz）
- Pythonスクリプト（IHS11b.py + Sensor_CLED1.py）で制御
- 依存ライブラリ: `spidev`, `gpiozero`, `lgpio`

---

## 3. IHS基板ピンアウト（JP1コネクタ）

| PIN | 名称 | 説明 |
|-----|------|------|
| 1 | +5V | 電源 5V |
| 2 | GND | グランド |
| 3 | A | ILEDチャンネル(0-7) 0bit |
| 4 | B | ILEDチャンネル(0-7) 1bit |
| 5 | C | ILEDチャンネル(0-7) 2bit |
| 6 | SS | SPI Slave-Select (active-Low) |
| 7 | MOSI | SPI Input |
| 8 | MISO | SPI Output |
| 9 | SCLK | SPI Clock |
| 10 | SEL_SEN | SPI選択（High:センサー/ADC、Low:CLED） |
| 11 | OE_ILED | 赤外線LED 有効/無効 |
| 12 | FIX_CLED | CLEDシフトレジスタ ラッチ |
| 13 | OE_CLED | CLED出力 ON/OFF |
| 14 | PWM_CLED | PWMでCLED明るさ調節 |

---

## 4. Arduinoピンアサイン

| JP1ピン | Arduino ピン | 信号名 | 機能 |
|---------|------------|--------|------|
| 1 | 5V | +5V | 電源 |
| 2 | GND | GND | グランド |
| 3 | D2 | A (COL bit0) | チャンネル選択 0bit |
| 4 | D3 | B (COL bit1) | チャンネル選択 1bit |
| 5 | D4 | C (COL bit2) | チャンネル選択 2bit |
| 6 | D8 (SS2) | SS | SPI スレーブ選択 |
| 7 | D11 (MOSI) | MOSI | SPI データ出力 |
| 8 | D12 (MISO) | MISO | SPI データ入力 |
| 9 | D13 (SCK) | SCK | SPI クロック |
| 10 | D5 | SEL_SEN | H:センサー, L:CLED |
| 11 | D6 | OE_ILED | H:赤外線LED ON |
| 12 | D7 | FIX_CLED | LOW→HIGH:CLED反映 |
| 13 | D10 | OE_CLED | CLED出力有効 |
| 14 | D9 | PWM_CLED | CLED明るさ制御 |

**SPI設定**: 2MHz、SPI_MODE0、MSB First

---

## 5. センサー値の仕様

### AD値の計算式

```
近似距離値 = vOn - vOff - (vOff >> 2) + (vOn >> 4) - adAryInit[col]
```

- **vOff**: 赤外線LED OFF時のADC値（環境光）
- **vOn**: 赤外線LED ON時のADC値（環境光 + 反射光）
- **adAryInit[col]**: 起動時キャリブレーション値

### 6段階値テーブル

| レベル | AD値範囲 | LED色 | 意味 |
|--------|---------|-------|------|
| 0 | < 90 | 消灯 | 検出なし |
| 1 | 90〜275 | 赤 | 遠い |
| 2 | 275〜535 | 黄 | |
| 3 | 535〜990 | 緑 | |
| 4 | 990〜1750 | 水色 | |
| 5 | 1750〜2800 | 青 | |
| 6 | 2800以上 | 赤紫 | 近い |

---

## 6. Arduino Uno R4 互換性調査

### 結論: 動作可能（軽微な対応あり）

Uno R4 Minima/WiFi は Nano R4 と同じ Renesas RA4M1（48MHz）を搭載、ピンアサインも完全互換。

**互換性テーブル:**

| 項目 | 判定 | 理由 |
|------|------|------|
| SPI (D11/D12/D13) | 互換 | 全ボード共通 |
| GPIO (D2〜D10) | 互換 | 全ピン利用可能 |
| PWM (D9) | 互換 | Uno R4でもPWM対応 |
| プロセッサ | 同一 | RA4M1 48MHz |

### 必要な対応

1. **コードのマクロ修正（推奨）**: Sensor.cpp の `#ifdef ARDUINO_NANO_R4` を以下に変更
   ```cpp
   #if defined(ARDUINO_NANO_R4) || defined(ARDUINO_MINIMA) || defined(ARDUINO_UNOWIFIR4)
   ```
2. **物理配線**: Uno R4にはブレッドボード+ジャンパーワイヤーで配線が必要
3. **シリアル出力の有効化**: `#define Monitor` のコメントを外して再書き込み

### マクロ不一致の注意

コード中の `ARDUINO_NANO_R4` はArduino IDEが実際に定義する `ARDUINO_NANOR4` と名前が異なる。Uno R4では `ARDUINO_MINIMA` / `ARDUINO_UNOWIFIR4` が定義される。

---

## 7. Raspberry Pi 5 GPIOピン割り当て

```python
PIN_CONFIG = {
    'COL': ((18, 0), (23, 1), (24, 2)),
    'SPI': (0, 1960000),
    'SEL_SEN': 5,
    'OE_ILED': 6,
    'FIX_CLED': 13,
    'OE_CLED': 19,
    'PWM_CLED': 26,
    'ROW': ((16, 0), (20, 1), (21, 2))
}
```

---

## 8. Raspberry Pi Pico GPIOピン割り当て

```python
pinDic = {
    'COL': ((0, 0), (1, 1), (2, 2)),
    'SS': (5, 1),
    'SPI': 0,
    'SEL_SEN': 7,
    'OE_ILED': 8,
    'FIX_CLED': 9,
    'OE_CLED': 10,
    'PWM': 11,
    'ROW': ((19, 0), (20, 1), (21, 2))
}
```

---

## 9. ダウンロード済みマニュアル一覧

`docs/manuals/` に格納:

- **ユーザーマニュアル1_20.pdf** --- IHSユーザーマニュアル
- **モーション・スイッチ_ユーザーマニュアル.pdf** --- モーションスイッチ用マニュアル
- **Arduino_Nano_Every_プログラム_3c.zip** --- Arduino Nano Every用プログラム
- **IHS11_Nano_R4_プログラム.zip** --- IHS11 Nano R4用プログラム
- **IHS_Nano_Every_R4共通プログラム.zip** --- Nano Every/R4共通プログラム（最新・推奨）
- **Raspberry_Pi_Pico_プログラム.zip** --- Raspberry Pi Pico用プログラム
- **Raspberry5_プログラム.zip** --- Raspberry Pi 5用プログラム
- **public/MotionSW/MotionSw_00.zip** --- モーションスイッチプログラム

---

## 10. 注意事項

- **起動時の校正**: LEDが青く光るまでセンサー上空に手や物を近づけないこと
- **静電気**: 通電中はセンサーやマイコンに触らない（静電気で破損の恐れ）
- **赤外線干渉**: 動作中は強い赤外線を放出するため、付近のリモコンに影響する可能性あり
- **電源ラインのショートに注意**: 配線は必ず電源OFFの状態で行うこと
- **並列接続**: 最大16枚まで動作確認済み（JP2の設定変更が必要）

---

## 11. 参考リンク

- 公式サイト: <https://interactive-hand-sensor.com/root/>
- Raspberry Pi Example: <https://interactive-hand-sensor.com/root/raspberry-pi-example>
- Raspberry Pi Pico Example: <https://interactive-hand-sensor.com/root/raspberry-pi-pico-example>
- ユーザーマニュアル: <https://interactive-hand-sensor.com/root/user-manual>
- ダウンロード (Google Drive): <https://drive.google.com/drive/folders/1apqLGDlBQQrGnEpgINgA0En2ZdTqqJnb>
- 販売ページ: <https://www.switch-science.com/products/6495/>

---

調査日: 2026-02-12
