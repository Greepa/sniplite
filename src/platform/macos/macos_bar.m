/* Shared floating toolbar for recording and scrolling capture. */
#import "macos_platform.h"

/* A timer can see the physical button change before AppKit dispatches
 * the event. Let this window handle its own pending press or release. */
BOOL macos_queued_button(NSWindow *window, NSEventMask mask) {
    NSEvent *event = [NSApp nextEventMatchingMask:mask untilDate:nil inMode:NSDefaultRunLoopMode dequeue:NO];
    return event.window == window;
}

/* A nonactivating panel cannot rely on flagsChanged: while another app
 * has focus. Watch Option only while the pointer is over the controls. */
@implementation SnipFloatingBar {
    NSTimer *_watch;
    NSPoint _grab;
    BOOL _dragging, _option;
}

- (BOOL)isFlipped { return YES; }
- (BOOL)acceptsFirstMouse:(NSEvent *)event { (void)event; return YES; }

- (void)updateTrackingAreas {
    [super updateTrackingAreas];
    for (NSTrackingArea *area in self.trackingAreas) [self removeTrackingArea:area];
    NSTrackingAreaOptions options = NSTrackingMouseMoved | NSTrackingMouseEnteredAndExited |
                                     NSTrackingActiveAlways | NSTrackingInVisibleRect;
    [self addTrackingArea:[[NSTrackingArea alloc] initWithRect:self.bounds options:options owner:self userInfo:nil]];
}

- (NSCursor *)barCursorAt:(NSPoint)point { (void)point; return NSCursor.arrowCursor; }

- (void)stopWatching {
    [_watch invalidate];
    _watch = nil;
    _dragging = _option = NO;
    if (self.window.visible) [self barCursorAt:NSMakePoint(-1, -1)];
    [NSCursor.arrowCursor set];
}

- (void)viewWillMoveToWindow:(NSWindow *)window {
    if (!window && _watch) [self stopWatching];
    [super viewWillMoveToWindow:window];
}

- (void)hoverAt:(NSPoint)point flags:(NSEventModifierFlags)flags {
    if (_dragging) return;
    NSPoint local = [self convertPoint:point fromView:nil];
    if (!NSPointInRect(local, self.bounds)) return [self stopWatching];
    _option = (flags & NSEventModifierFlagOption) != 0;
    NSCursor *cursor = [self barCursorAt:_option ? NSMakePoint(-1, -1) : local];
    [(_option ? NSCursor.openHandCursor : cursor) set];
    if (!_watch) _watch = [NSTimer scheduledTimerWithTimeInterval:0.032 target:self
        selector:@selector(checkPointer:) userInfo:nil repeats:YES];
}

- (void)checkPointer:(NSTimer *)timer {
    (void)timer;
    NSWindow *panel = self.window;
    if (!panel.visible || panel.ignoresMouseEvents) return [self stopWatching];
    if (_dragging) {
        if (!(NSEvent.pressedMouseButtons & 1) && !macos_queued_button(panel, NSEventMaskLeftMouseUp))
            [self endBarDrag:nil];
    } else if (_option != ((NSEvent.modifierFlags & NSEventModifierFlagOption) != 0)) {
        [self hoverAt:panel.mouseLocationOutsideOfEventStream flags:NSEvent.modifierFlags];
    }
}

- (void)mouseMoved:(NSEvent *)event { [self hoverAt:event.locationInWindow flags:event.modifierFlags]; }
- (void)mouseEntered:(NSEvent *)event { [self mouseMoved:event]; }
- (void)mouseExited:(NSEvent *)event { (void)event; if (!_dragging) [self stopWatching]; }

- (void)flagsChanged:(NSEvent *)event {
    if (_watch) [self hoverAt:self.window.mouseLocationOutsideOfEventStream flags:event.modifierFlags];
    [super flagsChanged:event];
}

- (BOOL)beginBarDrag:(NSEvent *)event background:(BOOL)background {
    if (!background && !(event.modifierFlags & NSEventModifierFlagOption)) return NO;
    [self hoverAt:event.locationInWindow flags:NSEventModifierFlagOption];
    _grab = event.locationInWindow;
    _dragging = YES;
    [NSCursor.closedHandCursor set];
    return YES;
}

- (void)mouseDragged:(NSEvent *)event {
    if (!_dragging) return [self mouseMoved:event];
    NSPoint p = NSEvent.mouseLocation;
    _placed = YES;
    [self.window setFrameOrigin:NSMakePoint(p.x - _grab.x, p.y - _grab.y)];
    [NSCursor.closedHandCursor set];
}

- (BOOL)endBarDrag:(NSEvent *)event {
    if (!_dragging) return NO;
    _dragging = NO;
    NSWindow *panel = self.window;
    if (event) {
        /* A queued release may refer to the panel's previous position. */
        CGEventRef raw = event.CGEvent;
        NSPoint p = raw ? CGEventGetLocation(raw) : [panel convertPointToScreen:event.locationInWindow];
        if (raw) p.y = NSMaxY(NSScreen.screens.firstObject.frame) - p.y;
        NSPoint end = NSMakePoint(p.x - _grab.x, p.y - _grab.y);
        if (!NSEqualPoints(end, panel.frame.origin)) {
            _placed = YES;
            [panel setFrameOrigin:end];
        }
    }
    NSRect r = panel.frame;
    NSRect work = (panel.screen ?: NSScreen.mainScreen).visibleFrame;
    NSPoint pos = NSMakePoint(fmax(NSMinX(work), fmin(NSMinX(r), NSMaxX(work) - NSWidth(r))),
                              fmax(NSMinY(work), fmin(NSMinY(r), NSMaxY(work) - NSHeight(r))));
    if (!NSEqualPoints(pos, r.origin)) [panel setFrameOrigin:pos];
    [self hoverAt:panel.mouseLocationOutsideOfEventStream flags:NSEvent.modifierFlags];
    return YES;
}

@end

/* Ignore changes on other displays. Screen indices can change independently
 * of the selected display's geometry. */
bool macos_media_screen_changed(NSScreen *source, NSRect frame, CGFloat scale) {
    NSNumber *sid = source.deviceDescription[@"NSScreenNumber"];
    for (NSScreen *screen in NSScreen.screens) {
        if ([screen.deviceDescription[@"NSScreenNumber"] isEqual:sid])
            return !NSEqualRects(frame, screen.frame) || screen.backingScaleFactor != scale;
    }
    return true;
}
