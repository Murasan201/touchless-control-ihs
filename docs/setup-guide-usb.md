# IHS + Raspberry Pi 5 USB接続 セットアップ手順

IHS（Arduino Nano R4 付属）を Raspberry Pi 5 に USB 接続してセンサーデータを取得するまでの手順。

---

## 前提条件

- IHS 本体に Arduino Nano R4 が接続済み
- Raspberry Pi 5 に Raspberry Pi OS がインストール済み
- USB Type-C ケーブル（データ通信対応）が手元にある

---

## Step 1: Raspberry Pi OS の初期セットアップ

> 既にセットアップ済みの場合は Step 2 へスキップ。

### 1-1. OS イメージの書き込み

PC で Raspberry Pi Imager を使い、microSD カードに OS を書き込む。

```
# Raspberry Pi Imager のダウンロード
# https://www.raspberrypi.com/software/
```

- OS: **Raspberry Pi OS (64-bit)** を選択
- 設定で SSH を有効化、Wi-Fi を設定しておくとヘッドレス運用が楽

### 1-2. 初回起動

1. microSD カードを Raspberry Pi 5 に挿入
2. 電源アダプタ（5V/5A USB-C）を接続して起動
3. 初回セットアップウィザードに従う（言語、Wi-Fi、パスワード等）

### 1-3. システム更新

```bash
sudo apt update && sudo apt upgrade -y
```

---

## Step 2: Arduino ファームウェアのシリアル出力を有効化

> **重要**: 出荷時のファームウェアではシリアル出力が**無効（コメントアウト）** になっている場合がある。まず Step 3 で接続テストを行い、データが出ていなければこの手順を実施する。

### 2-1. 確認が必要な箇所

Arduino に書き込まれているスケッチ `IHS11_Nano_Every_R4.ino` の setup() 内：

```cpp
void setup() {
  //下（11行）のコメントを外すとシリアルモニタで距離(max4300)が見られます
  // #define Monitor          // ← この行のコメントを外す
  #ifdef Monitor
  Serial.begin(115200);       // ボーレート 115200
  #endif
  sensor.init();
  cled.set(5);
  delay(600);
}
```

`// #define Monitor` → `#define Monitor` に変更する必要がある。

### 2-2. ファームウェア書き込み手順（PC が必要）

**必要なもの**: PC + Arduino IDE + USB Type-C ケーブル

#### ライブラリの配置

マニュアル付属のプログラム（`IHS_Nano_Every_R4共通プログラム`）を展開し、以下のようにフォルダを配置：

```
Arduino/
├── sketch/
│   └── IHS11_Nano_Every_R4/
│       └── IHS11_Nano_Every_R4.ino    ← スケッチ
└── libraries/
    ├── Sensor/
    │   ├── Sensor.cpp
    │   └── Sensor.h
    └── CLED/
        ├── CLED.cpp
        └── CLED.h
```

#### スケッチの修正

`IHS11_Nano_Every_R4.ino` を開き、`#define Monitor` のコメントを外す：

```cpp
void setup() {
  #define Monitor              // コメントを外した状態
  #ifdef Monitor
  Serial.begin(115200);
  #endif
  sensor.init();
  cled.set(5);
  delay(600);
}
```

#### Arduino IDE での書き込み

1. Arduino IDE を起動し、スケッチを開く
2. **ツール → ボード → Arduino UNO R4 Boards → Arduino Nano R4** を選択
3. Arduino を USB で PC に接続
4. **ツール → ポート → /dev/ttyACM0**（Linux）または **COMx**（Windows）を選択
5. **→ ボタン**（書き込み）をクリック

#### 注意事項

- 通電中はセンサーやマイコンに触れないこと（静電気で破損の恐れ）
- 書き込み完了後、PC から外して Raspberry Pi に接続する

---

## Step 3: IHS を Raspberry Pi 5 に USB 接続

### 3-1. 接続

1. **IHS のセンサー上空に手や物を置かない状態にする**（キャリブレーションのため）
2. USB Type-C ケーブルで IHS（Arduino Nano R4）と Raspberry Pi 5 を接続
3. IHS の LED が**青色に光るまで待つ**（約1〜2秒、キャリブレーション完了の合図）

### 3-2. デバイスの認識確認

```bash
# USB デバイスとして認識されているか確認
ls /dev/ttyACM*
```

期待される出力：

```
/dev/ttyACM0
```

表示されない場合：

```bash
# USB デバイス一覧を確認
lsusb

# カーネルログで確認
dmesg | tail -20
```

`Arduino` や `Renesas` の文字が見えれば認識されている。

### 3-3. アクセス権限の設定

一般ユーザーでシリアルデバイスにアクセスするため、`dialout` グループに追加：

```bash
# 現在のユーザーを dialout グループに追加
sudo usermod -aG dialout $USER
```

**設定反映のため、一度ログアウトして再ログイン**（または再起動）：

```bash
# 再起動
sudo reboot
```

再ログイン後、グループに追加されたか確認：

```bash
groups
# 出力に "dialout" が含まれていればOK
```

---

## Step 4: Python 環境のセットアップ

### 4-1. 必要パッケージのインストール

```bash
# pyserial のインストール
sudo apt install -y python3-serial
```

> `pip install pyserial` でも可。Raspberry Pi OS では apt 経由が推奨。

### 4-2. 動作確認（コマンドラインで簡易テスト）

```bash
# シリアルデータが流れているか確認（Ctrl+C で停止）
python3 -c "
import serial, sys
ser = serial.Serial('/dev/ttyACM0', 115200, timeout=2)
print('接続OK: /dev/ttyACM0 (115200bps)')
print('データ受信待ち... (Ctrl+C で停止)')
for i in range(10):
    line = ser.readline().decode('utf-8', errors='ignore').strip()
    if line:
        print(f'  [{i+1}] {line}')
    else:
        print(f'  [{i+1}] (データなし)')
ser.close()
"
```

