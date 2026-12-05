#include <stdio.h>
#include <wayland-client-core.h>
#include <wayland-client.h>

int main(void) {
  struct wl_display *display = wl_display_connect(NULL);

  if (!display) {
    printf("Error\n");
  }

  printf("Ok\n");

  wl_display_disconnect(display);

  return 0;
}
