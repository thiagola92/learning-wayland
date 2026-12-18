# learning-wayland
> [!NOTE]
> Only in the example 14 you will, finally, see something in the screen.

## install
Install Wayland client and Wayland headers file (`.h` files)  

```bash
sudo dnf install libwayland-client wayland-devel
```

Install Wayland protocols (e.g. xdg-shell):  

```bash
sudo dnf install wayland-protocols-devel
```

## compiling
Minimum for compilation:  
```bash
clang -o main main.c -lwayland-client
```

Remember to add others files in more complex examples:  
```bash
clang -o main main.c xdg-shell-protocol.c -lwayland-client
```

## curiosities

### xml
The `wayland.xml` file is normally located at `/usr/share/wayland/wayland.xml`, the XML is used to generate C code.  

```bash
# Generate the header for the client.
wayland-scanner client-header wayland.xml protocol.h

# Generate the header for the server.
wayland-scanner server-header wayland.xml protocol.h

# Generate the "glue code" for both.
wayland-scanner private-code wayland.xml protocol.c
```

You may need to generate others files like this. For example, if you are going to use xdg-shell.  

### trace
Set the environment variable `WAYLAND_DEBUG` to `1` to trace the wayland exchange of messages.  

```bash
export WAYLAND_DEBUG=1
```

## references
- https://wayland-book.com/introduction.html
- https://wayland.freedesktop.org/docs/book/Foreword.html
- https://wayland.app/protocols/
- https://github.com/bugaevc/writing-wayland-clients/blob/beyond-the-black-square/main.c
- https://gaultier.github.io/blog/wayland_from_scratch.html
- https://www.youtube.com/watch?v=9OfcqNACohw
