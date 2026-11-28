using System;
using System.Diagnostics;
using System.IO;
using System.Security.Cryptography;
using System.Text.RegularExpressions;
using System.Windows.Forms;

internal static class PlayZyEl
{
    private const string Mod = "zyel45playable";
    private const string Loader = "D2RLoader.exe";
    private const string LoaderHash = "93021dad48533bcfca8a95c69a0cc00cdb9008a3ce6ceba1d04c7aca71985a10";
    private const string CoreHash = "2a868d013d2e0830bd2d9e04b918b19e46a73cf726c833e70d089b948fdeb5a2";

    [STAThread]
    private static int Main(string[] args)
    {
        bool check = args.Length > 0 && args[0] == "--check-only";
        try
        {
            if ((!check && args.Length != 0) || args.Length > 2)
                throw new ArgumentException("Неизвестные аргументы запуска.");

            string root = check && args.Length == 2 ? Path.GetFullPath(args[1]) : AppDomain.CurrentDomain.BaseDirectory;
            string mod = Path.Combine(root, "mods", Mod);
            string plugins = Path.Combine(mod, "d2rloader", "plugins");
            RequireFile(Path.Combine(root, "D2R.exe"));
            RequireHash(Path.Combine(root, Loader), LoaderHash);
            RequireHash(Path.Combine(root, "D2RCore.dll"), CoreHash);
            RequireFile(Path.Combine(mod, Mod + ".mpq", "modinfo.json"));
            RequireFile(Path.Combine(plugins, "zyel-progression.dll"));
            RequireFile(Path.Combine(plugins, "zyel-content5.dll"));

            string config = File.ReadAllText(Path.Combine(root, "d2rloader", "config", "d2rloader.toml"));
            if (Setting(config, "default_mod") != "\"" + Mod + "\"" ||
                Setting(config, "enable_console") != "true" ||
                Setting(config, "allow_mod_extensions") != "true" ||
                !Regex.IsMatch(Setting(config, "launch_arguments").Trim('"'), @"(?:^|\s)-debug_mode(?:\s|$)"))
                throw new InvalidDataException("Конфигурация загрузчика не настроена для альфы Zy-El 0.11.4.");

            if (check) return 0;
            if (IsRunning("D2R") || IsRunning("D2RLoader"))
                throw new InvalidOperationException("Сначала закрой уже запущенную Diablo II.");

            using (Process process = Process.Start(new ProcessStartInfo {
                FileName = Path.Combine(root, Loader), WorkingDirectory = root, UseShellExecute = false
            }))
            {
                if (process == null) throw new InvalidOperationException("Не удалось запустить D2RLoader.");
            }
            return 0;
        }
        catch (Exception error)
        {
            if (check) Console.Error.WriteLine(error.Message);
            else MessageBox.Show(error.Message, "Zy-El — ошибка запуска", MessageBoxButtons.OK, MessageBoxIcon.Error);
            return 1;
        }
    }

    private static string Setting(string config, string key)
    {
        MatchCollection values = Regex.Matches(config, @"(?m)^[ \t]*" + key + @"[ \t]*=[ \t]*([^\r\n]+)");
        if (values.Count != 1) throw new InvalidDataException("Ожидалась одна настройка: " + key);
        return values[0].Groups[1].Value.Trim();
    }

    private static void RequireFile(string path)
    {
        if (!File.Exists(path)) throw new FileNotFoundException("Не найден файл: " + path);
    }

    private static void RequireHash(string path, string expected)
    {
        RequireFile(path);
        using (var sha = SHA256.Create())
        using (var stream = File.OpenRead(path))
        {
            string actual = BitConverter.ToString(sha.ComputeHash(stream)).Replace("-", "");
            if (!String.Equals(actual, expected, StringComparison.OrdinalIgnoreCase))
                throw new InvalidDataException("Несовместимая версия файла: " + path);
        }
    }

    private static bool IsRunning(string name)
    {
        Process[] processes = Process.GetProcessesByName(name);
        foreach (Process process in processes) process.Dispose();
        return processes.Length != 0;
    }
}
