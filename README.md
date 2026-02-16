# integrated_tf_demo_cpp

## 概要

本リポジトリは、ROS2における

- Topic通信
- tf2による座標変換
- ノード分離設計

を統合した最小構成デモです。

base_link基準で取得したセンサ点を、
tfを用いてmap基準へ変換し、再publishします。

---

## 構成

### ノード構成

fake_sensor_node --> transformer_node --> logger_node
(base_link) (mapへ変換) (出力表示)


### フレーム構成

map
└── odom
└── base_link


- `odom -> base_link` : dynamic（ロボット移動）
- `map -> odom` : static（簡易構成）

---

## 各ノードの役割

### fake_sensor_node

- `/sensor/point_bl` を publish
- frame_id = `base_link`
- 前方1mの点を周期的に出力（左右に微振動）

---

### transformer_node

- `/sensor/point_bl` を subscribe
- `map -> base_link` の transform を取得
- tf2を用いて `map` 基準へ変換
- `/sensor/point_map` を publish

---

### logger_node

- `/sensor/point_map` を subscribe
- map基準の座標をログ出力

---

## 学習ポイント

- tf2はフレームチェーンを自動合成する
- `lookupTransform("map", "base_link")` だけで
  `map -> odom -> base_link` を解決できる
- センサ値は通常ロボット基準で取得され、
  ナビゲーションでは地図基準に変換される

---

## 実行手順

### 1. tf環境を起動

```bash
ros2 run tf2_playground_cpp odom_base_broadcaster
ros2 run tf2_ros static_transform_publisher 0 0 0 0 0 0 map odom
```
### 2. デモノードを起動
```bash
ros2 run integrated_tf_demo_cpp fake_sensor_node
ros2 run integrated_tf_demo_cpp transformer_node
ros2 run integrated_tf_demo_cpp logger_node
```

## 期待される挙動
- logger_node に map基準の点が出力される
- ロボットが前進するため x が増加する
- yaw回転により y も変化する

## 設計的意義
このデモは、
- 通信（Topic）
- 座標系設計（tf）
- ノード分離アーキテクチャ
を統合した最小構成例です。

「センサ値をロボット基準から地図基準へ変換する」
という実務に近い流れを再現しています。