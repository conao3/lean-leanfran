using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Diagnostics;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Runtime.Versioning;
using System.Threading;
using System.Threading.Tasks;

namespace Leanfran;

/// <summary>
/// An open file or pipe. The last <c>dec</c> closes it, and <see cref="RT.Effect"/> closes what an
/// exception leaves open. The finalizer of the stream covers a handle that a task shares.
/// </summary>
internal sealed class LeanHandle : LeanObj
{
    /// <summary>The open handles of the innermost effect of this thread.</summary>
    [ThreadStatic] internal static HashSet<LeanHandle>? Opened;

    private Stream? stream;

    internal LeanHandle(Stream stream)
    {
        this.stream = stream;
        Opened?.Add(this);
    }

    internal Stream Stream => stream ?? throw new ObjectDisposedException(nameof(LeanHandle), "the handle is closed");

    /// <summary>Closes the stream once. Lean has no way to report an error here.</summary>
    internal override void Clear()
    {
        Opened?.Remove(this);
        try
        {
            Interlocked.Exchange(ref stream, null)?.Dispose();
        }
        catch (IOException)
        {
        }
    }
}

/// <summary>The fourth field of a Lean child.</summary>
internal sealed class LeanProcess(Process process) : LeanObj
{
    internal Process Process => process;
}

internal sealed class LeanTask(Task<LeanVal> task) : LeanObj
{
    internal LeanVal Result => task.GetAwaiter().GetResult();
}

public static partial class RT
{
    /// <summary>Runs an <c>IO</c> function and closes the files that it opened if it ends with an exception.</summary>
    public static LeanVal Effect(Func<LeanVal[], LeanVal> action, LeanVal[] args)
    {
        HashSet<LeanHandle>? outer = LeanHandle.Opened;
        HashSet<LeanHandle> opened = LeanHandle.Opened = [];
        bool finished = false;
        try
        {
            LeanVal result = action(args);
            finished = true;
            return result;
        }
        finally
        {
            if (!finished)
            {
                foreach (LeanHandle handle in opened.ToArray()) handle.Clear();
            }
            LeanHandle.Opened = outer;
        }
    }

    /// <summary>The value of an <c>IO</c> result, whose error <paramref name="message"/> prints.</summary>
    /// <exception cref="LeanIOException">The action failed.</exception>
    public static LeanVal Unwrap(LeanVal result, Func<LeanVal[], LeanVal> message)
    {
        LeanVal payload = result.Ctor.Fields[0];
        return Tag(result) == 0 ? payload : throw new LeanIOException(Text(message([Inc(payload)])));
    }

    private static LeanVal Some(LeanVal x) => Ctor(1, [x]);

    // The constructors of IO.Error that Lean code matches on. The others become a userError.
    private static LeanVal Error(Exception e, string? path)
    {
        const int alreadyExists = 0, noFileOrDirectory = 11, permissionDenied = 13, inappropriateType = 15, userError = 18;
        (int tag, uint code) = e switch
        {
            FileNotFoundException or DirectoryNotFoundException or Win32Exception { NativeErrorCode: 2 } => (noFileOrDirectory, 2U),
            UnauthorizedAccessException when Directory.Exists(path) => (inappropriateType, 21U),
            UnauthorizedAccessException or Win32Exception { NativeErrorCode: 13 } => (permissionDenied, 13U),
            IOException { HResult: 17 or unchecked((int)0x80070050) } => (alreadyExists, 17U),
            _ => (userError, 0U),
        };
        if (path is null || tag == userError) return Ctor(userError, [String(path is null ? e.Message : $"{path}: {e.Message}")]);
        LeanVal name = tag == noFileOrDirectory ? String(path) : Some(String(path));
        LeanVal error = Ctor((ulong)tag, [name, String(e.Message)], 4);
        error.Ctor.Store(16, 4, new(code));
        return error;
    }

    private static LeanVal Try(Func<LeanVal> action, string? path = null)
    {
        try
        {
            return Ctor(0, [action()]);
        }
        catch (Exception e) when (e is IOException or UnauthorizedAccessException or ArgumentException or NotSupportedException
            or InvalidOperationException or Win32Exception)
        {
            return Ctor(1, [Error(e, path)]);
        }
    }

