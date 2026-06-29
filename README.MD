# UI Animation System (Improved Version)

> A smoother, more reliable animation system for Metin2 UI windows.

---

## Overview

This UI animation system was originally released publicly a long time ago, but I decided to revisit it and improve it properly.

The primary goal was fixing the common animation issues that occur when UI windows receive rapid `Show()` / `Hide()` calls, which often result in:

* Stuck animations
* Broken scale values
* Incorrect visibility states
* Inconsistent animation behavior

The system has been reworked to properly handle animation interruptions, preserve the current animation state, and support multiple easing styles directly from Python.

---

# Features

* ✅ Fixed animation stuck issues during `Show()` / `Hide()` spam
* ✅ Smooth animation interruption handling
* ✅ Continues animations from the current scale instead of restarting
* ✅ Proper visibility synchronization
* ✅ Custom easing support from Python
* ✅ Automatic easing inversion for Hide animations
* ✅ Cleaner rendering behavior
* ✅ Compatible with existing UI scripts

---

# Improvements

### Better Show / Hide Handling

Previously, repeatedly calling:

```cpp
Show();
Hide();
Show();
Hide();
```

could leave windows in broken or partially animated states.

Now the animation resumes from the current progress, producing smooth transitions without freezing.

---

### Custom Easing Support

Each window can define its own animation style:

```python
self.AnimationType("backOut")
```

Supported examples include:

* quadraticIn
* quadraticOut
* cubicIn
* cubicOut
* backIn
* backOut
* bounceIn
* bounceOut
* elasticIn
* elasticOut

and many more.

---

### Automatic Inverted Hide Animation

Hide animations automatically use:

```cpp
tweeny::InvertEasing(m_animationType)
```

which means:

| Show        | Hide         |
| ----------- | ------------ |
| quadraticIn | quadraticOut |
| bounceIn    | bounceOut    |
| elasticIn   | elasticOut   |
| backIn      | backOut      |

This produces much more natural transitions.

---

# Python Example

```python
def LoadWindow(self):
    try:
        pyScrLoader = ui.PythonScriptLoader()
        pyScrLoader.LoadScriptFile(self, "UIScript/ExpandedTaskBar.py")
    except:
        import exception
        exception.Abort("ExpandedTaskBar.LoadWindow.LoadObject")

    self.AnimationType("backOut")
```

---

# Pro Tip

For an easy implementation, open all of your UIScript files and simply replace:

```python
"float"
```

with:

```python
"float", "animate"
```

This saves a lot of time during integration.

---

# Preview

### Animation Preview 1

![](https://metin2.download/picture/hZ2e7sP28am6xmSY5oP6iN6EjJ0VL47e/.gif)

---

### Animation Preview 2

![](https://metin2.download/picture/L649NQG5v3737zjhuraToiTQ8WIUOUTV/.gif)

---

### Animation Preview 3

![](https://metin2.download/picture/Py5DDjmjVSVcAji9YhYasvLMI8XGmm3W/.gif)

---

# Notes

* This is an improved version of an already public animation system.
* The original concept was **not created by me**.
* The animation fixes, interruption handling, easing improvements, rendering adjustments, and overall behavior improvements were implemented by me.

---

# Credits

Developed by **CONTROL**

## Discord

```text
control69
```

For more free and premium Metin2 systems, tools and resources:

🌐 https://pay2win-store.vercel.app/

🌐 https://metin2.dev/profile/32316-control/

---

Please keep the original credits if you redistribute this project.
