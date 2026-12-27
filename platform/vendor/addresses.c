/* Addresses that Blood cannot take itself (ADR 0001). Nothing else belongs in this file. */
#include <wayland-client.h>

extern const struct wl_interface xdg_wm_base_interface, xdg_surface_interface,
    xdg_toplevel_interface, wp_viewporter_interface, wp_viewport_interface,
    wp_fractional_scale_manager_v1_interface, wp_fractional_scale_v1_interface,
    zxdg_decoration_manager_v1_interface, zxdg_toplevel_decoration_v1_interface,
    org_kde_kwin_fake_input_interface, wp_cursor_shape_manager_v1_interface,
    wp_cursor_shape_device_v1_interface, zwp_primary_selection_device_manager_v1_interface,
    zwp_primary_selection_device_v1_interface, zwp_primary_selection_source_v1_interface,
    xdg_activation_v1_interface, xdg_activation_token_v1_interface;

/* The order is that of `Interface` in wayland.blood. */
static const struct wl_interface *const interfaces[] = {
    &wl_registry_interface, &wl_compositor_interface, &wl_surface_interface, &wl_shm_interface,
    &wl_shm_pool_interface, &wl_buffer_interface, &wl_callback_interface, &wl_seat_interface,
    &xdg_wm_base_interface, &xdg_surface_interface, &xdg_toplevel_interface,
    &wp_viewporter_interface, &wp_viewport_interface, &wp_fractional_scale_manager_v1_interface,
    &wp_fractional_scale_v1_interface, &zxdg_decoration_manager_v1_interface,
    &zxdg_toplevel_decoration_v1_interface, &wl_keyboard_interface,
    &org_kde_kwin_fake_input_interface, &wl_pointer_interface,
    &wp_cursor_shape_manager_v1_interface, &wp_cursor_shape_device_v1_interface,
    &wl_data_device_manager_interface, &wl_data_device_interface, &wl_data_source_interface,
    &zwp_primary_selection_device_manager_v1_interface,
    &zwp_primary_selection_device_v1_interface, &zwp_primary_selection_source_v1_interface,
    &xdg_activation_v1_interface, &xdg_activation_token_v1_interface,
};

const void *larp_interface(int number) { return interfaces[number]; }

const char *larp_interface_name(int number) { return interfaces[number]->name; }

/* Defined in Blood with `@c_fn`. */
int larp_on_event(const void *, void *, uint32_t, const struct wl_message *, union wl_argument *);

const void *larp_event_callback(void) { return (const void *)larp_on_event; }