    public static LeanVal lean_io_mono_ms_now(LeanVal[] a) => new((ulong)Environment.TickCount64);
    public static LeanVal lean_io_mono_nanos_now(LeanVal[] a) => new((ulong)Stopwatch.GetElapsedTime(0).Ticks * 100);

    public static LeanVal lean_io_getenv(LeanVal[] a) =>
        Environment.GetEnvironmentVariable(Text(a[0])) is { } value ? Some(String(value)) : default;

    public static LeanVal lean_io_metadata(LeanVal[] a)
    {
        string path = Text(a[0]);
        return Try(() =>
        {
            FileSystemInfo info = Directory.Exists(path) ? new DirectoryInfo(path) : new FileInfo(path);
            info = info.ResolveLinkTarget(true) ?? info;
            if (!info.Exists) throw new FileNotFoundException(null, path);
            LeanVal result = Ctor(0, [Time(info.LastAccessTimeUtc), Time(info.LastWriteTimeUtc)], 17);
            result.Ctor.Store(16, 8, new((ulong)((info as FileInfo)?.Length ?? 0)));
            result.Ctor.Store(24, 8, new(1UL)); // .NET does not report the number of links.
            result.Ctor.Store(32, 1, new(info is FileInfo ? 1UL : 0UL));
            return result;
        }, path);
    }
    private static LeanVal Time(DateTime time)
    {
        (long seconds, long ticks) = Math.DivRem(time.Ticks - DateTime.UnixEpoch.Ticks, TimeSpan.TicksPerSecond);
        if (ticks < 0) (seconds, ticks) = (seconds - 1, ticks + TimeSpan.TicksPerSecond);
        LeanVal result = Ctor(0, [Int(seconds)], 4);
        result.Ctor.Store(8, 4, new((ulong)ticks * 100));
        return result;
    }

    private static Stream File(LeanVal handle) => ((LeanHandle)handle.Obj!).Stream;

    private static LeanVal Handle(Stream stream) => new(new LeanHandle(stream));

    public static LeanVal lean_io_prim_handle_mk(LeanVal[] a)
    {
        string path = Text(a[0]);
        // The order of IO.FS.Mode: read, write, writeNew, readWrite and append.
        (FileMode mode, FileAccess access) = a[1].Scalar switch
        {
            0 => (FileMode.Open, FileAccess.Read),
            1 => (FileMode.Create, FileAccess.Write),
            2 => (FileMode.CreateNew, FileAccess.Write),
            3 => (FileMode.Open, FileAccess.ReadWrite),
            _ => (FileMode.Append, FileAccess.Write),
        };
        return Try(() => Handle(new FileStream(path, mode, access, FileShare.ReadWrite | FileShare.Delete)), path);
    }

    /// <summary>Reads until the size or the end of the file, as <c>fread</c> does.</summary>
    private static LeanVal Read(Stream stream, ulong size)
    {
        if (size == 0) throw new ArgumentException("the size must be positive");
        LeanByteArray result = new([]);
        while ((ulong)result.Count < size)
        {
            int start = result.Count;
            int wanted = (int)Math.Min(size - (ulong)start, 1 << 16);
            int count = stream.Read(result.Extend(wanted));
            result.Truncate(start + count);
            if (count == 0) break;
        }
        return new(result);
    }
    public static LeanVal lean_io_prim_handle_read(LeanVal[] a) => Try(() => Read(File(a[0]), a[1].Scalar));

    public static LeanVal lean_io_prim_handle_get_line(LeanVal[] a) => Try(() =>
    {
        Stream stream = File(a[0]);
        List<byte> line = [];
        while (stream.ReadByte() is >= 0 and int b)
        {
            line.Add((byte)b);
            if (b == '\n') break;
        }
        return String(StrictUtf8.GetString([.. line]));
    });

    private static LeanVal Write(Stream stream, ReadOnlySpan<byte> data)
    {
        // Another handle or process can read the file next, so nothing stays in the buffer.
        stream.Write(data);
        stream.Flush();
        return default;
    }
    public static LeanVal lean_io_prim_handle_write(LeanVal[] a) => Try(() => Write(File(a[0]), ByteItems(a[1])));
    public static LeanVal lean_io_prim_handle_put_str(LeanVal[] a) => Try(() => Write(File(a[0]), Utf8(a[1])));
    public static LeanVal lean_io_prim_handle_flush(LeanVal[] a) => Try(() =>
    {
        File(a[0]).Flush();
        return default;
    });

