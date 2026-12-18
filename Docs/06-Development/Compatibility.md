# 兼容性与已知限制

首发基线 UE 5.8.4。按功能判定 Supported、Partial、Unsupported、Failed。未测试保留待验证，检查模块、插件和资产依赖后再判定。

| 范围 | 判定与限制 |
|---|---|
| Windows 编辑器标签页打开与停靠 | Supported，用户确认。入口为控制台 |
| 角色动画 | Partial，Idle 已连续显示，Montage 待测 |
| 标签拖出 | 松手触发 SceneViewport.cpp:555 ensure，F5 后恢复，未修复 |
| 预览视口 | D3D11 / SM5 下角色可见，关闭视口自动曝光后闪烁与中心光晕消失 |
| Sequencer 绑定、Cue | 待开发或验证 |
| 任意 Ability 与网络预测 | Unsupported，超出 MVP |
| 其他引擎版本 | 未测试，未承诺兼容 |

缺失测试资产时检查 [动画路径](../03-Features/Animation/README.md)。现有代码依赖固定对象路径。退出测试限制见 [当前状态](../STATUS.md)。
