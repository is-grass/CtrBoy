@echo off
make || goto :error

bannertool makebanner -i meta\banner.png -a meta/audio.wav -o banner.bin || goto :error
bannertool makesmdh -i meta\icon.png -s "CtrBoy" -l "CtrBoy a GB/GBC emulator for 3DS" -p "is-grass" -o icon.bin || goto :error
makerom -f cia -o CtrBoy.cia -rsf meta/app.rsf -target t -exefslogo -elf CtrBoy.elf -icon icon.bin -banner banner.bin || goto :error

echo Build succeeded!
pause
exit /b 0

:error
echo Build failed!
pause
exit /b 1