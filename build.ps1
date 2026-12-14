param([switch]$configure, [switch]$clean, [switch]$run)
# dependencies:
# lua 5.3.5 bulid with msvc 15 x64
# SDL2-2.0.22        with dynamic linking
# SDL2_image-2.8.10  with dynamic linking
# SDL2_mixer-2.6.0   with dynamic linking
# SDL2_ttf-2.0.15    with dynamic linking
# sol2 ver. 3.2+
# glm 0.9.9.4 (https://glm.g-truc.net)
# imgui 1.79 (https://github.com/ocornut/imgui)
################################################################################
## CLEAN
################################################################################
if ($clean) {
  Remove-Item -recurse -force ./build -ErrorAction SilentlyContinue
  Remove-Item ./build_commands.json -ErrorAction SilentlyContinue
  Exit 0
}

if (-not $(Test-Path ./get-env.ps1)) {
  Write-Error 'env script "get-env.ps1" not found'
  Exit -1
}

$sysEnv = ConvertFrom-Json $(.\get-env.ps1)

$dllsToCopy = @(
  "$($sysEnv.Sdl2.Core)\lib\x64\SDL2.dll",
  "$($sysEnv.Sdl2.Image)\lib\x64\SDL2_image.dll",
  "$($sysEnv.Sdl2.Mixer)\lib\x64\SDL2_mixer.dll",
  "$($sysEnv.Sdl2.Ttf)\lib\x64\SDL2_ttf.dll",
  "$($sysEnv.Sdl2.Ttf)\lib\x64\SDL2_ttf.dll",
  "$($sysEnv.Sdl2.Ttf)\lib\x64\libfreetype-6.dll",
  "$($sysEnv.Sdl2.Ttf)\lib\x64\zlib1.dll"
)

if ($sysEnv.Lua.Keys -Contains 'dllPath') {
  $dllsToCopy = $dllsToCopy + "$($sysEnv.Lua.dllPath)"
}

################################################################################
## RUN
################################################################################
if ($run) {
  Copy-Item -Path $dllsToCopy .\build\ -ErrorAction SilentlyContinue
  Start-Process -FilePath "./build/engine.exe"
  Exit 0
}

################################################################################
## CONFIGURE
################################################################################
if ($configure) {
  $cmakeCall = @('cmake', '-S', '.', '-B', './build', '-G', 'Ninja', 
            '-DCMAKE_EXPORT_COMPILE_COMMANDS=1', 
            '-DCMAKE_C_COMPILER=clang',
            '-DCMAKE_CXX_COMPILER=clang++',
            # '-DWINDOW_PREF_WINDOWED=ON', # ???
            "-DCMAKE_MAKE_PROGRAM=$($sysEnv.NinjaBuildPath)")

  New-Item -ItemType Directory -Name 'build' -Force | Out-Null
  Invoke-Expression $($cmakeCall -join ' ')
}
################################################################################
## BUILD
################################################################################
else {
  if (-not $(Test-Path .\build)) {
    Write-Error 'Build directory not exists. Run "./build.ps1 -configure" first'
    Exit -2
  }
  cmake --build ./build
  if ($?) {
    Copy-Item -Path $dllsToCopy .\build\ -ErrorAction SilentlyContinue
  }
  else {
    Write-Error 'Build failed'
    Exit -5
  }
}

if (-not $(Test-Path ./build/compile_commands.json)) {
  Exit 0
}

if (-not $(Test-Path ./compile_commands.json) `
  -or $(Get-Item ./build/compile_commands.json).LastWriteTime -gt $(Get-Item ./compile_commands.json).LastWriteTime) {
  Copy-Item ./build/compile_commands.json ./ 
}