    // The fields of IO.FS.Stream: flush, read, write, getLine, putStr and isTty.
    private static LeanVal Output(Func<Stream> open, Func<bool> redirected)
    {
        LeanVal Method(int arity, Func<LeanVal, LeanVal> body) => Closure(args => TailCall.Return(body(args[0])), arity, []);
        LeanVal Unreadable(LeanVal _) => Try(() => throw new NotSupportedException("the stream is not readable"));
        return Ctor(0, [
            Method(1, _ => Try(() => default)),
            Method(2, Unreadable),
            Method(2, data => Try(() => Write(open(), ByteItems(data)))),
            Method(1, Unreadable),
            Method(2, text => Try(() => Write(open(), Utf8(text)))),
            Method(1, _ => LeanVal.Bool(!redirected())),
        ]);
    }
    public static LeanVal lean_get_stdout(LeanVal[] a) => Output(Console.OpenStandardOutput, () => Console.IsOutputRedirected);
    public static LeanVal lean_get_stderr(LeanVal[] a) => Output(Console.OpenStandardError, () => Console.IsErrorRedirected);

    /// <summary>The program that <c>execvp</c> would run. .NET would search its own directory and the current one first.</summary>
    [UnsupportedOSPlatform("windows")]
    private static string Program(string command, string? directory, string? path)
    {
        const UnixFileMode executable = UnixFileMode.UserExecute | UnixFileMode.GroupExecute | UnixFileMode.OtherExecute;
        bool denied = false;
        string[] folders = command.Contains('/') ? ["."] : (path ?? "/usr/bin:/bin").Split(':');
        foreach (string folder in folders)
        {
            string file = Path.GetFullPath(Path.Combine(folder, command), Path.GetFullPath(directory ?? "."));
            if (System.IO.File.Exists(file) && (System.IO.File.GetUnixFileMode(file) & executable) != 0) return file;
            denied |= Path.Exists(file);
        }
        throw denied ? new Win32Exception(13) : new FileNotFoundException($"no program '{command}' in PATH", command);
    }

    // The fields of SpawnArgs: the three streams, cmd, args, cwd and env, then the scalars inheritEnv and setsid.
    public static LeanVal lean_io_process_spawn(LeanVal[] a)
    {
        LeanCtor config = a[0].Ctor;
        string command = Text(config.Fields[1]);
        string? directory = config.Fields[3].Obj is LeanCtor some ? Text(some.Fields[0]) : null;
        if (directory is not null && !Directory.Exists(directory)) return Ctor(1, [Error(new DirectoryNotFoundException(), directory)]);
        return Try(() =>
        {
            if (config.Load(41, 1).Scalar != 0) throw new NotSupportedException("setsid is not supported");
            // The order of Stdio: piped, inherit and null.
            ulong[] modes = [.. Enumerable.Range(0, 3).Select(i => config.Fields[0].Ctor.Load(i, 1).Scalar)];
            ProcessStartInfo info = new(command)
            {
                WorkingDirectory = directory ?? "",
                RedirectStandardInput = modes[0] != 1,
                RedirectStandardOutput = modes[1] != 1,
                RedirectStandardError = modes[2] != 1,
            };
            foreach (LeanVal argument in Items(config.Fields[2])) info.ArgumentList.Add(Text(argument));
            if (config.Load(40, 1).Scalar == 0) info.Environment.Clear();
            foreach (LeanVal pair in Items(config.Fields[4]))
            {
                string name = Text(pair.Ctor.Fields[0]);
                if (name.Length == 0 || name.Contains('=')) continue; // It would set another variable or none.
                if (pair.Ctor.Fields[1].Obj is LeanCtor value) info.Environment[name] = Text(value.Fields[0]);
                else info.Environment.Remove(name);
            }
            if (!OperatingSystem.IsWindows()) info.FileName = Program(command, directory, info.Environment.TryGetValue("PATH", out string? path) ? path : null);
            Process process = Process.Start(info)!;
            return Ctor(0, [
                Pipe(modes[0], () => process.StandardInput.BaseStream, stream => stream.Dispose()),
                Pipe(modes[1], () => process.StandardOutput.BaseStream, Drain),
                Pipe(modes[2], () => process.StandardError.BaseStream, Drain),
                new(new LeanProcess(process)),
            ]);
        }, command);
    }

