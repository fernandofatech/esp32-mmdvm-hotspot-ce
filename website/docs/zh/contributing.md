# 参与贡献

这个版本之所以存在，是因为爱好者们乐于分享自己学到的东西。你可以用很多方式帮忙，而且都不要求你会编程。

## 报告问题

[新建一个 issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose)，
并选择类型：缺陷、新网络、翻译、新开发板、想法。报告缺陷时，附上 `status`、
`diag`、`stats` 和 `logs 100` 的输出（见[诊断](diagnostics.md)），可以省去很多猜测。

## 适合入门的贡献

- **在你的网络上测试**（TGIF、FreeDMR、ADN、DMR+、SystemX、XLX），告诉我们哪些能用。
- **翻译**：网站内容在 `website/docs/<language>/`。改正一句话，或者添加一种语言。
- **主服务器**：`src/web/include/bm_servers.h` 中缺少或已过时的主机。
- 其他开发板和外壳的**截图与照片**。
- **文档**：凡是让你感到困惑的地方，都值得在这里写上一句。

## Pull request

1. Fork 仓库，从 `main` 建立分支，每个 pull request 只涉及一个主题。
2. `pio run -e tdisplay-s3 -e eth-elite` 和 `make -C test` 必须通过（GitHub Actions 会检查）。
3. 说明你测试了什么，用的是什么硬件。
4. 在你改动的每个文件中，保留许可证头部以及对 PD2EMC 和 PD8JO 的署名。

如果某项修复同样适用于[原版项目](https://github.com/javastraat/esp32_mmdvm_hotspot)，
会先提交给原版项目，让所有人都受益。

## 代码风格

与周围的代码保持一致：缩进 2 个空格，注释说明*为什么*，代码和日志使用英语，日志和控制台中
不得出现任何机密信息。注意内部 RAM 的用量：大缓冲区要放到 PSRAM。
