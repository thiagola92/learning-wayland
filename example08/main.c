#include <stdint.h>
#include <stdio.h>
#include <string.h>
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
};

void on_global_registry(
	void* data, struct wl_registry* registry, uint32_t name, const char* interface, uint32_t version
) {
	struct application* app = data;

	if (strcmp(interface, wl_compositor_interface.name) == 0) {
		app->compositor = wl_registry_bind(registry, name, &wl_compositor_interface, version);
	}

	printf("on_global_registry:\n\tinterface: %s\n\tversion: %d\n\tname: %d\n", interface, version, name);
}

void on_global_registry_remove(void* data, struct wl_registry* registry, uint32_t name) {
	printf("on_global_registry_remove\n");
}

// Removed "if" checks, now we will assume that everything worked perfectly.
// This makes the example easy to read so we can get an idea of what is happen.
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

	wl_display_disconnect(app.display);

	return 0;
}
