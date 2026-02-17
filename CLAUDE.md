# CLAUDE.md

このファイルはClaude Codeがこのリポジトリで作業する際のガイドラインです。

## リポジトリ情報

- **リポジトリ**: https://github.com/Murasan201/touchless-control-ihs
- **プロジェクト名**: touchless-control-ihs
- **ライセンス**: MIT License

## プロジェクト概要

本プロジェクトは**双方向ハンドセンサー（Interactive Hand Sensor / IHS）** を活用したアプリケーションを開発するものである。

### 双方向ハンドセンサーとは

- **公式サイト**: https://interactive-hand-sensor.com/root/
- **マニュアル（Google Drive）**: https://drive.google.com/drive/folders/1apqLGDlBQQrGnEpgINgA0En2ZdTqqJnb
- 非接触の空間センサーで、手の位置・速度・方向を検出する「ソフトウェアセンサー」技術
- 距離センサーアレイにより3D空間をグラフィカルに表現
- 検出距離: 約20cm、処理サイクル: 8センサーを1.2msで処理
- スイッチング・フォトリフレクタ（SPR）技術を採用（特許取得済み）
- カラーLEDによる距離・データの可視化機能

### ローカルマニュアル

ダウンロード済みマニュアルは `docs/manuals/` に格納:

- `ユーザーマニュアル1_20.pdf` — IHSユーザーマニュアル
- `モーション・スイッチ_ユーザーマニュアル.pdf` — モーションスイッチ用マニュアル
- `Arduino_Nano_Every_プログラム_3c.zip` — Arduino Nano Every用プログラム
- `IHS11_Nano_R4_プログラム.zip` — IHS11 Nano R4用プログラム
- `IHS_Nano_Every_R4共通プログラム.zip` — Nano Every/R4共通プログラム
- `Raspberry_Pi_Pico_プログラム.zip` — Raspberry Pi Pico用プログラム
- `Raspberry5_プログラム.zip` — Raspberry Pi 5用プログラム
- `public/MotionSW/MotionSw_00.zip` — モーションスイッチプログラム

## ドキュメント管理

- プロジェクトのドキュメントはすべて `docs/` ディレクトリに集約する
- 設計書、仕様書、議事録、調査メモなどは `docs/` 配下に適切なサブディレクトリを作成して管理する

## PM（プロジェクトマネージャー）ルール

- **本プロジェクトのPMはClaude Code（メインエージェント）またはGPT系エージェントが担う**
- PMは自身のコンテキストをクリーンに保つことを最優先とする
- 分割可能なタスクは積極的にサブエージェント（Task tool）またはAgent Teamに委譲する
  - 調査・探索タスク → `Explore` エージェントに委譲
  - 実装計画の策定 → `Plan` エージェントに委譲
  - 独立した実装タスク → `general-purpose` / `Bash` エージェントに委譲
- PMは全体の進捗管理・意思決定・ユーザーとのコミュニケーションに集中する
- 複数の独立タスクは並列でサブエージェントに投げ、効率を最大化する

## 開発ルール

- コミットメッセージは英語で記述する
- メインブランチは `main`
- コードの変更時は既存のコーディングスタイルに従う
