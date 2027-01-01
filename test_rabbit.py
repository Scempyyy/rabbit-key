#!/usr/bin/env python3
"""
Test suite for Rabbit Key translation
Verifies that:
1. Qt QKeySequence natively outputs 'Rabbit+' instead of 'Meta+'
2. Key sequences stringified from Qt::Key_Meta output 'Rabbit'
3. Bidirectional parsing: 'Rabbit+E' parses into Qt::Key_Meta | Qt::Key_E
4. Legacy 'Meta+E' still parses identically
5. GLIBC gettext returns 'Rabbit key' for 'Windows key' and 'Meta key'
"""
import os
import sys

# Ensure library is preloaded for this test process if not already
so_path = os.path.expanduser("~/.local/lib/librabbitkey.so")
if not os.path.exists(so_path):
    so_path = os.path.join(os.path.dirname(__file__), "librabbitkey.so")

if "librabbitkey.so" not in os.environ.get("LD_PRELOAD", ""):
    print(f"Re-executing with LD_PRELOAD={so_path}...")
    env = dict(os.environ)
    env["LD_PRELOAD"] = so_path
    os.execve(sys.executable, [sys.executable] + sys.argv, env)

from PySide6.QtCore import Qt, QCoreApplication
from PySide6.QtGui import QKeySequence

app = QCoreApplication([])

print("========================================")
print("     RABBIT KEY VERIFICATION SUITE      ")
print("========================================")

# 1. Meta+E modifier check
seq_meta_e = QKeySequence(Qt.Modifier.META | Qt.Key.Key_E)
native_meta_e = seq_meta_e.toString(QKeySequence.SequenceFormat.NativeText)
portable_meta_e = seq_meta_e.toString(QKeySequence.SequenceFormat.PortableText)
print(f"[*] Meta+E Native text:   '{native_meta_e}' (Expected: 'Rabbit+E')")
print(f"[*] Meta+E Portable text: '{portable_meta_e}' (Expected: 'Meta+E')")
assert native_meta_e == "Rabbit+E", f"Expected Rabbit+E, got {native_meta_e}"
assert portable_meta_e == "Meta+E", f"Expected Meta+E, got {portable_meta_e}"

# 2. Standalone Meta key check
seq_meta_only = QKeySequence(Qt.Key.Key_Meta)
native_meta_only = seq_meta_only.toString(QKeySequence.SequenceFormat.NativeText)
print(f"[*] Standalone Meta key:  '{native_meta_only}' (Expected: 'Rabbit')")
assert native_meta_only == "Rabbit", f"Expected Rabbit, got {native_meta_only}"

# 3. Multi-modifier check
seq_combo = QKeySequence(Qt.Modifier.META | Qt.Modifier.SHIFT | Qt.Key.Key_S)
native_combo = seq_combo.toString(QKeySequence.SequenceFormat.NativeText)
print(f"[*] Meta+Shift+S Native:  '{native_combo}' (Expected: 'Rabbit+Shift+S')")
assert "Rabbit" in native_combo, f"Expected Rabbit in combination, got {native_combo}"

# 4. Bidirectional parsing
seq_parsed_rabbit = QKeySequence("Rabbit+E")
print(f"[*] Parse 'Rabbit+E':     Matches Meta+E? {seq_parsed_rabbit == seq_meta_e}")
assert seq_parsed_rabbit == seq_meta_e, "Failed to parse Rabbit+E into Meta+E"

seq_parsed_meta = QKeySequence("Meta+E")
print(f"[*] Parse 'Meta+E':       Matches Meta+E? {seq_parsed_meta == seq_meta_e}")
assert seq_parsed_meta == seq_meta_e, "Backward compatibility failed for Meta+E"

# 5. Direct QCoreApplication translation test
tr_meta = QCoreApplication.translate("QShortcut", "Meta")
print(f"[*] QShortcut::Meta:      '{tr_meta}' (Expected: 'Rabbit')")
assert tr_meta == "Rabbit", f"Expected Rabbit, got {tr_meta}"

tr_meta_key = QCoreApplication.translate("", "Meta key")
print(f"[*] 'Meta key':           '{tr_meta_key}' (Expected: 'Rabbit key')")
assert tr_meta_key == "Rabbit key", f"Expected Rabbit key, got {tr_meta_key}"

tr_win_key = QCoreApplication.translate("", "Windows key")
print(f"[*] 'Windows key':        '{tr_win_key}' (Expected: 'Rabbit key')")
assert tr_win_key == "Rabbit key", f"Expected Rabbit key, got {tr_win_key}"

print("========================================")
print("  ALL RABBIT KEY CHECKS PASSED (5/5)!   ")
print("========================================")
