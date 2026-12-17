$REPO = "NohamR/RMHook-Win"
$BRANCH = "winsparkle-proxy"

# Release asset for this branch. On the paho-mqtt3as branch use:
# $RELEASE_URL = "https://github.com/$REPO/releases/download/v1.2/paho-mqtt3as.dll"
$RELEASE_URL = "https://github.com/$REPO/releases/latest/download/WinSparkle.dll"

# Derive the downloaded file name from the release URL path.
$FILE = [System.IO.Path]::GetFileName(([uri]$RELEASE_URL).AbsolutePath)

$TempDir = [System.IO.Path]::GetTempPath()
$DestPath = Join-Path $TempDir $FILE
$InstallScriptPath = Join-Path $TempDir "install-hook.ps1"

[Net.ServicePointManager]::SecurityProtocol = [Net.SecurityProtocolType]::Tls12

Write-Host "[INFO] Downloading $FILE..."
Invoke-WebRequest -Uri $RELEASE_URL -OutFile $DestPath -UseBasicParsing

Write-Host "[INFO] Downloading install script..."
Invoke-WebRequest -Uri "https://raw.githubusercontent.com/$REPO/refs/heads/$BRANCH/scripts/install-hook.ps1" -OutFile $InstallScriptPath -UseBasicParsing

Write-Host "[INFO] Running install script..."
# Run the downloaded script, bypassing execution policies
powershell.exe -NoProfile -ExecutionPolicy Bypass -File $InstallScriptPath -Action install -SourcePath $DestPath

Write-Host "Done. You can safely close this window."
