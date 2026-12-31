// SPDX-License-Identifier: GPL-3.0-or-later

import QtQuick

WheelHandler {
    id: kineticWheel

    required property Flickable view
    // The native WheelHandler.orientation decides which axis Qt delivers at
    // all: a vertical handler never sees x-only wheel events, and a
    // horizontal one never sees y-only events. (Shadowing this property with
    // a QML one used to leave the C++ filter on Vertical, so horizontal
    // momentum silently never ran.) Shift+wheel is a y-axis event that must
    // scroll sideways, so the vertical handler drives the horizontal engine
    // itself via start(steps, true).
    readonly property bool horizontal: orientation === Qt.Horizontal
    // The axis the active momentum run drives; Shift+wheel flips it on a
    // vertical handler.
    property bool drivingHorizontally: horizontal
    property real velocity: 0
    property real maximumVelocity: 9000
    // Wheel notches scroll as Chrome on Linux does (cc's
    // ScrollOffsetAnimationCurve): 120 px per notch, eased in and out over
    // 0.2 s for a notch, falling to 0.1 s for 480 px or more. A notch that
    // arrives mid-glide extends the destination and continues from the
    // current speed instead of starting from rest. Keeping a destination
    // also preserves small high-resolution wheel steps.
    property real wheelStep: 120
    property real wheelDuration: 0.2
    property bool wheelAnimating: false
    property real wheelTarget: 0
    property real wheelStart: 0
    property real wheelStartVelocity: 0
    property real wheelElapsed: 0
    // Trackpad fling deceleration, as Chrome's physics-based fling on Linux.
    property real deceleration: 2300
    property bool pixelSmoothing: false
    property real pixelTarget: 0
    property double lastPixelEventTime: 0
    property real pixelVelocity: 0
    readonly property bool activeScrolling: wheelAnimating || pixelSmoothing || momentumAnimation.running || pixelGestureEndTimer.running

    target: null
    acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad

    function minimumContent() {
        if (!view)
            return 0;
        return drivingHorizontally
            ? view.originX - view.leftMargin
            : view.originY - view.topMargin;
    }

    function maximumContent() {
        if (!view)
            return 0;
        return drivingHorizontally
            ? Math.max(minimumContent(), view.originX + view.contentWidth - view.width + view.rightMargin)
            : Math.max(minimumContent(), view.originY + view.contentHeight - view.height + view.bottomMargin);
    }

    function currentContent() {
        if (!view)
            return 0;
        return drivingHorizontally ? view.contentX : view.contentY;
    }

    // Scale glide distance gracefully with scrollable content height/width:
    // short lists settle crisply, long libraries glide further.
    function contentScale() {
        const span = Math.max(1, maximumContent() - minimumContent());
        return Math.max(0.7, Math.min(1.5, Math.sqrt(span / 2400)));
    }

    function stop() {
        velocity = 0;
        wheelAnimating = false;
        pixelSmoothing = false;
        pixelTarget = 0;
        momentumAnimation.stop();
        pixelGestureEndTimer.stop();
        lastPixelEventTime = 0;
        pixelVelocity = 0;
        // A Shift+wheel run borrows the horizontal axis; ending the run hands
        // the engine back to the handler's own orientation.
        drivingHorizontally = horizontal;
    }

    function start(steps, sideways) {
        if (!view)
            return false;
        const axis = sideways !== undefined ? sideways : horizontal;
        if (steps === 0)
            return false;
        if (axis !== drivingHorizontally)
            stop();
        drivingHorizontally = axis;
        const scale = contentScale();
        const stepPx = wheelStep * Math.max(1.0, Math.min(1.45, scale));
        const delta = -steps * stepPx;
        const current = currentContent();
        const pending = wheelAnimating ? wheelTarget - current : 0;
        // A reversal starts where the content is now, without first finishing
        // travel requested in the old direction.
        const origin = pending * delta > 0 ? wheelTarget : current;
        wheelTarget = Math.max(minimumContent(), Math.min(maximumContent(), origin + delta));
        pixelSmoothing = false;
        pixelTarget = 0;
        pixelGestureEndTimer.stop();
        lastPixelEventTime = 0;
        pixelVelocity = 0;
        if (Math.abs(wheelTarget - current) < 0.5) {
            stop();
            return false;
        }
        // Chrome's inverse-delta duration: 12 frames at 60 Hz up to 120 px,
        // 6 frames from 480 px, linear in between.
        const distance = Math.abs(wheelTarget - current);
        wheelDuration = Math.max(6, Math.min(12, 14 - distance / 60)) / 60;
        wheelStartVelocity = wheelAnimating && velocity * (wheelTarget - current) > 0 ? velocity : 0;
        wheelStart = current;
        wheelElapsed = 0;
        wheelAnimating = true;
        momentumAnimation.start();
        return true;
    }

    // A cubic from the start position and speed to the destination at rest:
    // from rest it is the ease-in-out curve; mid-glide it keeps the speed.
    function wheelCurve(t) {
        const span = wheelTarget - wheelStart;
        const v0 = wheelStartVelocity * wheelDuration;
        const t2 = t * t, t3 = t2 * t;
        return {
            position: wheelStart + v0 * (t3 - 2 * t2 + t) + span * (3 * t2 - 2 * t3),
            velocity: (v0 * (3 * t2 - 4 * t + 1) + span * (6 * t - 6 * t2)) / wheelDuration,
        };
    }

    function moveTo(position) {
        if (!view)
            return;
        const minimum = minimumContent();
        const maximum = maximumContent();
        const clamped = Math.max(minimum, Math.min(maximum, position));
        if (drivingHorizontally)
            view.contentX = clamped;
        else
            view.contentY = clamped;
    }

    function applyPixelDelta(pixelDelta, sideways, synthesizeMomentum) {
        if (!view)
            return;
        const axis = sideways !== undefined ? sideways : horizontal;
        if (axis !== drivingHorizontally)
            stop();
        drivingHorizontally = axis;
        if (pixelDelta === 0 || maximumContent() <= minimumContent())
            return;

        const now = Date.now();
        const contentDelta = -pixelDelta;
        const elapsed = lastPixelEventTime > 0 ? (now - lastPixelEventTime) / 1000 : 0;
        const current = currentContent();
        const pending = pixelSmoothing ? pixelTarget - current : 0;
        const baseTarget = pending * contentDelta > 0 ? pixelTarget : current;
        pixelTarget = Math.max(minimumContent(), Math.min(maximumContent(), baseTarget + contentDelta));
        wheelAnimating = false;
        velocity = 0;
        pixelSmoothing = true;
        momentumAnimation.start();

        // Pixel wheels already supply their distance, and OS-generated
        // momentum already contains its own deceleration. Chase pixelTarget
        // smoothly across VBlanks without synthesizing an extra fling after.
        if (synthesizeMomentum === false) {
            pixelGestureEndTimer.stop();
            lastPixelEventTime = 0;
            pixelVelocity = 0;
            return;
        }

        if (elapsed >= 0.004 && elapsed <= 0.08) {
            const instantaneousVelocity = contentDelta / elapsed;
            pixelVelocity = pixelVelocity === 0 ? instantaneousVelocity : pixelVelocity * 0.65 + instantaneousVelocity * 0.35;
        } else {
            pixelVelocity = contentDelta * 18;
        }
        const maxV = maximumVelocity * Math.min(1.25, contentScale());
        pixelVelocity = Math.max(-maxV, Math.min(maxV, pixelVelocity));
        lastPixelEventTime = now;
        pixelGestureEndTimer.restart();
    }

    function finishPixelGesture() {
        lastPixelEventTime = 0;
        const current = currentContent();
        const rem = pixelTarget - current;
        let v = pixelVelocity;
        pixelVelocity = 0;
        if (Math.abs(v) < 40) {
            if (pixelSmoothing && Math.abs(rem) >= 0.15) {
                velocity = 0;
                momentumAnimation.start();
                return;
            }
            if (pixelSmoothing)
                moveTo(pixelTarget);
            stop();
            return;
        }
        pixelSmoothing = false;
        // Fold any unconsumed sub-frame chase distance smoothly into the fling
        // speed so contentY never teleports on finger lift.
        if (rem * v > 0) {
            const effDecel = deceleration / contentScale();
            const maxV = maximumVelocity * Math.min(1.25, contentScale());
            const boosted = Math.sqrt(v * v + 2 * effDecel * Math.abs(rem));
            v = Math.sign(v) * Math.min(maxV, boosted);
        }
        velocity = v;
        momentumAnimation.start();
    }

    function advance(frameTime) {
        if (!view) {
            stop();
            return;
        }
        const dt = Math.max(0, Math.min(0.05, frameTime));
        if (wheelAnimating) {
            wheelElapsed += dt;
            const progress = Math.min(1, wheelElapsed / wheelDuration);
            const point = wheelCurve(progress);
            moveTo(point.position);
            velocity = progress === 1 ? 0 : point.velocity;
            if (progress === 1
                || (velocity < 0 && currentContent() <= minimumContent())
                || (velocity > 0 && currentContent() >= maximumContent()))
                stop();
            return;
        }
        if (dt <= 0)
            return;
        if (pixelSmoothing) {
            const current = currentContent();
            const target = Math.max(minimumContent(), Math.min(maximumContent(), pixelTarget));
            pixelTarget = target;
            const rem = target - current;
            if (Math.abs(rem) < 0.15) {
                moveTo(target);
                if (!pixelGestureEndTimer.running) {
                    pixelSmoothing = false;
                    stop();
                }
                return;
            }
            // Tight ~10 ms chase eliminates 125 Hz touchpad vs 165 Hz VBlank
            // beat judder (< 1.5 frames lag, smooth motion every VBlank).
            const alpha = 1 - Math.exp(-dt / 0.010);
            moveTo(current + rem * alpha);
            return;
        }
        const minimum = minimumContent();
        const maximum = maximumContent();
        const next = Math.max(minimum, Math.min(maximum, currentContent() + velocity * dt));
        const hitBoundary = next === currentContent() && ((velocity < 0 && next <= minimum) || (velocity > 0 && next >= maximum));
        moveTo(next);

        const effDecel = deceleration / contentScale();
        const nextSpeed = Math.max(0, Math.abs(velocity) - effDecel * dt);
        velocity = Math.sign(velocity) * nextSpeed;
        if (hitBoundary || nextSpeed < 1)
            stop();
    }

    onWheel: event => {
        if (horizontal)
            handleHorizontalWheel(event);
        else
            handleVerticalWheel(event);
    }

    function isTouchpadEvent(event) {
        return !!(event.device && event.device.type === PointerDevice.TouchPad);
    }

    function isEndGesture(event) {
        return event.isEndEvent === true || event.phase === Qt.ScrollEnd;
    }

    function needsPixelMomentum(event) {
        return isTouchpadEvent(event) && event.phase !== Qt.ScrollMomentum;
    }

    function handleVerticalWheel(event) {
        if (!view) {
            event.accepted = false;
            return;
        }
        const isEnd = isEndGesture(event);
        const isTouchpad = isTouchpadEvent(event);
        const pixY = event.pixelDelta.y !== 0 ? event.pixelDelta.y
            : (isTouchpad && event.angleDelta.y !== 0 ? event.angleDelta.y / 8 : 0);

        // Shift turns the wheel sideways. The event stays on the y axis, so
        // this vertical handler is the only one Qt offers it to; drive the
        // horizontal engine from here.
        if (event.modifiers & Qt.ShiftModifier) {
            if (pixY !== 0) {
                applyPixelDelta(pixY, true, needsPixelMomentum(event));
                if (isEnd) {
                    pixelGestureEndTimer.stop();
                    finishPixelGesture();
                }
                event.accepted = true;
                return;
            }
            if (isEnd && event.angleDelta.y === 0) {
                if (pixelVelocity !== 0 || pixelSmoothing) {
                    pixelGestureEndTimer.stop();
                    finishPixelGesture();
                }
                event.accepted = true;
                return;
            }
            let sidesteps = event.angleDelta.y / 120;
            event.accepted = sidesteps !== 0 && start(sidesteps, true);
            return;
        }

        // Precision mice and touchpads can provide pixel deltas too. Prefer
        // that distance over angleDelta regardless of the device's reported type.
        if (pixY !== 0) {
            applyPixelDelta(pixY, false, needsPixelMomentum(event));
            if (isEnd) {
                pixelGestureEndTimer.stop();
                finishPixelGesture();
            }
            event.accepted = true;
            return;
        }

        if (isEnd && event.angleDelta.y === 0) {
            if (pixelVelocity !== 0 || pixelSmoothing) {
                pixelGestureEndTimer.stop();
                finishPixelGesture();
            }
            event.accepted = true;
            return;
        }

        let steps = event.angleDelta.y / 120;
        if (steps === 0) {
            event.accepted = false;
            return;
        }

        event.accepted = start(steps);
    }

    function handleHorizontalWheel(event) {
        if (!view) {
            event.accepted = false;
            return;
        }
        const isEnd = isEndGesture(event);
        const isTouchpad = isTouchpadEvent(event);
        const pixX = event.pixelDelta.x !== 0 ? event.pixelDelta.x
            : (isTouchpad && event.angleDelta.x !== 0 ? event.angleDelta.x / 8 : 0);

        // Native horizontal wheels and trackpad swipes report on the x axis,
        // which is the only axis Qt delivers to this handler.
        if (pixX !== 0) {
            applyPixelDelta(pixX, true, needsPixelMomentum(event));
            if (isEnd) {
                pixelGestureEndTimer.stop();
                finishPixelGesture();
            }
            event.accepted = true;
            return;
        }

        if (isEnd && event.angleDelta.x === 0) {
            if (pixelVelocity !== 0 || pixelSmoothing) {
                pixelGestureEndTimer.stop();
                finishPixelGesture();
            }
            event.accepted = true;
            return;
        }

        let steps = event.angleDelta.x / 120;
        if (steps === 0) {
            event.accepted = false;
            return;
        }

        event.accepted = start(steps);
    }

    property FrameAnimation momentumAnimation: FrameAnimation {
        onTriggered: kineticWheel.advance(frameTime)
    }

    property Timer pixelGestureEndTimer: Timer {
        interval: 45
        repeat: false
        onTriggered: kineticWheel.finishPixelGesture()
    }
}
