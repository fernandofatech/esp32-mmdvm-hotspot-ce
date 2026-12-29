---
title: 社区地图
hide:
  - toc
---

# 社区地图

最近几天内有过上报、运行本版本的热点。这些数字来自固件（v2026.12.08.7 及更高版本）的匿名[遥测](privacy.md)，每 5 分钟刷新一次。

<div id="ce-map-app" data-fw-ce="Community Edition" data-fw-original="原版 (javastraat)" data-fw-mod="修改版" data-loading="加载中…" data-unavailable="统计数据暂不可用，请稍后再试。" data-updated="更新于 {t}。每 5 分钟刷新一次。" data-hotspot="{n} 台热点" data-hotspots="{n} 台热点" data-installs="{n} 次安装" data-updates="{n} 次更新" data-empty="暂无数据">
<div class="ce-stats">
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_24h">…</span><span class="ce-stat__label">最近 24 小时活跃</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_7d">…</span><span class="ce-stat__label">最近 7 天活跃</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="countries">…</span><span class="ce-stat__label">国家和地区</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="on_map">…</span><span class="ce-stat__label">地图上显示</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="installs">…</span><span class="ce-stat__label">自 2026-12-09 起的安装次数</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="updates">…</span><span class="ce-stat__label">自 2026-12-09 起的更新次数</span></div>
</div>
<div id="ce-map" class="ce-map" role="region" aria-label="正在使用的热点世界地图"></div>
<p class="ce-legend"><span class="ce-legend__anon">匿名：按互联网连接所在城市，每个城市一个点</span><span class="ce-legend__calls">显示呼号（机主主动开启）：精度约 10 km</span></p>
<p class="ce-map-status" aria-live="polite">加载中…</p>
<div class="ce-bars">
<div class="ce-bars__box"><p class="ce-bars__title">固件</p><div data-list="firmwares"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">固件版本</p><div data-list="versions"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">国家和地区</p><div data-list="countries"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">城市</p><div data-list="cities"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">互联网服务商</p><div data-list="isps"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">开发板</p><div data-list="boards"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">语音模式</p><div data-list="modes"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">网络</p><div data-list="networks"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">各版本安装次数</p><div data-list="installs_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">各版本更新次数</p><div data-list="updates_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">各国家和地区安装次数</p><div data-list="installs_by_country"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">各服务商安装次数</p><div data-list="installs_by_isp"></div></div>
<div class="ce-bars__box ce-daily-box"><p class="ce-bars__title">最近 60 天每日安装（橙色）和更新（绿色）次数</p><div data-daily></div></div>
</div>
</div>

!!! info "隐私"
    匿名热点显示在其互联网连接所在**城市**的中心，不带呼号，并与同一城市的其他热点归为一组。服务器会保存 CDN 根据 IP 地址推断出的国家、州/省、城市和服务商，但不保存 IP 地址本身、DMR ID 或 Wi-Fi 名称。只有机主开启了*在地图上显示*，热点才会带呼号出现，位置取整到约 10 km。每次全新安装和每次固件更新都会计入计数器，这些只是数字，不会透露任何人的身份。详细说明和关闭方法见[遥测与隐私](privacy.md)。
