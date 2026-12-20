      - name: Build Release
        run: cmake --build build --config Release

      - name: Build Loader
        shell: cmd
        run: |
          call "C:\Program Files\Microsoft Visual Studio\2022\Enterprise\VC\Auxiliary\Build\vcvars32.bat"
          cl.exe /O2 /Fe:dist\Loader.exe loader.cpp

      - name: Collect built files
        shell: pwsh
        run: |
          $files = Get-ChildItem -Recurse -Include *.exe,*.dll | Where-Object { $_.FullName -notmatch "CMakeFiles" -and $_.FullName -notmatch "dist" }
          New-Item -ItemType Directory -Force -Path dist
          $files | Copy-Item -Destination dist
