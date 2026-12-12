/*
 * controller.js — PS4 controller + keyboard spatial navigation.
 * Standard Gamepad mapping (DualShock 4):
 *   0 Cross(select)  1 Circle(back)  2 Square  3 Triangle
 *   12 Up  13 Down  14 Left  15 Right   axes[0]/axes[1] left stick
 * Keyboard fallback: Arrow keys move, Enter/Space select, Esc/Backspace back.
 * No mouse is required. Focus is always visible via the .is-focused class.
 */
(function (global) {
  "use strict";

  var FOCUS_SELECTOR =
    "a[href], button, [tabindex], .focusable, input, select, .app-card, .nav-item, .chip";

  var focusables = [];
  var current = null;
  var backHandler = null;
  var stickCooldown = 0;
  var prevButtons = [];

  function visible(el) {
    if (!el || el.disabled) return false;
    if (el.offsetParent === null && el.getClientRects().length === 0) return false;
    var r = el.getBoundingClientRect();
    return r.width > 0 && r.height > 0;
  }

  function refresh(scopeEl) {
    var scope = scopeEl || document;
    var nodes = scope.querySelectorAll(FOCUS_SELECTOR);
    focusables = [];
    for (var i = 0; i < nodes.length; i++) {
      if (visible(nodes[i])) { focusables.push(nodes[i]); }
    }
    if (focusables.length && (!current || focusables.indexOf(current) === -1)) {
      setFocus(focusables[0]);
    }
  }

  function center(el) {
    var r = el.getBoundingClientRect();
    return { x: r.left + r.width / 2, y: r.top + r.height / 2 };
  }

  function setFocus(el) {
    if (!el) return;
    if (current && current.classList) { current.classList.remove("is-focused"); }
    current = el;
    if (current.classList) { current.classList.add("is-focused"); }
    try { current.focus({ preventScroll: false }); } catch (e) { try { current.focus(); } catch (e2) {} }
    if (current.scrollIntoView) {
      try { current.scrollIntoView({ block: "nearest", inline: "nearest" }); } catch (e3) {}
    }
  }

  // Pick the nearest focusable in a given direction using rect geometry.
  function move(dir) {
    if (!focusables.length) { refresh(); }
    if (!current) { if (focusables[0]) setFocus(focusables[0]); return; }
    var c = center(current);
    var best = null, bestScore = Infinity;
    for (var i = 0; i < focusables.length; i++) {
      var el = focusables[i];
      if (el === current) continue;
      var p = center(el);
      var dx = p.x - c.x, dy = p.y - c.y;
      var ok = false, primary = 0, secondary = 0;
      if (dir === "left")  { ok = dx < -2;  primary = -dx; secondary = Math.abs(dy); }
      if (dir === "right") { ok = dx > 2;   primary = dx;  secondary = Math.abs(dy); }
      if (dir === "up")    { ok = dy < -2;  primary = -dy; secondary = Math.abs(dx); }
      if (dir === "down")  { ok = dy > 2;   primary = dy;  secondary = Math.abs(dx); }
      if (!ok) continue;
      var score = primary + secondary * 2; // bias toward same row/column
      if (score < bestScore) { bestScore = score; best = el; }
    }
    if (best) { setFocus(best); }
  }

  function activate() {
    if (!current) return;
    if (current.click) { current.click(); }
    else {
      var ev;
      try { ev = new MouseEvent("click", { bubbles: true }); }
      catch (e) { ev = document.createEvent("MouseEvents"); ev.initEvent("click", true, true); }
      current.dispatchEvent(ev);
    }
  }

  function back() { if (backHandler) { backHandler(); } }

  // ---- Keyboard ----
  function onKey(e) {
    var k = e.key || e.keyCode;
    var handled = true;
    switch (k) {
      case "ArrowLeft": case 37: move("left"); break;
      case "ArrowRight": case 39: move("right"); break;
      case "ArrowUp": case 38: move("up"); break;
      case "ArrowDown": case 40: move("down"); break;
      case "Enter": case 13: case " ": case "Spacebar": case 32: activate(); break;
      case "Escape": case 27: case "Backspace": case 8: back(); break;
      default: handled = false;
    }
    if (handled) { e.preventDefault(); }
  }

  // ---- Gamepad ----
  function pollGamepad() {
    var pads = [];
    try { pads = navigator.getGamepads ? navigator.getGamepads() : []; } catch (e) { pads = []; }
    var gp = null;
    for (var i = 0; i < pads.length; i++) { if (pads[i]) { gp = pads[i]; break; } }
    if (gp) {
      var b = gp.buttons || [];
      function pressed(idx) { return b[idx] && (b[idx].pressed || b[idx].value > 0.5); }
      function edge(idx) {
        var now = pressed(idx);
        var was = prevButtons[idx];
        prevButtons[idx] = now;
        return now && !was;
      }
      if (edge(12)) move("up");
      if (edge(13)) move("down");
      if (edge(14)) move("left");
      if (edge(15)) move("right");
      if (edge(0)) activate();
      if (edge(1)) back();

      var ax = gp.axes || [];
      var now = Date.now();
      if (now > stickCooldown) {
        var x = ax[0] || 0, y = ax[1] || 0, T = 0.5, moved = false;
        if (x < -T) { move("left"); moved = true; }
        else if (x > T) { move("right"); moved = true; }
        else if (y < -T) { move("up"); moved = true; }
        else if (y > T) { move("down"); moved = true; }
        if (moved) { stickCooldown = now + 180; }
      }
    }
    global.requestAnimationFrame(pollGamepad);
  }

  var Controller = {
    init: function (onBack) {
      backHandler = onBack || null;
      document.addEventListener("keydown", onKey, false);
      if (global.requestAnimationFrame) { global.requestAnimationFrame(pollGamepad); }
      refresh();
    },
    refresh: refresh,
    focusFirst: function (scopeEl) { refresh(scopeEl); if (focusables[0]) setFocus(focusables[0]); },
    setFocus: setFocus,
    setBackHandler: function (fn) { backHandler = fn; }
  };

  global.Controller = Controller;
})(window);
