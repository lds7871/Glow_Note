# GlowNote 数据同步服务

基于 **.NET 10（ASP.NET Core 最小 Web API）** 的 GlowNote 数据同步服务器。
GlowNote 客户端在「设置 → 数据同步」中启用并通过链接测试后，**每次保存文件都会自动上传**到本服务；
也可以从设置页浏览、下载服务器上已同步的文件。

## 同步数据存储位置

所有同步数据默认保存在**本服务器项目文件夹内**的 [`synced_data/`](synced_data/) 目录中
（项目文件夹的绝对路径在构建时写入程序集元数据，因此无论从何处启动都能正确定位）。

如需改用其他目录，可选（优先级从高到低）：

1. 环境变量 `GLOWNOTE_SYNC_DATA_DIR`
2. `appsettings.json` 中的 `Sync:DataDirectory`

## 构建与运行

```bash
cd synchronization_service

# 构建
dotnet build -c Release

# 运行（默认监听 http://0.0.0.0:5000）
dotnet run -c Release
# 或
dotnet bin/Release/net10.0/glownote-sync-service.dll
```

端口可通过 `appsettings.json` 的 `Sync:Port` 或环境变量 `GLOWNOTE_SYNC_PORT` 修改。

## 接口

| 方法 | 路径 | 说明 |
| --- | --- | --- |
| GET | `/api/status` | 连接测试，返回 `{"status":"ok", ...}` |
| GET | `/api/files` | 已同步文件列表（name/size/modified，按修改时间倒序） |
| POST | `/api/files/upload?name=文件名` | 上传文件，请求体为文件原始内容（同名覆盖） |
| GET | `/api/files/download?name=文件名` | 下载文件 |

## 客户端配置

在 GlowNote「设置 → 数据同步」中：

1. 勾选「是否启用」；
2. 「链接服务器」填写服务地址（如 `http://localhost:5000`，局域网内可填其他主机的地址）；
3. 点击「测试链接」，连接成功后保存文件即自动同步；
4. 下方列表显示服务器已同步的文件，选中后可「下载」到本地。

> 注意：服务无鉴权，默认监听所有网卡（0.0.0.0），请仅在可信网络中使用；
> 如只需本机访问，可将 `builder.WebHost.UseUrls` 改为 `http://localhost:5000`。