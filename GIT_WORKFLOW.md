# Git 工作流说明

本文档对应课程要求中的 “весь код в Git-репозитории: ветки, коммиты, pull request, разрешение конфликтов”。

## 1. 分支约定

- `main`：稳定分支，只通过 Pull Request 合入。
- 功能分支命名：
  - `feature/<краткое-название>` — 新功能或改造；
  - `fix/<краткое-название>` — 缺陷修复；
  - `docs/<краткое-название>` — 文档与图表。
- 每个功能分支只解决一个明确任务，提交信息使用 “类型: 简短说明”，例如：
  - `feat: add three-state thresholds and sensor factory`
  - `fix: parse units from sensor config`
  - `test: cover derived indicators and full report`
  - `docs: update README and Git workflow`

## 2. 本地开发流程

```bat
git switch main
git pull --ff-only origin main
git switch -c feature/my-change
:: 修改代码并构建、测试
cmake --build out\build\x64-debug
ctest --test-dir out\build\x64-debug --output-on-failure
git add <files>
git commit -m "feat: describe the change"
git push -u origin feature/my-change
```

创建分支后不要直接在 `main` 上开发，也不要使用 `git push --force` 覆盖远端历史。

## 3. Pull Request 流程

1. 将功能分支推送到 GitHub；
2. 在 GitHub 仓库页面点击 **Compare & pull request**；
3. 目标分支选择 `main`，填写变更内容、测试结果和关联任务；
4. 等待至少一名团队成员审阅（个人项目可由教师或助教审阅）；
5. 审阅通过后使用 **Squash and merge** 或 **Merge pull request** 合并；
6. 合并后删除远端功能分支，本地切回 `main` 并执行 `git pull --ff-only`。

## 4. 冲突产生与解决

当两个分支修改了同一文件的同一区域时，合并或 PR 页面会提示冲突。

本地复现与解决步骤：

```bat
git switch main
git pull --ff-only origin main
git switch feature/my-change
git merge main
:: Git 在冲突文件中写入 <<<<<<< ======= >>>>>>> 标记
:: 手动保留正确内容并删除标记
git add <conflict-files>
git commit -m "merge: resolve conflict with main"
ctest --test-dir out\build\x64-debug --output-on-failure
git push
```

若在 GitHub PR 页面解决冲突：

1. 点击 **Resolve conflicts**；
2. 编辑冲突区域，保留两边需要的修改并删除冲突标记；
3. 点击 **Mark as resolved** → **Commit merge**；
4. 重新等待 CI/本地测试通过后合并 PR。

冲突解决后必须重新构建并运行全部测试，确认没有破坏现有功能。

## 5. 本次改造的本地状态

- 当前本地分支：`feature/variant6-completion`；
- 该分支只保存在本机，尚未推送到 `origin`；
- 后续在另一台电脑上继续开发前，需要先从当前电脑推送该分支，或复制包含 `.git` 的整个项目目录。