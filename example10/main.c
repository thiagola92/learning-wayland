#include "shm_util.c"

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <wayland-client-core.h>
#include <wayland-client-protocol.h>
#include <wayland-client.h>
#include <wayland-util.h>

struct application {
	struct wl_display* display;
	struct wl_registry* registry;
	struct wl_compositor* compositor;
	struct wl_surface* surface;
	struct wl_shm* shared_memory;
	struct wl_shm_pool* shared_memory_pool;
	// Storage the pixels that we will be showing in the screen.
	struct wl_buffer* buffer;
};

void on_global_registry(
	void* data, struct wl_registry* registry, uint32_t name, const char* interface, uint32_t version
) {
	struct application* app = data;

	if (strcmp(interface, wl_compositor_interface.name) == 0) {
		app->compositor = wl_registry_bind(registry, name, &wl_compositor_interface, version);
	} else if (strcmp(interface, wl_shm_interface.name) == 0) {
		app->shared_memory = wl_registry_bind(registry, name, &wl_shm_interface, version);
	}

	printf("on_global_registry:\n\tinterface: %s\n\tversion: %d\n\tname: %d\n", interface, version, name);
}

void on_global_registry_remove(void* data, struct wl_registry* registry, uint32_t name) {
	printf("on_global_registry_remove\n");
}

int main(void) {
	struct application app = {};

	app.display = wl_display_connect(NULL);
	app.registry = wl_display_get_registry(app.display);

	struct wl_registry_listener listener = {
		.global = on_global_registry,
		.global_remove = on_global_registry_remove,
	};

	wl_registry_add_listener(app.registry, &listener, &app);
	wl_display_dispatch(app.display);
	wl_display_roundtrip(app.display);

	app.surface = wl_compositor_create_surface(app.compositor);

	int width = 1920;
	int height = 1080;
	int stride = width * 4;
	int pool_size = height * stride * 2;
	int fd = allocate_shm_file(pool_size);
	uint8_t* pool_data = mmap(NULL, pool_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	app.shared_memory_pool = wl_shm_create_pool(app.shared_memory, fd, pool_size);

	// Create a buffer from the pool.
	// We just want to use part of the shared memory (enough for one window).
	int index = 0;
	int offset = height * stride * index;
	app.buffer = wl_shm_pool_create_buffer(app.shared_memory_pool, offset, width, height, stride, WL_SHM_FORMAT_XRGB8888);

	// Prepare a full white image.
	uint32_t* pixels = (uint32_t*)&pool_data[offset];
	memset(pixels, 255, width * height * 4);

	// Now let's prepare our surface to be draw.
	// - Tell the surface to use this buffer to draw.
	// - Mark that the whole surface needs redraw (is damaged).
	// - Confirm changes.
	// It will not show anything in the screen because the surface still doesn't have a role...
	wl_surface_attach(app.surface, app.buffer, 0, 0);
	wl_surface_damage(app.surface, 0, 0, UINT32_MAX, UINT32_MAX);
	wl_surface_commit(app.surface);

	wl_display_disconnect(app.display);

	return 0;
}
