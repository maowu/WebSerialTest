# Web Serial 滑桿測試

- [3D 旋轉範例](https://maowu.github.io/WebSerialTest/)
- [最小滑桿範例](https://maowu.github.io/WebSerialTest/basic.html)

> **瀏覽器需求**：請使用桌面版 Chrome 或 Edge 連接 Arduino／M5 Atom。Safari（macOS、iOS）不支援 [Web Serial API](https://developer.mozilla.org/en-US/docs/Web/API/Serial)，無法建立序列埠連線，仍可開啟網頁並手動操作滑桿。

1. Arduino IDE 選擇實際板型（M5Atom 或 Arduino UNO），開啟 `M5Test.ino` 並上傳。AtomS3 請選擇對應板子；使用原生 USB 時須啟用 USB CDC On Boot。
2. 關閉 Arduino IDE 的 Serial Monitor，釋放 USB 序列埠。
3. 使用桌面版 Chrome 或 Edge 開啟 [GitHub Pages 3D 範例](https://maowu.github.io/WebSerialTest/)，點選連接圖示並選擇對應的 USB 序列埠。

開發板每 20 ms 傳送 `0–4095` 的滑桿模擬值，約 4 秒完成一次左右往返。序列埠速率為 115200，資料為換行分隔的 JSON 事件，例如 `["slider",2048]`，與 [SimpleWebSerial](https://github.com/fmgrafikdesign/SimpleWebSerialJS) 的事件格式相容。

網頁使用瀏覽器原生 Web Serial API，直接接收 USB Serial 訊號，無需額外函式庫或 WebSocket。GitHub Pages 已提供靜態網頁，使用時無需啟動本機伺服器。

連線後顯示序列埠的 USB VID/PID（若有提供）。USB 轉序列晶片的 VID/PID 未必能區分開發板型號。更新開發板韌體後，每秒透過 `["device","M5STACK_ATOM"]` 回報 Arduino IDE 選擇的板型；其他裝置也可選擇傳送相同格式。

Arduino UNO R3 使用相同的 115200 baud 和 0–4095 模擬值，無需調整網頁。建立序列埠連線時，UNO 可能自動重啟，稍候即可收到資料。

## 3D 旋轉測試

滑桿的 `0–4095` 線性映射至 `0–360°`，透過 Sketchfab Viewer API 環繞指定的 [Statue girl 模型](https://sketchfab.com/3d-models/statue-girl-in-ile-de-puteaux-france-ccbd5ce085864cad83d72bf43c4f0a14)。模型由 HoangHiepVu 創作，使用官方嵌入播放器，載入需要網路連線。未連接硬體時可手動拖曳網頁滑桿測試。

## 最小滑桿範例

開啟 [最小滑桿範例](https://maowu.github.io/WebSerialTest/basic.html)，使用相同 Arduino 韌體即可測試即時數值與滑桿位置。未連線時亦可手動調整滑桿，無須載入 3D 模型。

## Chrome 手機模擬

Chrome 159 的裝置模擬存在 [跨來源 iframe 繪圖比例問題](https://issues.chromium.org/issues/590532657)。若播放器周圍留下空白，在 DevTools 的 Responsive 模式將 DPR 設為與電腦螢幕相同（Retina 通常為 2），即可驗證畫布排版。

## 本機開發（選用）

僅需在修改前端及本機預覽時啟動 HTTP 伺服器：

```sh
python3 -m http.server 8000 --bind 127.0.0.1 --directory web
```

使用桌面版 Chrome 或 Edge 開啟 http://localhost:8000/ 或 http://localhost:8000/basic.html。
