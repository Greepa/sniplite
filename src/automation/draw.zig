// Use the same editable annotations and undo stack as pointer input.
const std = @import("std");
const session = @import("../capture/session.zig");
const cli = @import("../core/cli.zig");
const anno = @import("../editor/annotation.zig");
const types = @import("../platform/platform.zig");

fn position(box: types.Rect, p: types.Point) ?types.Point {
    if (p.x < 0 or p.y < 0 or p.x > box.width() or p.y > box.height()) return null;
    return .{ .x = box.left + p.x, .y = box.top + p.y };
}

pub fn append(s: *session.OverlaySession, d: *const cli.Draw) bool {
    if (!s.settled(s.stream.session) or d.tool == 0 or d.tool > 11 or d.size > 128 or d.color > 0xffffff or d.fill > 1) return false;
    if (@abs(d.bend.x) > s.selection.width() or @abs(d.bend.y) > s.selection.height()) return false;
    const tool: anno.ToolKind = @fromBackingInt(@intCast(d.tool));
    const start = position(s.selection, d.start) orelse return false;
    const end = position(s.selection, d.end) orelse return false;
    const dx = @abs(end.x - start.x);
    const dy = @abs(end.y - start.y);
    const text = std.mem.sliceTo(&d.text, 0);
    if (text.len == d.text.len or !std.unicode.utf8ValidateSlice(text)) return false;
    if (text.len != 0 and tool != .text and tool != .number) return false;
    if (d.fill != 0 and tool != .ellipse and tool != .rect) return false;
    if ((d.bend.x != 0 or d.bend.y != 0) and !tool.is_segment()) return false;
    var a = anno.Annotation{
        .tool = tool,
        .start = start,
        .end = end,
        .bend = d.bend,
        .color_rgb = d.color,
        .custom_size = @intCast(d.size),
        .alpha = if (tool == .marker) s.marker_alpha else 255,
        .fill_style = if (d.fill != 0) .solid else .outline,
        .text_style = anno.TEXT_SHADOW,
        .caption_frame = tool == .number,
    };
    var committed = false;
    defer if (!committed) a.deinit(s.allocator);
    switch (tool) {
        .number, .text => {
            if (tool == .text and text.len == 0) return false;
            if (std.mem.count(u8, text, "\n") > 40) return false;
            a.text_utf8.appendSlice(s.allocator, text) catch return false;
            const disp = &s.displays.displays[@intCast(s.active_display)];
            a.measure_text(s.platform, disp.scale_factor);
            if (tool == .number) {
                a.number_at = start;
                a.number_value = s.annotations.next_number;
                a.place_caption(s.selection, s.rotation, disp);
            }
        },
        .pen, .marker => {
            a.stroke_points.ensureTotalCapacity(s.allocator, 4) catch return false;
            a.append_point(s.allocator, start);
            a.append_point(s.allocator, end);
        },
        .line, .arrow => if (dx + dy < 3) return false,
        else => if (@min(dx, dy) < 2) return false,
    }
    s.annotations.push(s.allocator, a) catch return false;
    committed = true;
    s.picked_anno = null;
    s.damage = null;
    s.dirty_canvas = true;
    s.dirty_toolbar = true;
    s.flush_layers();
    return true;
}
