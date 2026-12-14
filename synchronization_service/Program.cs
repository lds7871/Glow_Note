// SPDX-License-Identifier: GPL-3.0-or-later
// GlowNote 数据同步服务（.NET 10 / ASP.NET Core 最小 Web API）
//
// 接口：
//   GET  /api/status                 连接测试（GlowNote 设置页「测试链接」调用）
//   GET  /api/files                  已同步文件列表
//   POST /api/files/upload?name=xxx  上传文件（原始请求体为文件内容；保存时由 GlowNote 自动调用）
//   GET  /api/files/download?name=   下载文件
//
// 同步数据默认全部保存在本服务器项目文件夹内的 synced_data/ 目录中，
// 可用环境变量 GLOWNOTE_SYNC_DATA_DIR 或配置 Sync:DataDirectory 覆盖。

using System.Reflection;
using System.Diagnostics;
using System.Text.Json;
using Microsoft.Extensions.Logging.Console;
using Microsoft.Extensions.Logging.Abstractions;

var builder = WebApplication.CreateBuilder(args);

// ---------- 控制台日志格式 ----------
// 自定义格式器：每条日志前附加当前时间（时间文本为蓝色），其余保持默认输出结构
builder.Logging.AddConsoleFormatter<BlueTimestampFormatter, ConsoleFormatterOptions>();
builder.Logging.AddConsole(options => options.FormatterName = BlueTimestampFormatter.FormatterName);

// ---------- 同步数据目录 ----------
string dataDirectory = SyncDataDirectory.Resolve(builder.Configuration);
Directory.CreateDirectory(dataDirectory);

// ---------- 监听地址 ----------
// 端口优先级：配置 Sync:Port > 环境变量 GLOWNOTE_SYNC_PORT > 5000
string port = builder.Configuration["Sync:Port"] is { Length: > 0 } configuredPort
    ? configuredPort
    : Environment.GetEnvironmentVariable("GLOWNOTE_SYNC_PORT") is { Length: > 0 } envPort
        ? envPort
        : "5000";
builder.WebHost.UseUrls($"http://0.0.0.0:{port}");

var app = builder.Build();

app.Logger.LogInformation("GlowNote 同步服务数据目录：{DataDirectory}", dataDirectory);
app.Logger.LogInformation("GlowNote 同步服务监听端口：{Port}", port);

// 统一异常处理：返回 JSON 错误
app.UseExceptionHandler(errorApp =>
{
    errorApp.Run(async context =>
    {
        var exception = context.Features.Get<Microsoft.AspNetCore.Diagnostics.IExceptionHandlerFeature>()?.Error;
        app.Logger.LogError(exception, "未处理异常：{Method} {Path}", context.Request.Method, context.Request.Path);
        context.Response.StatusCode = StatusCodes.Status500InternalServerError;
        context.Response.ContentType = "application/json; charset=utf-8";
        await context.Response.WriteAsync(JsonSerializer.Serialize(new
        {
            status = "error",
            error = "internal server error",
        }));
    });
});

// 请求日志：每次接口调用都输出一条（方法/路径/查询串/状态码/耗时）
app.Use(async (context, next) =>
{
    var stopwatch = Stopwatch.StartNew();
    await next();
    stopwatch.Stop();
    app.Logger.LogInformation("{Method} {Path}{Query} → {StatusCode}（{Elapsed} ms）",
        context.Request.Method,
        context.Request.Path,
        context.Request.QueryString,
        context.Response.StatusCode,
        stopwatch.ElapsedMilliseconds);
});

// 连接测试
app.MapGet("/api/status", () => Results.Json(new
{
    status = "ok",
    service = "GlowNote Sync Service",
    version = Assembly.GetExecutingAssembly().GetName().Version?.ToString(3) ?? "1.0.0",
    dataDirectory,
    serverTime = DateTimeOffset.Now.ToString("O"),
}));

// 已同步文件列表（按修改时间倒序）
app.MapGet("/api/files", () =>
{
    var root = Path.GetFullPath(dataDirectory);
    var files = Directory.EnumerateFiles(root, "*", SearchOption.AllDirectories)
        // 隐藏文件（如 .gitkeep 占位符）不对外展示
        .Where(path => !Path.GetFileName(path).StartsWith('.'))
        .Select(path =>
        {
            var info = new FileInfo(path);
            return new
            {
                name = Path.GetRelativePath(root, path).Replace('\\', '/'),
                size = info.Length,
                modified = info.LastWriteTimeUtc.ToString("O"),
            };
        })
        .OrderByDescending(file => file.modified)
        .ToList();

    app.Logger.LogInformation("获取文件列表：共 {Count} 个文件", files.Count);
    return Results.Json(new { status = "ok", count = files.Count, files });
});

// 上传文件（请求体为文件原始内容，文件名取自查询参数 name）
app.MapPost("/api/files/upload", async (HttpRequest request, string? name, CancellationToken cancellationToken) =>
{
    if (string.IsNullOrWhiteSpace(name))
    {
        app.Logger.LogWarning("数据更新被拒绝：缺少文件名（查询参数 name）");
        return Results.BadRequest(new { status = "error", error = "missing file name (query parameter 'name')" });
    }

    string fileName = Path.GetFileName(name.Trim());
    string? target = ResolveSafeTarget(dataDirectory, fileName);
    if (target is null)
    {
        app.Logger.LogWarning("数据更新被拒绝：文件名无效（name={Name}）", name);
        return Results.BadRequest(new { status = "error", error = "invalid file name" });
    }

    app.Logger.LogInformation("数据更新：正在写入 {Target}", target);
    await using (var fileStream = new FileStream(target, FileMode.Create, FileAccess.Write, FileShare.None))
    {
        await request.Body.CopyToAsync(fileStream, cancellationToken);
    }

    var saved = new FileInfo(target);
    app.Logger.LogInformation("数据更新：已保存 {Name}（{Size} 字节）", fileName, saved.Length);
    return Results.Json(new
    {
        status = "ok",
        name = fileName,
        size = saved.Length,
        modified = saved.LastWriteTimeUtc.ToString("O"),
    });
});

