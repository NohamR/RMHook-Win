# RMHook-Win

A Windows port of [RMHook](https://github.com/NohamR/RMHook) for the reMarkable Desktop application. This repo builds a proxy DLL that hooks Qt network APIs and redirects reMarkable cloud traffic to a self-hosted [rmfakecloud](https://github.com/ddvk/rmfakecloud) server.

## Overview

RMHook-Win intercepts the reMarkable Desktop app's Qt networking layer and patches outgoing requests to the configured host and port. It is designed for the Windows reMarkable Desktop client and uses a DLL proxy for `WinSparkle.dll`.

Newer reMarkable Desktop versions no longer ship `paho-mqtt3as.dll`, so this branch targets `WinSparkle.dll` instead, which works across all app versions. The [`paho-mqtt3as-proxy`](https://github.com/NohamR/RMHook-Win/tree/paho-mqtt3as-proxy) branch is kept as a legacy version of the old `paho-mqtt3as.dll` proxy.

## Other platforms

- **[RMHook](https://github.com/NohamR/RMHook)**: macOS Desktop
- **[RMHook-iOS](https://github.com/NohamR/RMHook-iOS)**: iOS
- **[RMHook-Android](https://github.com/NohamR/RMHook-Android)**: Android

## Features

- Network request interception and redirection
- WebSocket connection patching

## Compatibility

- **`main` (`WinSparkle.dll` proxy):** supports every reMarkable Desktop version, including releases where `paho-mqtt3as.dll` is no longer present.
- **[`paho-mqtt3as-proxy`](https://github.com/NohamR/RMHook-Win/tree/paho-mqtt3as-proxy) (`paho-mqtt3as.dll` proxy):** legacy branch, compatible with reMarkable Desktop up to v3.27.x.

Tested and working on:
- reMarkable Desktop v3.29.0 (released 2026-10-15)
<p align="center">
  <img src="docs/latest.png" width="45%" />
  <img src="docs/rm.png" width="45%" />
</p>

## Installation and usage

⚠️ **For legal reasons, this repository does not include a pre-patched reMarkable app.** However, the latest compiled DLL is available in the [Releases](https://github.com/NohamR/RMHook-Win/releases/latest) section.

### Auto installation

Run in a PowerShell terminal with administrator privileges:
```powershell
irm https://raw.githubusercontent.com/NohamR/RMHook-Win/refs/heads/main/scripts/download-and-install.ps1 | iex
```

### Manual installation

#### Step 1: Build or obtain the proxy DLL

Build the `rm-proxy` project with [Visual Studio](https://visualstudio.microsoft.com/downloads/) using `rm-proxy.slnx`, or use an existing `WinSparkle.dll` built from this repo.

#### Step 2: Install the hook

Use the installer script from the `scripts` folder.
Note: Run from an elevated PowerShell session. The installer script will request administrator privileges if needed.

From PowerShell:
```powershell
.\scripts\install-hook.ps1 -Action install
```

Or with the batch wrapper:
```cmd
.\scripts\install-hook.bat -Action install
```

If you want to install a custom DLL build:
```powershell
.\scripts\install-hook.ps1 -Action install -SourcePath "C:\path\to\WinSparkle.dll"
```

The script expects the Windows reMarkable install folder at:
```text
C:\Program Files\reMarkable
```

#### Step 3: Restore the original DLL

To remove the proxy and restore the original `WinSparkle.dll`:
```powershell
.\scripts\install-hook.ps1 -Action restore
```

## Configuration

When you pair the app the first time, the in-app browser will open `my.remarkable.com` to fetch a one-time pairing code, close the browser and enter the code from `rmfakecloud` directly into the app prompt.

Config path:
```text
%LOCALAPPDATA%\RMHook\config.json
```

The config is loaded on app startup and changes require a restart to take effect. It specifies the host and port for redirecting reMarkable cloud traffic.

Example config:
```json
{
  "host": "your-server.example.com",
  "port": 443
}
```

If the config file does not exist, it will be created automatically with default values on first launch.

## How it works

The project builds a proxy DLL for `WinSparkle.dll` that re-exports all original functions. It hooks specific Qt network functions (`QNetworkAccessManager::createRequest` and `QWebSocket::open`) to intercept and modify outgoing requests from the reMarkable Desktop app. The hooks redirect traffic to the configured host and port, allowing the app to communicate with a self-hosted rmfakecloud server instead of the official reMarkable cloud.

Because newer app versions removed `paho-mqtt3as.dll` and no longer use MQTT, the MQTT hook was dropped and the proxy target moved to `WinSparkle.dll`, which is present across all versions.

## Troubleshooting

### Hook install fails
- Confirm the reMarkable install path is `C:\Program Files\reMarkable`
- Run PowerShell as administrator
- Verify the source DLL exists and is a valid proxy build

### App crashes or misbehaves
- Restore the original DLL with `-Action restore`
- Check the config file for valid JSON
- Make sure the `host` and `port` values point to a reachable rmfakecloud server

## Credits

- MinHook: [TsudaKageyu/minhook](https://github.com/TsudaKageyu/minhook) - API hooking framework used by the project
- rmfakecloud: [ddvk/rmfakecloud](https://github.com/ddvk/rmfakecloud) - Self-hosted reMarkable cloud
- xovi-rmfakecloud: [asivery/xovi-rmfakecloud](https://github.com/asivery/xovi-rmfakecloud) - Original hooking information
- rm-xovi-extensions: [asivery/rm-xovi-extensions](https://github.com/asivery/rm-xovi-extensions) - Extension framework for reMarkable, used as reference for hooking Qt functions
  - [qt-resource-rebuilder](https://github.com/asivery/rm-xovi-extensions/tree/master/qt-resource-rebuilder)
  - [xovi-message-broker](https://github.com/asivery/rm-xovi-extensions/tree/master/xovi-message-broker)
- dll-proxy-generator: [maluramichael/dll-proxy-generator](https://github.com/maluramichael/dll-proxy-generator) - Used to generate the initial proxy DLL code

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.

## Disclaimer

This project is not affiliated with, endorsed by, or sponsored by reMarkable AS. Use at your own risk. This tool modifies the reMarkable Desktop application and may violate the application's terms of service.

## Contributing

Contributions are welcome! Please feel free to submit issues or pull requests.
