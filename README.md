<div align="center">

<img alt="berry" src="img/berry-logo.png" width=200>

### [ A berry small console file manager ]
</div>

<hr>

**berry** is a small console file manager that has little-to-no dependencies. there are no external libraries, it only uses the raw terminal.

<div align="center">

<img alt="screenshot1" src="img/screenshot1.png" width=400>

</div>

It takes inspiration from other terminal based file managers, such as [nnn](https://github.com/jarun/nnn) & [ranger](https://github.com/ranger/ranger).

<hr>

### Building Dependencies
- ``Any C/C++ Compiler`` (gcc, clang..)
- ``Any POSIX make`` (make, gmake, bmake..)
### Optional Dependencies
- ``chafa`` for image displaying.
- ``Any text editor`` (vi, emacs, ed..)

<hr>

### Configuration
the default configuration file located at ``~/.config/berry/config``. <br>
*note:* the program does not create it by default, you will have to do it manually.

**Example:**
```
[berry.config]
chafa_enable = y 
editor = emacs
emoji_enable = y
```





