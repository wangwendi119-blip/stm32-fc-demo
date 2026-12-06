# firmware/

把 STM32 工程放在这个目录。

## 放什么

- CubeMX 生成的 `Core/`、`Drivers/`、`Middlewares/`（如果用 CubeIDE）
- 或 Keil 工程：`*.uvprojx` + `Core/` + `Drivers/`
- 你的应用代码（建议单独建 `App/`，放 `attitude.c`、`pid.c`、`mixer.c`）

## 不要放什么

- `Objects/`、`Listings/`、`Debug/`、`Release/`（已在 `.gitignore` 忽略）
- 编译产物：`*.o`、`*.axf`、`*.hex`、`*.map`
- 个人配置：`*.uvguix.*`、`*.user`

## 提交前检查

```bash
git status
```

确认没有上面这些文件；如果已经误提交，用：

```bash
git rm -r --cached firmware/Objects firmware/Listings
```