#### 成功した場合の出力例

```
接続OK: /dev/ttyACM0 (115200bps)
データ受信待ち... (Ctrl+C で停止)
  [1] 42, 15, 0, 8, 3, 120, 55, 22,
  [2] 45, 12, 0, 5, 2, 115, 50, 20,
  [3] 40, 18, 3, 10, 5, 125, 58, 25,
  ...
```

8つのカンマ区切り数値（0〜4095）が表示されれば成功。

#### データが来ない場合

→ **Step 2 に戻り**、Arduino ファームウェアの `#define Monitor` を有効化する。

---

## Step 5: センサーデータ読み取りスクリプト

### 5-1. テストスクリプトの作成

```bash
mkdir -p ~/ihs-test
```

`~/ihs-test/read_sensor.py` として保存：

```python
#!/usr/bin/env python3
"""IHS センサーデータ読み取りスクリプト"""

import serial
import sys
import time

# === 設定 ===
PORT = '/dev/ttyACM0'
BAUD_RATE = 115200
NUM_CHANNELS = 8

# 距離レベル閾値（AD値 → 6段階）
CRITERIA = [90, 275, 535, 990, 1750, 2800]
LEVEL_NAMES = ['---', '遠い', 'やや遠', '中間', 'やや近', '近い', '非常に近い']


def ad_to_level(ad_value):
    """AD値を6段階の距離レベルに変換"""
    for i, threshold in enumerate(CRITERIA):
        if ad_value < threshold:
            return i
    return len(CRITERIA)


def main():
    print(f'IHS センサーモニター')
    print(f'ポート: {PORT}  ボーレート: {BAUD_RATE}')
    print(f'終了: Ctrl+C')
    print('-' * 70)

    try:
        ser = serial.Serial(PORT, BAUD_RATE, timeout=1)
        time.sleep(0.5)  # 接続安定待ち
    except serial.SerialException as e:
        print(f'エラー: シリアルポートを開けません - {e}')
        print(f'  確認事項:')
        print(f'    - USB ケーブルが接続されているか')
        print(f'    - ls /dev/ttyACM* でデバイスが見えるか')
        print(f'    - dialout グループに所属しているか (groups コマンドで確認)')
        sys.exit(1)

    print(f'接続OK。データ受信中...\n')

    try:
        while True:
            line = ser.readline().decode('utf-8', errors='ignore').strip()
            if not line:
                continue

            # CSV パース
            try:
                values = [int(v.strip()) for v in line.split(',') if v.strip()]
            except ValueError:
                continue

            if len(values) != NUM_CHANNELS:
                continue

            # 表示
            levels = [ad_to_level(v) for v in values]
            bar = ' '.join(f'ch{i}:{v:4d}({LEVEL_NAMES[levels[i]]:>4s})'
                          for i, v in enumerate(values))
            print(f'\r{bar}', end='', flush=True)

    except KeyboardInterrupt:
        print('\n\n終了しました。')
    finally:
        ser.close()


if __name__ == '__main__':
    main()
```

### 5-2. 実行

```bash
python3 ~/ihs-test/read_sensor.py
```

手をセンサーに近づけると、値がリアルタイムに変化するのを確認できる。

---

## Step 6: 動作確認チェックリスト

| # | 確認項目 | コマンド / 方法 | 期待結果 |
|---|---------|---------------|---------|
| 1 | USB デバイス認識 | `ls /dev/ttyACM*` | `/dev/ttyACM0` が表示 |
| 2 | アクセス権限 | `groups` | `dialout` が含まれる |
| 3 | pyserial インストール | `python3 -c "import serial; print('OK')"` | `OK` |
| 4 | シリアルデータ受信 | Step 4-2 の簡易テスト | 8チャネル CSV データ表示 |
| 5 | キャリブレーション | IHS 起動時の LED 確認 | LED が青色に点灯 |
| 6 | センサー反応 | 手をかざして値の変化確認 | 近づけると値が増加 |

---

## トラブルシューティング

### `/dev/ttyACM0` が見えない

```bash
# デバイス認識状況を確認
dmesg | grep -i 'tty\|acm\|usb\|arduino\|renesas'

# 全 USB デバイスを表示
lsusb
```

- USB ケーブルが**データ通信対応**か確認（充電専用ケーブルでは認識しない）
- 別の USB ポートを試す
- ケーブルを抜き差しする

### Permission denied エラー

```bash
# 一時的な対処（再起動で元に戻る）
sudo chmod 666 /dev/ttyACM0

# 恒久的な対処（推奨）
sudo usermod -aG dialout $USER
# → 再ログインが必要
```

### データが受信できない（空行のみ）

Arduino ファームウェアのシリアル出力が無効の可能性。**Step 2** を参照して `#define Monitor` を有効化する。

### データが文字化けする

ボーレートの不一致。Arduino 側は **115200bps** に設定されている。Python 側も同じ値を指定する。

### キャリブレーション失敗（感度が低い）

センサー上空に手や物がある状態で起動した場合に発生する。

1. USB ケーブルを抜いて電源を切る
2. センサー上空に何もない状態にする
3. USB ケーブルを再接続（LED が青色に光るまで待つ）

### Raspberry Pi の USB 給電不足

IHS の消費電力は約 1W（180mA）。通常は問題ないが、他の USB デバイスを多数接続している場合は給電不足の可能性がある。

```bash
# USB 電源警告を確認
dmesg | grep -i 'under-voltage\|over-current'
```

対処: 不要な USB デバイスを外す、またはセルフパワー USB ハブを使用する。
