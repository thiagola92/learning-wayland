// File to help with shared memory (taken from wayland-book.com).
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
	// We communicate with the server through a shared memory,
	// The following is a singleton responsible to
	// create objects to interact with the shared memory.
	struct wl_shm* shared_memory;
	// This is the object that holds the memory shared between client and server.
	struct wl_shm_pool* shared_memory_pool;
};

void on_global_registry(
	void* data, struct wl_registry* registry, uint32_t name, const char* interface, uint32_t version
) {
	struct application* app = data;

	if (strcmp(interface, wl_compositor_interface.name) == 0) {
		app->compositor = wl_registry_bind(registry, name, &wl_compositor_interface, version);
	} else if (strcmp(interface, wl_shm_interface.name) == 0) {
		// Add another "if" to bind shared memory when announced that is supported.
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

	// Calculate how many bytes to be used in shared memory:
	// 		- Window size of 1920x1080.
	// 		- Each pixel will be 4 bytes (Alpha, Red, Green, Blue).
	// 		- Reserver enough memory for two windows, so we can make double-buffering.
	// 			- Draw in one while the other is being used display,
	// 			  we swap both when we finish drawing in one.
	// 				- Swapping is just changing the address of the pointer so it is fast.
	int width = 1920;
	int height = 1080;
	int stride = width * 4;
	int pool_size = height * stride * 2;

	// Create the shared memory file to be used.
	int fd = allocate_shm_file(pool_size);
	uint8_t* pool_data = mmap(NULL, pool_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

	// Request the singleton to prepare an object to manipulate the shared memory pool.
	app.shared_memory_pool = wl_shm_create_pool(app.shared_memory, fd, pool_size);

	wl_display_disconnect(app.display);

	return 0;
}
