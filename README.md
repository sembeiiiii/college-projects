# College Projects

大學通識程式設計課的期末專題，兩個用 C++ 寫的小遊戲。

**🎮 Demo Site → [https://sembeiiiii.github.io/college-projects/](https://sembeiiiii.github.io/college-projects/)**

兩個遊戲的網頁版（HTML5 Canvas + JavaScript）已經部署在 GitHub Pages，打開瀏覽器就能直接玩，邏輯與原版 C++ 一致。

---

## 瘋狂曲棍球 (Crazy Hockey)

> 雙人對戰的冰球遊戲，用畢氏定理實作圓形碰撞，還有瘋狂模式

### 玩法

- **紅方**：方向鍵 ↑ ↓ ← → 移動板子
- **藍方**：W A S D 移動板子
- 把球打進對方門框得分，60 秒一般模式結束後進入 **瘋狂模式**（每秒噴一顆球）

### 障礙物

| 顏色 | 效果 |
|------|------|
| ⬜ 白色 | 板子 +50 寬度 |
| 🔲 灰色 | 板子縮小 80% |

### 技術重點

碰撞偵測用畢氏定理計算圓心到矩形最近點的距離，同時處理了穿透問題與八個方向的邊角反彈。

```
使用語言：C++（Borland C++ Builder / VCL）
```

---

## 恐龍跑酷 (Dinosaur Runner)

> 終端機版的跑酷遊戲，恐龍要閃避往左移動的障礙物

### 玩法

| 按鍵 | 動作 |
|------|------|
| ↑ / W | 跳躍 |
| ↓ / S | 下蹲（加速落地） |

障礙物分為樹幹（高低不同）和飛鳥，分數隨時間持續累積。

```
使用語言：C++（Dev-C++ / Console）
```

---

## 環境需求

| 專案 | 開發環境 |
|------|---------|
| crazy-hockey | Borland C++ Builder 6 |
| dinosaur-runner | Dev-C++ 或任何支援 `<windows.h>` 的 C++ 編譯器 |