// 下载文件
app.MapGet("/api/files/download", (string? name) =>
{
    if (string.IsNullOrWhiteSpace(name))
    {
        app.Logger.LogWarning("下载被拒绝：缺少文件名（查询参数 name）");
        return Results.BadRequest(new { status = "error", error = "missing file name (query parameter 'name')" });
    }

    string fileName = Path.GetFileName(name.Trim());
    string? target = ResolveSafeTarget(dataDirectory, fileName);
    if (target is null || !File.Exists(target))
    {
        app.Logger.LogWarning("下载失败：文件不存在（name={Name}）", name);
        return Results.NotFound(new { status = "error", error = "file not found" });
    }

    app.Logger.LogInformation("下载文件：{Name}", fileName);
    return Results.File(target, "application/octet-stream", fileName);
});

app.Run();

// ---------- 辅助函数 ----------

// 把文件名安全地解析到数据目录内；越界或文件名非法时返回 null
static string? ResolveSafeTarget(string dataDirectory, string fileName)
{
    if (string.IsNullOrEmpty(fileName) || fileName is "." or "..")
    {
        return null;
    }

    var root = Path.GetFullPath(dataDirectory);
    var full = Path.GetFullPath(Path.Combine(root, fileName));
    return full.StartsWith(root + Path.DirectorySeparatorChar, StringComparison.Ordinal) ? full : null;
}

// 同步数据目录解析：
// 1. 环境变量 GLOWNOTE_SYNC_DATA_DIR（绝对/相对路径）
// 2. 配置 Sync:DataDirectory（绝对/相对路径）
// 3. 默认：服务器项目文件夹内的 synced_data/（项目文件夹路径在构建时写入程序集元数据）
static class SyncDataDirectory
{
    public static string Resolve(IConfiguration configuration)
    {
        var fromEnv = Environment.GetEnvironmentVariable("GLOWNOTE_SYNC_DATA_DIR");
        if (!string.IsNullOrWhiteSpace(fromEnv))
        {
            return Path.GetFullPath(fromEnv);
        }

        var fromConfig = configuration["Sync:DataDirectory"];
        if (!string.IsNullOrWhiteSpace(fromConfig))
        {
            return Path.GetFullPath(fromConfig);
        }

        return Path.Combine(GetProjectDirectory(), "synced_data");
    }

    static string GetProjectDirectory()
    {
        var baked = typeof(Program).Assembly.GetCustomAttributes()
            .OfType<AssemblyMetadataAttribute>()
            .FirstOrDefault(attribute => attribute.Key == "ProjectDirectory")?.Value;

        if (!string.IsNullOrWhiteSpace(baked) && Directory.Exists(baked))
        {
            return baked!;
        }

        // 兜底：从输出目录向上查找包含 *.csproj 的项目文件夹
        var directory = new DirectoryInfo(AppContext.BaseDirectory);
        for (var i = 0; i < 8 && directory is not null; i++, directory = directory.Parent)
        {
            if (directory.EnumerateFiles("*.csproj").Any())
            {
                return directory.FullName;
            }
        }

        return AppContext.BaseDirectory;
    }
}

// 自定义控制台格式器：在默认两行结构（级别: 分类[事件ID] / 缩进消息）基础上，
// 每条日志开头附加当前时间；输出为终端且未设置 NO_COLOR 时时间文本为蓝色。
internal sealed class BlueTimestampFormatter : ConsoleFormatter
{
    public const string FormatterName = "blue-timestamp";

    public BlueTimestampFormatter()
        : base(FormatterName)
    {
    }

    public override void Write<TState>(in LogEntry<TState> logEntry, IExternalScopeProvider? scopeProvider, TextWriter textWriter)
    {
        string? message = logEntry.Formatter is not null ? logEntry.Formatter(logEntry.State, logEntry.Exception) : null;
        if (message is null && logEntry.Exception is null)
        {
            return;
        }

        // 输出被重定向（如管道/日志文件）时不着色，避免转义码混入数据；
        // 终端下始终着色（用户明确要求时间显示为蓝色，故不理会 NO_COLOR 约定）
        bool useColor = !Console.IsOutputRedirected;

        string timestamp = DateTimeOffset.Now.ToString("yyyy-MM-dd HH:mm:ss.fff");
        if (useColor)
        {
            // 94 = 亮蓝（暗色终端下比标准蓝 34 更易读）；如需标准蓝改为 34 即可
            timestamp = $"\x1b[94m{timestamp}\x1b[0m";
        }

        string level = logEntry.LogLevel switch
        {
            LogLevel.Trace => "trce",
            LogLevel.Debug => "dbug",
            LogLevel.Information => "info",
            LogLevel.Warning => "warn",
            LogLevel.Error => "fail",
            LogLevel.Critical => "crit",
            _ => "none",
        };

        textWriter.Write(timestamp);
        textWriter.Write(" ");
        textWriter.Write(level);
        textWriter.Write(": ");
        textWriter.Write(logEntry.Category);
        textWriter.Write("[");
        textWriter.Write(logEntry.EventId);
        textWriter.Write("]");
        textWriter.WriteLine();

        textWriter.Write("      ");
        textWriter.WriteLine(message);

        if (logEntry.Exception is not null)
        {
            textWriter.WriteLine(logEntry.Exception.ToString());
        }
    }
}
