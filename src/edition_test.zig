const std = @import("std");
const config = @import("core/config.zig");
const ini = @import("core/ini.zig");
const features = @import("features");
const expect = std.testing.expect;
const equal = std.testing.expectEqualStrings;

test "installer selects the stable release asset for its own platform" {
    if (!features.update) return;
    const update = @import("core/update.zig");
    const windows = "sniplite_win_setup_amd64.exe";
    const mac = "sniplite-macOS-arm64.dmg";
    const digest = "sha256:abababababababababababababababababababababababababababababababab";
    const setup = "{\"name\":\"" ++ windows ++ "\",\"size\":440000,\"digest\":\"" ++ digest ++ "\"}";
    const dmg = "{\"name\":\"" ++ mac ++ "\",\"size\":900000,\"digest\":\"" ++ digest ++ "\"}";
    const release = "{\"tag_name\":\"v2.1\",\"draft\":false,\"prerelease\":false,\"assets\":[";
    const data = release ++ dmg ++ "," ++ setup ++ "]}";
    var sha: [32]u8 = undefined;
    try expect(update.asset(data, "v2.1", windows, &sha) == 440000);
    try expect(std.mem.allEqual(u8, &sha, 0xab));
    try expect(update.asset(data, "v2.1", mac, &sha) == 900000);
    try expect(update.asset(data, "v2.0", windows, &sha) == 0);
    try expect(update.asset(release ++ dmg ++ "]}", "v2.1", windows, &sha) == 0);
    try expect(update.asset(release ++ setup ++ "," ++ setup ++ "]}", "v2.1", windows, &sha) == 0);
}

test "1.x preferences and unrecognized data survive a save in every edition" {
    const legacy = "\xef\xbb\xbf[sniplite]\r\n" ++
        "theme=dark\r\nlang=zh-CN\r\ntray=0\r\nauto_update=1\r\n" ++
        "capture=gdi\r\ndetect=elements\r\nblock_fullscreen=1\r\nblock_apps=app.exe|other.exe\r\n" ++
        "quick_dir=C:\\截图\\Archive\r\npin_text=0\r\ntool_shape=ellipse\r\n" ++
        "hotkey=F2\r\npin_hotkey=Alt+F3\r\nwindow_hotkey=F7\r\nlong_hotkey=F8\r\n" ++
        "record_hotkey=Ctrl+F9\r\nrec_format=gif\r\nrec_audio=mic\r\nrec_fps=30\r\n" ++
        "ocr_hotkey=F6\r\nocr_copy_hotkey=Shift+F6\r\n" ++
        "unknown_key=leave alone\r\n[other]\r\ntray=0\r\n";
    var cfg = config.Config{};
    try expect(ini.valid(legacy));
    ini.parse(&cfg, legacy);
    try expect(cfg.language == .zh_cn and cfg.theme == .dark and !cfg.show_tray_icon);
    try expect(cfg.capture_gdi and cfg.detect_mode == .elements and cfg.yield_hotkey_fullscreen);
    try expect(!cfg.pin_text_enabled and cfg.shape_tool == 2);
    try equal("C:\\截图\\Archive", cfg.save_dir[0..cfg.save_dir_len]);
    try equal("app.exe|other.exe", std.mem.sliceTo(&cfg.block_apps, 0));
    try equal("F2", cfg.effective_key(null, @backingInt(config.HotkeySlot.capture)));
    try equal("Alt+F3", cfg.effective_key(null, @backingInt(config.HotkeySlot.pin)));
    try equal("F7", cfg.effective_key(null, @backingInt(config.HotkeySlot.save_window)));
    try equal("F8", cfg.effective_key(null, @backingInt(config.HotkeySlot.long_shot)));
    try expect(cfg.auto_update == features.update);

    const initial = cfg;
    cfg.show_tray_icon = true;
    var bytes: [8192]u8 = undefined;
    const output = try ini.merge(&cfg, &initial, legacy, &bytes);
    var expected: [legacy.len]u8 = legacy.*;
    expected[(std.mem.indexOf(u8, legacy, "tray=0") orelse unreachable) + 5] = '1';
    try equal(&expected, output);
}

test "unavailable components have no settings, editor bindings or global hotkeys" {
    const cfg = config.Config{};
    var bytes: [8192]u8 = undefined;
    const output = try ini.format(&cfg, &bytes);
    try expect(std.mem.indexOf(u8, output, "record_hotkey=") == null);
    try expect((std.mem.indexOf(u8, output, "auto_update=") != null) == features.update);
    try expect(!config.page_available(3));
    try expect(!config.page_available(5));
    try expect(config.page_available(8) == features.update);
}

test "CLI rejects unavailable components and incomplete coordinates" {
    const cli = @import("core/cli.zig");
    var req: cli.Request = undefined;
    const Args = []const [*:0]const u8;
    try expect(!cli.parse(false, @as(Args, &.{ "sniplite", "record", "start", "--rect", "-12,0,80,90" }), &req));
    try expect(cli.parse(false, @as(Args, &.{ "sniplite", "update" }), &req) == features.update);
    try expect(!cli.parse(false, @as(Args, &.{ "sniplite", "select", "0,0,100,0" }), &req));
    try expect(!cli.parse(false, @as(Args, &.{ "sniplite", "draw", "arrow", "10,30,24" }), &req));
    try expect(!cli.parse(false, @as(Args, &.{ "sniplite", "draw", "rect", "10,30,24,50", "--bend", "-4,7" }), &req));
    for ([_][*:0]const u8{ "line", "arrow" }) |tool| {
        try expect(cli.parse(false, @as(Args, &.{ "sniplite", "draw", tool, "10,30,24,50", "--bend", "-4,7" }), &req));
        try expect(req.draw.bend.x == -4 and req.draw.bend.y == 7);
    }
}

