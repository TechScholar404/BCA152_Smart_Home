$root = Split-Path -Parent $PSScriptRoot
$ninja = "$env:USERPROFILE\.platformio\packages\tool-ninja\ninja.exe"
$build = Join-Path $root "plug\.pio\build\plug"

& $ninja -C $build `
    https_server.crt.S `
    rmaker_mqtt_server.crt.S `
    rmaker_claim_service_server.crt.S `
    rmaker_ota_server.crt.S

if ($LASTEXITCODE -ne 0) {
    throw "Certificate generation failed."
}

Write-Host "Certificate generation completed."
