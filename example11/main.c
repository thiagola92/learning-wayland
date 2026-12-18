#include "shm_util.c"

// After installing "wayland-protocols-devel", I got the "xdg-shell.xml" file in:
// 		/usr/share/wayland-protocols/stable/xdg-shell/xdg-shell.xml
// Then I compile the code and header:
// 		wayland-scanner private-code xdg-shell.xml xdg-shell-protocol.c
// 		wayland-scanner client-header xdg-shell.xml xdg-shell-client-protocol.h
#include "xdg-shell-client-protocol.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <wayland-client-core.h>
#include <wayland-client.h>
#include <wayland-util.h>

struct application {
	struct wl_display* display;
	struct wl_registry* registry;
	struct wl_compositor* compositor;
	struct wl_surface* surface;
	struct wl_shm* shared_memory;
	struct wl_shm_pool* shared_memory_pool;
	struct wl_buffer* buffer;

	// A window can be either "toplevel" or "popup",
	// but both depends on the minimum of a window
	// (drag, resize, maximized, etc).
	struct xdg_wm_base* window_manager_base;
};

void on_global_registry(
	void* data, struct wl_registry* registry, uint32_t name, const char* interface, uint32_t version
) {
	struct application* app = data;

	if (strcmp(interface, wl_compositor_interface.name) == 0) {
		app->compositor = wl_registry_bind(registry, name, &wl_compositor_interface, version);
	} else if (strcmp(interface, wl_shm_interface.name) == 0) {
		app->shared_memory = wl_registry_bind(registry, name, &wl_shm_interface, version);
	} else if (strcmp(interface, xdg_wm_base_interface.name) == 0) {
		// Add another "if" condition to get window manager base.
		app->window_manager_base = wl_registry_bind(registry, name, &xdg_wm_base_interface, version);
	}

	printf("on_global_registry:\n\tinterface: %s\n\tversion: %d\n\tname: %d\n", interface, version, name);
}

void on_global_registry_remove(void* data, struct wl_registry* registry, uint32_t name) {
	printf("on_global_registry_remove\n");
}

// We need to respond to pings so the server knows that we are not in a deadlock.
void on_ping(void* data, struct xdg_wm_base* window_manager_base, uint32_t serial) {
	printf("on_ping\n");
	xdg_wm_base_pong(window_manager_base, serial);
}

int main(void) {
	struct application app = {};

	app.display = wl_display_connect(NULL);
	app.registry = wl_display_get_registry(app.display);

	struct wl_registry_listener registry_listener = {
		.global = on_global_registry,
		.global_remove = on_global_registry_remove,
	};

	wl_registry_add_listener(app.registry, &registry_listener, &app);
	wl_display_dispatch(app.display);
	wl_display_roundtrip(app.display);

	// Create listener for window manager.
	struct xdg_wm_base_listener window_manager_base_listener = {
		.ping = on_ping,
	};

	// Attach listener to window manager.
	xdg_wm_base_add_listener(app.window_manager_base, &window_manager_base_listener, &app);
	
	app.surface = wl_compositor_create_surface(app.compositor);

	int width = 1920;
	int height = 1080;
	int stride = width * 4;
	int pool_size = height * stride * 2;
	int fd = allocate_shm_file(pool_size);
	uint8_t* pool_data = mmap(NULL, pool_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	app.shared_memory_pool = wl_shm_create_pool(app.shared_memory, fd, pool_size);

	int index = 0;
	int offset = height * stride * index;
	app.buffer = wl_shm_pool_create_buffer(app.shared_memory_pool, offset, width, height, stride, WL_SHM_FORMAT_XRGB8888);

	uint32_t* pixels = (uint32_t*)&pool_data[offset];
	memset(pixels, 255, width * height * 4);

	wl_surface_attach(app.surface, app.buffer, 0, 0);
	wl_surface_damage(app.surface, 0, 0, UINT32_MAX, UINT32_MAX);
	wl_surface_commit(app.surface);

	while (wl_display_dispatch(app.display)) {
		// Loop.
	}

	wl_display_disconnect(app.display);

	return 0;
}
