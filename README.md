# learning-wayland

## install
Install Wayland client and Wayland headers file (`.h` files)  

### Ubuntu  
```bash
sudo apt install libwayland-client0 libwayland-dev
```

### Fedora  
```bash
sudo dnf install libwayland-client wayland-devel
```

## compiling

### GCC  
```bash
gcc -o main main.c -lwayland-client
```

### Clang  
```bash
clang -o main main.c -lwayland-client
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

### trace
Set the environment variable `WAYLAND_DEBUG` to `1` to trace the wayland exchange of messages.  

## references
- https://wayland-book.com/introduction.html
- https://wayland.freedesktop.org/docs/book/Foreword.html
- https://wayland.app/protocols/
- https://github.com/bugaevc/writing-wayland-clients/blob/beyond-the-black-square/main.c
- https://gaultier.github.io/blog/wayland_from_scratch.html
- https://www.youtube.com/watch?v=9OfcqNACohw
