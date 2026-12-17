#pragma once
#include <windows.h>

#include "MinHook.h"

struct win_sparkle_dll {
	HMODULE dll;
	FARPROC Orignalwin_sparkle_check_update_with_ui;
	FARPROC Orignalwin_sparkle_check_update_with_ui_and_install;
	FARPROC Orignalwin_sparkle_check_update_without_ui;
	FARPROC Orignalwin_sparkle_cleanup;
	FARPROC Orignalwin_sparkle_clear_http_headers;
	FARPROC Orignalwin_sparkle_get_automatic_check_for_updates;
	FARPROC Orignalwin_sparkle_get_last_check_time;
	FARPROC Orignalwin_sparkle_get_update_check_interval;
	FARPROC Orignalwin_sparkle_init;
	FARPROC Orignalwin_sparkle_set_app_build_version;
	FARPROC Orignalwin_sparkle_set_app_details;
	FARPROC Orignalwin_sparkle_set_appcast_url;
	FARPROC Orignalwin_sparkle_set_automatic_check_for_updates;
	FARPROC Orignalwin_sparkle_set_can_shutdown_callback;
	FARPROC Orignalwin_sparkle_set_config_methods;
	FARPROC Orignalwin_sparkle_set_did_find_update_callback;
	FARPROC Orignalwin_sparkle_set_did_not_find_update_callback;
	FARPROC Orignalwin_sparkle_set_dsa_pub_pem;
	FARPROC Orignalwin_sparkle_set_eddsa_public_key;
	FARPROC Orignalwin_sparkle_set_error_callback;
	FARPROC Orignalwin_sparkle_set_http_header;
	FARPROC Orignalwin_sparkle_set_lang;
	FARPROC Orignalwin_sparkle_set_langid;
	FARPROC Orignalwin_sparkle_set_registry_path;
	FARPROC Orignalwin_sparkle_set_shutdown_request_callback;
	FARPROC Orignalwin_sparkle_set_update_cancelled_callback;
	FARPROC Orignalwin_sparkle_set_update_check_interval;
	FARPROC Orignalwin_sparkle_set_update_dismissed_callback;
	FARPROC Orignalwin_sparkle_set_update_postponed_callback;
	FARPROC Orignalwin_sparkle_set_update_skipped_callback;
	FARPROC Orignalwin_sparkle_set_user_run_installer_callback;
};

extern win_sparkle_dll win_sparkle;

#define WIN_SPARKLE_FORWARDER_EXPORTS(X) \
	X(win_sparkle_check_update_with_ui) \
	X(win_sparkle_check_update_with_ui_and_install) \
	X(win_sparkle_check_update_without_ui) \
	X(win_sparkle_cleanup) \
	X(win_sparkle_clear_http_headers) \
	X(win_sparkle_get_automatic_check_for_updates) \
	X(win_sparkle_get_last_check_time) \
	X(win_sparkle_get_update_check_interval) \
	X(win_sparkle_init) \
	X(win_sparkle_set_app_build_version) \
	X(win_sparkle_set_app_details) \
	X(win_sparkle_set_appcast_url) \
	X(win_sparkle_set_automatic_check_for_updates) \
	X(win_sparkle_set_can_shutdown_callback) \
	X(win_sparkle_set_config_methods) \
	X(win_sparkle_set_did_find_update_callback) \
	X(win_sparkle_set_did_not_find_update_callback) \
	X(win_sparkle_set_dsa_pub_pem) \
	X(win_sparkle_set_eddsa_public_key) \
	X(win_sparkle_set_error_callback) \
	X(win_sparkle_set_http_header) \
	X(win_sparkle_set_lang) \
	X(win_sparkle_set_langid) \
	X(win_sparkle_set_registry_path) \
	X(win_sparkle_set_shutdown_request_callback) \
	X(win_sparkle_set_update_cancelled_callback) \
	X(win_sparkle_set_update_check_interval) \
	X(win_sparkle_set_update_dismissed_callback) \
	X(win_sparkle_set_update_postponed_callback) \
	X(win_sparkle_set_update_skipped_callback) \
	X(win_sparkle_set_user_run_installer_callback)

extern "C" {
#define DECLARE_FORWARDER_TARGET(name) extern FARPROC Original_##name;
	WIN_SPARKLE_FORWARDER_EXPORTS(DECLARE_FORWARDER_TARGET)
#undef DECLARE_FORWARDER_TARGET
}

void InstallHooks();
