# Room Shift v0.4.0 — Windows 试玩说明

完整解压压缩包，运行 RoomShiftDemo.exe。此包适用于 Windows x64，无需 Unreal Engine、Python 或 Arduino IDE。

## 图文教学
首次点击 Start playing 会进入三页 Tutorial：转动与观察、对齐判定、完成拼合。按 Next step 翻页，Previous 返回，最后一页点击 Got it 开始。菜单中的 Tutorial / How to play 或 F1 可随时重看，Esc 返回菜单。图示是玩法示意，不是硬件接线图。

## 鼠标键盘
- 左键点选墙面或底部 A–E；也可按 1–5 选择。
- Q / E：所选面旋转 -90 / +90 度。
- 按住鼠标右键拖动：观察房间；Home：回正视角。
- 同一家具全部碎片达到目标角度并停稳后，会出现中央 ALIGNED 提示；按 Space 或点击 ASSEMBLE 归位。
- H：提示；Z：撤销；R：重置；Esc：菜单。

## 实体控制器
在 Settings 中选择 Physical controller。ESP32 与电脑连接同一个网络，固件目标 IP 必须是当前电脑的 Wi-Fi IPv4，UDP 端口 8000。关闭旧 OSC 桥接和其他占用此端口的游戏实例。请等到 Controller connected 后操作。

转动五个可动面控制墙面与碎片，倾斜或转动整个控制器改变视角。看见中央 SHAKE TO ASSEMBLE! 后，保持各面的角度，来回晃动整个控制器，使家具归位。没有 ALIGNED 提示时摇晃不会拼合。菜单期间不操作拼图，继续游戏后会重新建立控制器参考。

## 拼合判定
一次只需拼好一件家具，不必让所有家具同时对齐。默认角度误差允许 +/-5 度、停稳 0.2 秒；Tutorial 显示关卡实际配置。判定基于相关面的目标角度，不是碎片是否发生接触。完成的床、柜、桌、窗会回到原位，不再随墙面旋转。

当前包为试玩版。实体编码器精度仍取决于实物标定；测试电脑以外的性能和运行库环境可能不同。GitHub Source code ZIP 并非可直接游玩的 Windows 包。
