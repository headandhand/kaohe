# 静态网站部署脚本
# 使用方法: .\deploy.ps1 [method]
# method: netlify, vercel, 或 local

param(
    [string]$Method = "local"
)

Write-Host "🚀 Dictionary Project - 静态网站部署工具" -ForegroundColor Cyan
Write-Host ""

switch ($Method.ToLower()) {
    "local" {
        Write-Host "📡 启动本地服务器..." -ForegroundColor Green
        Write-Host "访问地址: http://localhost:8000" -ForegroundColor Yellow
        Write-Host "按 Ctrl+C 停止服务器" -ForegroundColor Yellow
        Write-Host ""
        Set-Location web
        python -m http.server 8000
    }
    "netlify" {
        Write-Host "📦 检查 Netlify CLI..." -ForegroundColor Green
        if (!(Get-Command netlify -ErrorAction SilentlyContinue)) {
            Write-Host "❌ 未找到 Netlify CLI" -ForegroundColor Red
            Write-Host "安装命令: npm install -g netlify-cli" -ForegroundColor Yellow
            exit 1
        }
        Set-Location web
        Write-Host "🚀 部署到 Netlify..." -ForegroundColor Green
        netlify deploy --prod
    }
    "vercel" {
        Write-Host "📦 检查 Vercel CLI..." -ForegroundColor Green
        if (!(Get-Command vercel -ErrorAction SilentlyContinue)) {
            Write-Host "❌ 未找到 Vercel CLI" -ForegroundColor Red
            Write-Host "安装命令: npm install -g vercel" -ForegroundColor Yellow
            exit 1
        }
        Set-Location web
        Write-Host "🚀 部署到 Vercel..." -ForegroundColor Green
        vercel --prod
    }
    default {
        Write-Host "❌ 未知的部署方法: $Method" -ForegroundColor Red
        Write-Host ""
        Write-Host "使用方法:" -ForegroundColor Yellow
        Write-Host "  .\deploy.ps1 local    - 本地预览" -ForegroundColor White
        Write-Host "  .\deploy.ps1 netlify  - 部署到 Netlify" -ForegroundColor White
        Write-Host "  .\deploy.ps1 vercel   - 部署到 Vercel" -ForegroundColor White
        Write-Host ""
        Write-Host "更多选项请查看 DEPLOYMENT.md" -ForegroundColor Yellow
        exit 1
    }
}

