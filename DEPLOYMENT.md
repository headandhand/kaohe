# 静态网页部署指南

本指南提供了多种部署静态网页的方法。

## 📁 静态网页文件位置

项目中的静态网页文件位于 `web/` 目录：
- `web/index.html` - 主页面

## 🚀 部署方法

### 方法1: GitHub Pages（推荐）

GitHub Pages 是免费且简单的静态网站托管服务。

#### 步骤：

1. **将网页文件推送到GitHub仓库**
   ```bash
   git add web/
   git commit -m "Add static website"
   git push origin main
   ```

2. **在GitHub上启用GitHub Pages**
   - 进入仓库 Settings → Pages
   - Source 选择 `Deploy from a branch`
   - Branch 选择 `main`，文件夹选择 `/web`
   - 点击 Save

3. **访问网站**
   - 网站地址：`https://[你的用户名].github.io/[仓库名]/`
   - 如果仓库名为 `dictionary`，则为：`https://[你的用户名].github.io/dictionary/`

#### 使用 GitHub Actions 自动部署（可选）

创建 `.github/workflows/deploy.yml`：

```yaml
name: Deploy to GitHub Pages

on:
  push:
    branches:
      - main

permissions:
  contents: read
  pages: write
  id-token: write

jobs:
  deploy:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      
      - name: Deploy to GitHub Pages
        uses: actions/configure-pages@v3
      
      - name: Upload artifact
        uses: actions/upload-pages-artifact@v2
        with:
          path: './web'
      
      - name: Deploy to GitHub Pages
        id: deployment
        uses: actions/deploy-pages@v2
```

### 方法2: Netlify

Netlify 提供免费的静态网站托管和持续部署。

#### 步骤：

1. **访问 [Netlify](https://www.netlify.com/) 并登录**

2. **拖放部署**
   - 直接将 `web/` 文件夹拖放到 Netlify 仪表板
   - 立即获得一个临时URL

3. **Git集成部署（推荐）**
   - 点击 "Add new site" → "Import an existing project"
   - 连接你的 GitHub 仓库
   - Build command: 留空（纯静态文件）
   - Publish directory: `web`
   - 点击 "Deploy site"

4. **自定义域名（可选）**
   - Settings → Domain management
   - 添加你的自定义域名

### 方法3: Vercel

Vercel 提供快速的静态网站托管。

#### 步骤：

1. **安装 Vercel CLI**
   ```bash
   npm i -g vercel
   ```

2. **部署**
   ```bash
   cd web
   vercel
   ```
   按照提示操作，首次部署需要登录。

3. **Git集成**
   - 访问 [Vercel](https://vercel.com/)
   - Import Project → 选择 GitHub 仓库
   - Root Directory: `web`
   - Framework Preset: Other
   - 点击 Deploy

### 方法4: 使用文档生成（Doxygen）

如果你想要自动生成API文档并部署：

#### 步骤：

1. **安装依赖**
   ```bash
   # 安装 Doxygen（Windows）
   # 下载：https://www.doxygen.nl/download.html
   
   # 安装 Python 包
   pip install jinja2 pygments
   ```

2. **生成文档**
   ```bash
   cmake -S documentation -B build/doc
   cmake --build build/doc --target GenerateDocs
   ```

3. **部署生成的文档**
   - 文档会生成在 `build/doc/doxygen/html/`
   - 将整个 `html` 目录的内容部署到 GitHub Pages 或其他服务

### 方法5: 本地服务器（开发测试）

使用Python快速启动本地服务器：

```bash
# Python 3
cd web
python -m http.server 8000

# 或者使用 Node.js
npx http-server web -p 8000
```

然后访问 `http://localhost:8000`

## 📝 最佳实践

1. **版本控制**
   - 将 `web/` 目录添加到 Git 仓库
   - 使用 `.gitignore` 排除构建产物

2. **自动化部署**
   - 使用 GitHub Actions、Netlify 或 Vercel 的自动部署功能
   - 每次推送到 main 分支自动更新网站

3. **自定义域名**
   - 大多数服务都支持自定义域名
   - 配置 HTTPS（通常自动提供）

4. **性能优化**
   - 压缩 HTML/CSS/JS
   - 使用 CDN 加速
   - 优化图片大小

## 🔧 常见问题

**Q: 如何更新网站内容？**
A: 修改 `web/index.html` 后，推送到 Git 仓库，部署服务会自动更新。

**Q: 可以部署多个页面吗？**
A: 可以，在 `web/` 目录下添加更多 HTML 文件即可。

**Q: 如何添加样式和脚本？**
A: 可以创建 `web/css/` 和 `web/js/` 目录，在 HTML 中引用。

**Q: 需要配置Web服务器吗？**
A: 对于纯静态网站，大多数服务都不需要额外配置。如果使用 Nginx 等，需要配置路由规则。

## 📚 相关资源

- [GitHub Pages 文档](https://pages.github.com/)
- [Netlify 文档](https://docs.netlify.com/)
- [Vercel 文档](https://vercel.com/docs)
- [Doxygen 文档](https://www.doxygen.nl/manual/index.html)

