# 🐰 Rabbit Key Rebranding for Linux (KDE Plasma & Qt)

Seamlessly rebrands the **Windows / Meta** key across the Linux desktop environment to **"Rabbit"** while 100% preserving all existing shortcut functionality and hardware behavior.

---

## 🎯 What it does

1. **Shortcuts Display**:
   - In menus, tooltips, buttons, and settings, any shortcut using the Windows key displays with **`Rabbit+`** (e.g. `Rabbit+E` to open Dolphin, `Rabbit+L` to lock screen, `Rabbit+Tab` for task switcher).
2. **Key Recognition**:
   - The standalone key is recognized and labeled as **`Rabbit`**.
   - Input fields and shortcut recording dialogs (such as KDE System Settings -> Shortcuts) display **`Rabbit`** when you press the key.
3. **Application Launcher**:
   - The launcher menu is officially labeled **`Rabbit Menu`**.
4. **Bidirectional Compatibility**:
   - Shortcuts specified as either `Rabbit+<Key>` or `Meta+<Key>` are parsed interchangeably.
   - Internal storage remains standard `Meta+...` so configuration files (`kglobalshortcutsrc`, `kwinrc`) remain fully compatible.

---

## 🏗️ Architecture

- **`librabbitkey.so`**: A lightweight C++ shared library that intercepts Qt6 string translations (`QCoreApplication::translate`) and GLIBC gettext functions (`gettext`, `dgettext`, `dcgettext`).
- **User Environment**: Preloaded via `~/.config/environment.d/10-rabbit-key.conf`, `~/.config/plasma-workspace/env/rabbit_key.sh`, and `~/.bashrc`.
- **Zero Overhead**: Interception occurs during string translation lookups, ensuring sub-millisecond execution with no CPU impact.

---

## 🚀 Commands

### Run tests:
```bash
python3 /home/admin/Desktop/rabbit-key/test_rabbit.py
```

### Recompile & install for user:
```bash
cd /home/admin/Desktop/rabbit-key
make install-user
```

### Optional: Install system-wide (requires sudo):
```bash
cd /home/admin/Desktop/rabbit-key
make install-system
```
