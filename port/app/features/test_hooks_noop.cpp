// Fallback no-op test-harness symbols used when port/tests/sim/ and
// port/tests/ipc/ are excluded from a release-source export.
// Skipped automatically by link_linux.sh / link_windows.sh when the test harness is present.
void port_ui_mouse_tick();
void port_sim_scenario_tick(long, float) { port_ui_mouse_tick(); }
extern "C" bool h3_ipc_active = false;
extern "C" void mp_bot_auto_hopper_update(void) {}
