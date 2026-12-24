//! The JSON objects that the compiler and this program exchange.
const std = @import("std");
const Allocator = std.mem.Allocator;
pub const Value = std.json.Value;

pub const Object = struct {
    gpa: Allocator,
    map: std.json.ObjectMap = .empty,

    pub fn init(gpa: Allocator) Object {
        return .{ .gpa = gpa };
    }

    pub fn put(self: *Object, key: []const u8, item: Value) Allocator.Error!void {
        try self.map.put(self.gpa, key, item);
    }

    pub fn putString(self: *Object, key: []const u8, text: []const u8) Allocator.Error!void {
        try self.put(key, .{ .string = text });
    }

    pub fn putInt(self: *Object, key: []const u8, number: usize) Allocator.Error!void {
        try self.put(key, .{ .integer = @intCast(number) });
    }

    pub fn value(self: Object) Value {
        return .{ .object = self.map };
    }
};

pub fn array(gpa: Allocator, items: []const Value) Allocator.Error!Value {
    var list: std.json.Array = .init(gpa);
    try list.appendSlice(items);
    return .{ .array = list };
}

pub fn strings(gpa: Allocator, items: []const []const u8) Allocator.Error!Value {
    var list: std.json.Array = .init(gpa);
    for (items) |item| try list.append(.{ .string = item });
    return .{ .array = list };
}

/// The field of an object, null for another value and for a missing field.
pub fn field(value: Value, key: []const u8) ?Value {
    return switch (value) {
        .object => |object| object.get(key),
        else => null,
    };
}

pub fn string(value: ?Value) ?[]const u8 {
    return switch (value orelse return null) {
        .string => |text| text,
        else => null,
    };
}
