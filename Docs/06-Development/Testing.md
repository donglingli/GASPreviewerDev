# 环境与回归清单

交接环境为 Windows、Launcher UE 5.8.4、VS 2022、MSVC v143。用户负责 Development Editor / Win64 构建及实操。引擎源码从 UE_5.8/Engine/Source 查找。构建依赖变化后建议关闭编辑器常规编译。原副本测试受到 Live Coding 干扰。

| 操作 | 期望与记录 |
|---|---|
| 连续两次 GASPreviewer.CreatePreviewScene | 首次有 Mesh、Idle 和步进日志，第二次提示已存在 |
| 连续两次 GASPreviewer.DestroyPreviewScene | 首次销毁，第二次提示无场景。随后重新创建验证资源可用 |
| 两次 GASPreviewer.OpenWindow | 显示坐标轴、可停靠、重复请求激活已有页。对照世界名确认销毁命令场景不关闭视口场景 |
| 关闭标签并重开 | 内容正常重建。当前独立命令场景另行销毁 |
| 保留场景正常退出 | 检查销毁和 Shutdown 日志以及进程退出。强制结束不计通过 |

记录日期、工程或副本、用户操作、关键日志及失败步骤。将结果同步至 [状态](../STATUS.md) 和对应功能页。
