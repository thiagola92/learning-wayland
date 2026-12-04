# learning-wayland

## install
Install Wayland client and Wayland headers file (`.h` files)  

**Ubuntu**:  
```bash
sudo apt install libwayland-client0 libwayland-dev
```

**Fedora**:  
```bash
sudo dnf install libwayland-client wayland-devel
```

## compiling

**GCC**:  
```bash
gcc -o main main.c -lwayland-client
```

**Clang**:
```bash
clang -o main main.c -lwayland-client
```

## references
- https://gaultier.github.io/blog/wayland_from_scratch.html
- https://wayland-book.com/introduction/package.html