    // .NET cannot connect a child to the null device, so the parent plays its part.
    private static LeanVal Pipe(ulong mode, Func<Stream> stream, Action<Stream> discard)
    {
        if (mode == 0) return Handle(stream());
        if (mode == 2) discard(stream());
        return default;
    }
    private static void Drain(Stream stream) => stream.CopyToAsync(Stream.Null);

    private static Process Child(LeanVal child) => ((LeanProcess)child.Ctor.Fields[3].Obj!).Process;

    /// <summary>The exit code, or 128 plus the number of the signal.</summary>
    private static LeanVal Status(Process process) => new((uint)process.ExitCode);
    public static LeanVal lean_io_process_child_wait(LeanVal[] a) => Try(() =>
    {
        Process process = Child(a[^1]);
        process.WaitForExit();
        return Status(process);
    });
    public static LeanVal lean_io_process_child_try_wait(LeanVal[] a) => Try(() =>
    {
        Process process = Child(a[^1]);
        return process.HasExited ? Some(Status(process)) : default;
    });

    /// <summary>Sends SIGKILL, or SIGTERM without <c>force</c>. Windows has only the first. A child that has exited is left alone.</summary>
    public static LeanVal lean_io_process_child_kill(LeanVal[] a) => Try(() =>
    {
        const int noSuchProcess = 3, terminate = 15;
        Process process = Child(a[^2]);
        if (process.HasExited) return default;
        if (a[^1].Scalar != 0 || OperatingSystem.IsWindows()) process.Kill();
        else if (SendSignal(process.Id, terminate) != 0 && Marshal.GetLastPInvokeError() is var error and not noSuchProcess) throw new Win32Exception(error);
        return default;
    });

    [DllImport("libc", EntryPoint = "kill", SetLastError = true), DefaultDllImportSearchPaths(DllImportSearchPath.SafeDirectories)]
    [UnsupportedOSPlatform("windows")]
    private static extern int SendSignal(int process, int signal);

    public static LeanVal lean_io_process_child_pid(LeanVal[] a) => new((uint)Child(a[^1]).Id);
    public static LeanVal lean_io_process_child_take_stdin(LeanVal[] a) => Try(() =>
    {
        LeanCtor child = a[^1].Ctor;
        LeanVal rest = Ctor(0, [default, Inc(child.Fields[1]), Inc(child.Fields[2]), Inc(child.Fields[3])]);
        LeanVal stdin = Inc(child.Fields[0]);
        Dec(a[^1]);
        return Ctor(0, [stdin, rest]);
    });

    /// <summary>
    /// The task takes over an action whose graph has no other owner, so that it closes the handles
    /// of the action, as <c>IO.Process.output</c> needs to end the input of a child. It shares any
    /// other graph, which is persistent, like the result.
    /// </summary>
    public static LeanVal lean_io_as_task(LeanVal[] a)
    {
        LeanVal action = Unshared(a[0]) ? a[0] : Persistent(a[0]);
        return new(new LeanTask(Task.Factory.StartNew(
            () => Persistent(Effect(args => Apply(action, args), [default])),
            CancellationToken.None, TaskCreationOptions.LongRunning, TaskScheduler.Default)));
    }
    private static bool Unshared(LeanVal x)
    {
        Stack<LeanVal> pending = new([x]);
        while (pending.TryPop(out LeanVal next))
        {
            if (next.Obj is not { Rc: not 0 } o) continue;
            if (o.Rc != 1) return false;
            foreach (LeanVal child in o.Children) pending.Push(child);
        }
        return true;
    }
    public static LeanVal lean_task_pure(LeanVal[] a) => new(new LeanTask(Task.FromResult(Persistent(a[0]))));
    public static LeanVal lean_task_get_own(LeanVal[] a) => ((LeanTask)a[0].Obj!).Result;
}
