const std = @import("std");

pub const Text = struct {
    bytes: []const u8,

    pub fn jsonParse(allocator: std.mem.Allocator, source: anytype, _: std.json.ParseOptions) !Text {
        return switch (try source.nextAlloc(allocator, .alloc_if_needed)) {
            inline .string, .allocated_string => |s| .{ .bytes = s },
            else => error.UnexpectedToken,
        };
    }
};

pub const Size = struct {
    bytes: u32,

    pub fn jsonParse(_: std.mem.Allocator, source: anytype, _: std.json.ParseOptions) !Size {
        return switch (try source.next()) {
            .number => |n| .{ .bytes = try std.fmt.parseInt(u32, n, 10) },
            else => error.UnexpectedToken,
        };
    }
};
