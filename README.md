# OBELISK v6 - SPA Full Rewrite

## 架构变更
- **单页 SPA**: 所有板块在一个 index.html，JS 切换 div，Firebase Auth 永不丢失
- **Three.js**: 3D 粒子背景，鼠标交互
- **Tone.js**: 背景氛围音 + 交互音效
- **GSAP-style**: CSS 页面切换动画
- **C++ WASM**: core.cpp 编译后嵌入，处理信号/频谱/风险算法

## 部署
1. `index_v6.html` 重命名为 `index.html` 覆盖到仓库根目录
2. `git add index.html && git commit -m "v6 spa" && git push origin main`
3. Firebase Console → Firestore Rules → 粘贴 `firestore_v3.rules` → Publish
4. 创建 `system/admins` 文档，字段 `uids` = `["nCZLU2r9YfXVTrQ79EJqWJxPPT03"]`

## C++ 编译（可选）
```bash
# 安装 Emscripten
emcc core.cpp -o core.js -s WASM=1 -s EXPORTED_FUNCTIONS='["_init","_generateSignal","_processSpectrum","_calculateRisk","_encrypt"]' -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap"]'
# 将生成的 core.js 和 core.wasm 放入仓库
```

## 操作
- 点击 splash 任意位置 / 3 秒自动显示按钮
- 终端输入 `help` 查看命令
- `/` 聚焦终端，`Esc` 关闭弹窗
- 右下角音频控制点击开启/静音
- 登录后 ADMIN 特权自动触发
